#include "SIM800L.h"
#include <iterator>
#include <array>
#include <charconv>
#include <cctype>
#include <esp_log.h>
#include "log.h"
#include <utility>
#include <string_view>

void ROBO_SIM800L::execute_command(command& command)
{
	execute_command(&command);
}

void ROBO_SIM800L::execute_command(command* command)
{
	if (nullptr == m_command_executing)
	{
		m_command_executing = command;
		const std::string command_EOL = m_command_executing->m_command + m_command_executing->m_EOL;
		const int written = ROBO_UART::write(m_uart_port, command_EOL.c_str(), command_EOL.length());
		if (written < 0 || static_cast<size_t>(written) != command_EOL.length())
		{
			ESP_LOGE(TAG, "UART write failed");
			if (m_command_executing->m_SMS)
			{
				begin_SMS_recovery();
			}
			m_command_executing->m_state = command::e_states::ERROR;
			m_command_executing = nullptr;
			return;
		}
		m_command_executing->m_start_millis = ROBO_timer::millis();
		m_command_executing->m_state = command::e_states::EXECUTING;
	}
}

void ROBO_SIM800L::reset()
{
	if (m_command_executing)
	{
		m_command_executing->reset();
		m_command_executing = nullptr;
	}
	if (m_RST_gpio_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_output(m_RST_gpio_num);
		ROBO_GPIO::set_level(m_RST_gpio_num, RST_SET);
		vTaskDelay(pdMS_TO_TICKS(RST_DELAY));
		ROBO_GPIO::set_level(m_RST_gpio_num, RST_UNSET);
	}
	m_delay_millis = ROBO_timer::millis();
	m_state = e_states::RESET_DELAY;
	m_initialization_state = e_initialization_states::NONE;
	m_SMS_Ready = false;
	m_SMS_recovery_CMGF = false;
	m_GSN.clear();
	m_COPS.clear();
	m_operator.clear();
	m_CSQ.clear();
	m_RSSI.reset();
	m_RSSI_dBm.reset();
	m_command_AT_GSN.reset();
	m_command_AT_COPS.reset();
	m_command_AT_CSQ.reset();
	while (!m_commands_queue.empty())
	{
		m_commands_queue.front()->reset();
		m_commands_queue.pop();
	}
	m_SMS_locations.clear();
	m_SMS_PDU.reset();
	m_SMS_PDU_state = e_SMS_PDU_states::READY;
	m_command_SMS_read.reset();
	m_SMS_read_state = e_SMS_read_states::AT_CPMS;
	m_SMS_scan_requested = true;
	m_SMS_scan_memory = SMS_SCAN_MEMORIES_COUNT;
	m_SMS_scan_index = 0;
	m_SMS_scan_total = 0;
	m_receive_buffer.clear();
	while (!m_receive_queue.empty())
	{
		m_receive_queue.pop();
	}
}

void ROBO_SIM800L::begin_SMS_recovery()
{
	ROBO_log::write("SIM800L SMS recovery started", ROBO_log::e_level::WARNING);
	m_SMS_recovery_CMGF = false;
	m_delay_millis = ROBO_timer::millis();
	m_state = e_states::SMS_RECOVERY;
}

void ROBO_SIM800L::fail_SMS_recovery()
{
	ROBO_log::write("SIM800L SMS recovery failed", ROBO_log::e_level::ERROR);
	m_state = e_states::SMS_RECOVERY_FAILED;
	while (!m_commands_queue.empty())
	{
		m_commands_queue.front()->m_state = command::e_states::ERROR;
		m_commands_queue.pop();
	}
	m_RSSI.reset();
	m_RSSI_dBm.reset();
}

void ROBO_SIM800L::process_SMS_recovery()
{
	bool completed = false;
	while (!m_receive_queue.empty())
	{
		const std::string response = m_receive_queue.front();
		m_receive_queue.pop();
		if (response == command::RESPONSE_PROMPT)
		{
			if (ROBO_UART::write(m_uart_port, ESC, 1) != 1)
			{
				fail_SMS_recovery();
				return;
			}
			m_SMS_recovery_CMGF = false;
			completed = false;
			continue;
		}
		if (m_state == e_states::SMS_RECOVERY)
		{
			if (response == command::RESPONSE_OK || response == command::RESPONSE_ERROR || response.starts_with(command::RESPONSE_CME_ERROR) || response.starts_with(command::RESPONSE_CMS_ERROR))
			{
				completed = true;
			}
		}
		else
		{
			if (response == "+CMGF: 1")
			{
				m_SMS_recovery_CMGF = true;
			}
			else if (response == command::RESPONSE_OK &&
					m_SMS_recovery_CMGF)
			{
				completed = true;
			}
		}
	}
	const auto now = ROBO_timer::millis();
	if (m_state == e_states::SMS_RECOVERY)
	{
		if (completed || ROBO_timer::exceeded(now, m_delay_millis, SMS_RECOVERY_TIMEOUT_MILLIS))
		{
			const std::string command = completed ? "AT+CMGF?\r\n" : "\x1b\rAT+CMGF?\r\n";
			const int written = ROBO_UART::write(m_uart_port, command.c_str(), command.size());
			if (written < 0 || static_cast<size_t>(written) != command.size())
			{
				fail_SMS_recovery();
				return;
			}
			m_SMS_recovery_CMGF = false;
			m_delay_millis = ROBO_timer::millis();
			m_state = e_states::SMS_RECOVERY_PROBE;
		}
	}
	else if (completed)
	{
		ROBO_log::write("SIM800L SMS recovery completed");
		m_state = e_states::IDLE;
	}
	else if (ROBO_timer::exceeded(now, m_delay_millis, SMS_RECOVERY_PROBE_TIMEOUT_MILLIS))
	{
		fail_SMS_recovery();
	}
}

void ROBO_SIM800L::process_CMTI(const std::string& response)
{
	const std::string value = response.substr(6);
	const auto comma = value.find(COMMA);
	if (comma == std::string::npos)
	{
		ESP_LOGW(TAG, "Invalid CMTI");
		return;
	}
	std::string memory = value.substr(0, comma);
	std::string index_string = value.substr(comma + 1);
	ROBO_std::trim(memory);
	ROBO_std::trim(index_string);
	if (memory != "\"SM\"" && memory != "\"ME\"")
	{
		ESP_LOGW(TAG, "Unsupported SMS memory: %s", memory.c_str());
		return;
	}
	const auto index = ROBO_std::stoi_optional(index_string);
	if (!index || *index <= 0)
	{
		ESP_LOGW(TAG, "Invalid SMS index");
		return;
	}
	memory = memory.substr(1, 2);
	for (const auto& location: m_SMS_locations)
	{
		if (location.m_memory == memory && location.m_index == *index)
		{
			m_SMS_scan_requested = true;
			return;
		}
	}
	if (m_SMS_locations.size() >= SMS_LOCATIONS_MAX_SIZE)
	{
		ESP_LOGW(TAG, "SMS locations queue overflow");
		m_SMS_scan_requested = true;
		return;
	}
	m_SMS_locations.push_back({memory, *index});
	ESP_LOGI(TAG, "SMS queued: %s,%d", memory.c_str(), *index);
}

void ROBO_SIM800L::execute_SMS_read_command(const e_SMS_read_states state, const std::string& command)
{
	m_SMS_read_state = state;
	m_command_SMS_read.set(command);
	m_command_SMS_read.m_timeout_millis = SMS_READ_TIMEOUT_MILLIS;
	execute_command(m_command_SMS_read);
}

string_optional_t ROBO_SIM800L::read_SMS_PDU()
{
	const auto header = m_command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CMGR:"); });
	if (!header)
	{
		return {};
	}
	const auto first = header->find(COMMA);
	const auto last = header->rfind(COMMA);
	if (first == std::string::npos)
	{
		return {};
	}
	std::string status_string = header->substr(6, first - 6);
	std::string length_string = header->substr(last + 1);
	ROBO_std::trim(status_string);
	ROBO_std::trim(length_string);
	const auto status = ROBO_std::stoi_optional(status_string, 0, 1);
	const auto length = ROBO_std::stoi_optional(length_string, 1, 255);
	if (!status || !length)
	{
		return {};
	}
	const auto PDU = m_command_SMS_read.get_response();
	if (!PDU || PDU->size() < 2 || PDU->size() > 512 || PDU->size() % 2 != 0 || PDU->find_first_not_of("0123456789ABCDEFabcdef") != std::string::npos)
	{
		return {};
	}
	unsigned int SMSC_length{};
	const auto [ptr, ec] = std::from_chars(PDU->data(), PDU->data() + 2, SMSC_length, 16);
	if (ec != std::errc{} || ptr != PDU->data() + 2 || PDU->size() / 2 != 1 + SMSC_length + *length)
	{
		return {};
	}
	return PDU;
}

int_optional_t ROBO_SIM800L::read_SMS_scan_capacity()
{
	const auto response = m_command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); });
	if (!response)
	{
		return {};
	}
	const auto first = response->find(COMMA);
	if (first == std::string::npos)
	{
		return {};
	}
	const auto second = response->find(COMMA, first + 1);
	if (second == std::string::npos)
	{
		return {};
	}
	std::string used_string = response->substr(6, first - 6);
	std::string total_string = response->substr(first + 1, second - first - 1);
	ROBO_std::trim(used_string);
	ROBO_std::trim(total_string);
	const auto total = ROBO_std::stoi_optional(total_string, 0, SMS_SCAN_MAX_SLOTS);
	if (!total)
	{
		return {};
	}
	const auto used = ROBO_std::stoi_optional(used_string, 0, *total);
	if (!used)
	{
		return {};
	}
	ESP_LOGI(TAG, "SMS memory %s: %d/%d", SMS_SCAN_MEMORIES[m_SMS_scan_memory], *used, *total);
	return *used ? *total : 0;
}

void ROBO_SIM800L::process_SMS_scan()
{
	if (m_SMS_scan_memory == SMS_SCAN_MEMORIES_COUNT)
	{
		if (!m_SMS_scan_requested)
		{
			return;
		}
		m_SMS_scan_requested = false;
		m_SMS_scan_memory = 0;
		m_SMS_scan_index = 0;
		m_SMS_scan_total = 0;
		ESP_LOGI(TAG, "SMS scan started");
	}
	const char* memory = SMS_SCAN_MEMORIES[m_SMS_scan_memory];
	if (m_SMS_scan_index == 0)
	{
		m_state = e_states::SMS_READ;
		execute_SMS_read_command(e_SMS_read_states::AT_SCAN_CPMS, COMMAND_AT_CPMS_PREFIX + '"' + memory + '"');
		return;
	}
	if (m_SMS_scan_index <= m_SMS_scan_total)
	{
		m_SMS_locations.push_back({memory, m_SMS_scan_index, true});
		++m_SMS_scan_index;
		return;
	}
	++m_SMS_scan_memory;
	m_SMS_scan_index = 0;
	m_SMS_scan_total = 0;
	if (m_SMS_scan_memory == SMS_SCAN_MEMORIES_COUNT)
	{
		ESP_LOGI(TAG, "SMS scan completed");
	}
}

void ROBO_SIM800L::finish_SMS_delete(const bool success)
{
	const auto& location = m_SMS_locations.front();

	if (success)
	{
		ESP_LOGI(TAG, "SMS deleted: %s,%d", location.m_memory.c_str(), location.m_index);
		m_SMS_PDU.reset();
		m_SMS_locations.pop_front();
		m_SMS_PDU_state = e_SMS_PDU_states::READY;
	}
	else
	{
		ROBO_log::write("SIM800L SMS delete failed", ROBO_log::e_level::ERROR);
		m_SMS_PDU_state = e_SMS_PDU_states::DELETE_FAILED;
	}
	m_command_SMS_read.reset();
	m_state = e_states::IDLE;
}

void ROBO_SIM800L::process_SMS_read()
{
	if (m_command_SMS_read.busy() || !m_receive_queue.empty())
	{
		return;
	}
	using command_states = command::e_states;
	const auto fail = [this]()
	{
		ESP_LOGE(TAG, "SMS read synchronization failed");
		m_SMS_PDU.reset();
		m_command_SMS_read.reset();
		fail_SMS_recovery();
	};
	const bool OK = m_command_SMS_read.get_state() == command_states::OK;
	const bool ERROR = m_command_SMS_read.get_state() == command_states::ERROR && !m_command_SMS_read.m_response_queue.empty();
	if (!OK && !ERROR)
	{
		fail();
		return;
	}
	switch (m_SMS_read_state)
	{
		case e_SMS_read_states::AT_CPMS:
			{
				if (!OK)
				{
					ESP_LOGW(TAG, "SMS memory selection failed");
					m_SMS_locations.pop_front();
					m_command_SMS_read.reset();
					m_state = e_states::IDLE;
					break;
				}
				if (!m_command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(e_SMS_read_states::AT_CMGF_0, COMMAND_AT_CMGF_0);
				break;
			}
		case e_SMS_read_states::AT_CMGF_0:
			{
				if (OK)
				{
					execute_SMS_read_command(e_SMS_read_states::VERIFY_PDU, COMMAND_AT_CMGF_QUERY);
				}
				else
				{
					execute_SMS_read_command(e_SMS_read_states::AT_CMGF_1, COMMAND_AT_CMGF_1);
				}
				break;
			}
		case e_SMS_read_states::VERIFY_PDU:
			{
				if (!OK || !m_command_SMS_read.get_response([](const std::string& response) { return response == "+CMGF: 0"; }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(e_SMS_read_states::AT_CMGR, COMMAND_AT_CMGR_PREFIX + std::to_string(m_SMS_locations.front().m_index));
				break;
			}

		case e_SMS_read_states::AT_CMGR:
			{
				if (OK)
				{
					m_SMS_PDU = read_SMS_PDU();
				}
				execute_SMS_read_command(e_SMS_read_states::AT_CMGF_1, COMMAND_AT_CMGF_1);
				break;
			}

		case e_SMS_read_states::AT_CMGF_1:
			{
				if (!OK)
				{
					fail();
					break;
				}
				execute_SMS_read_command(e_SMS_read_states::VERIFY_TEXT, COMMAND_AT_CMGF_QUERY);
				break;
			}
		case e_SMS_read_states::VERIFY_TEXT:
			{
				if (!OK || !m_command_SMS_read.get_response([](const std::string& response) { return response == "+CMGF: 1"; }))
				{
					fail();
					break;
				}
				if (m_SMS_PDU)
				{
					m_SMS_PDU_state = e_SMS_PDU_states::READY;
					ESP_LOGI(TAG, "SMS PDU ready: %s,%d", m_SMS_locations.front().m_memory.c_str(), m_SMS_locations.front().m_index);
				}
				else
				{
					if (m_SMS_locations.front().m_scan)
					{
						ESP_LOGD(TAG, "SMS scan miss: %s,%d", m_SMS_locations.front().m_memory.c_str(), m_SMS_locations.front().m_index);
					}
					else
					{
						ESP_LOGW(TAG, "SMS read failed");
					}
					m_SMS_locations.pop_front();
				}
				m_command_SMS_read.reset();
				m_state = e_states::IDLE;
				break;
			}
		case e_SMS_read_states::AT_DELETE_CPMS:
			{
				if (!OK)
				{
					finish_SMS_delete(false);
					break;
				}
				if (!m_command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(e_SMS_read_states::AT_CMGD, COMMAND_AT_CMGD_PREFIX + std::to_string(m_SMS_locations.front().m_index) + ",0");
				break;
			}
		case e_SMS_read_states::AT_CMGD:
			{
				finish_SMS_delete(OK);
				break;
			}
		case e_SMS_read_states::AT_SCAN_CPMS:
			{
				if (OK)
				{
					const auto capacity = read_SMS_scan_capacity();
					if (!capacity)
					{
						fail();
						break;
					}
					m_SMS_scan_total = *capacity;
				}
				else
				{
					ESP_LOGW(TAG, "SMS scan memory unavailable: %s", SMS_SCAN_MEMORIES[m_SMS_scan_memory]);
					m_SMS_scan_total = 0;
				}
				m_SMS_scan_index = 1;
				m_command_SMS_read.reset();
				m_state = e_states::IDLE;
				break;
			}
	}
}

std::optional<ROBO_SIM800L::s_SMS_PDU> ROBO_SIM800L::get_SMS_PDU()
{
	if (m_state != e_states::IDLE || !m_SMS_PDU || m_SMS_locations.empty() || m_SMS_PDU_state != e_SMS_PDU_states::READY)
	{
		return {};
	}
	s_SMS_PDU result {m_SMS_locations.front().m_memory, m_SMS_locations.front().m_index, *m_SMS_PDU };
	m_SMS_PDU_state = e_SMS_PDU_states::DELIVERED;
	return result;
}

bool ROBO_SIM800L::acknowledge_SMS_PDU()
{
	if (!m_SMS_PDU || m_SMS_locations.empty() || m_SMS_PDU_state != e_SMS_PDU_states::DELIVERED)
	{
		return false;
	}
	m_SMS_PDU_state = e_SMS_PDU_states::DELETE_PENDING;
	return true;
}

std::optional<ROBO_SIM800L::s_SMS_message> ROBO_SIM800L::decode_SMS_PDU(const s_SMS_PDU& PDU)
{
	const auto& hex = PDU.m_PDU;
	if (hex.size() < 2 || hex.size() > 512 || hex.size() % 2)
	{
		return {};
	}
	std::array<uint8_t, 256> bytes{};
	const size_t size = hex.size() / 2;
	for (size_t i = 0; i < size; ++i)
	{
		const char* begin = hex.data() + 2 * i;
		unsigned int value{};
		const auto [ptr, ec] =
			std::from_chars(begin, begin + 2, value, 16);

		if (ec != std::errc{} || ptr != begin + 2)
		{
			return {};
		}
		bytes[i] = static_cast<uint8_t>(value);
	}
	// SMSC
	size_t pos = 1 + bytes[0];
	if (pos > size || size - pos < 3)
	{
		return {};
	}
	// TP-MTI, TP-UDHI
	const uint8_t FO = bytes[pos++];
	if (FO & 0x43)
	{
		return {};
	}
	// TP-OA
	const size_t digits = bytes[pos++];
	if (digits == 0 || digits > 15 || bytes[pos++] != 0x91)
	{
		return {};
	}
	const size_t address_bytes = (digits + 1) / 2;
	if (size - pos < address_bytes + 10)
	{
		return {};
	}
	s_SMS_message result{PDU.m_memory, PDU.m_index, "+", {}};
	for (size_t i = 0; i < digits; ++i)
	{
		const unsigned int digit = (bytes[pos + i / 2] >> (4 * (i % 2))) & 0x0f;
		if (digit > 9 || (i == 0 && digit == 0))
		{
			return {};
		}
		result.m_phone += static_cast<char>('0' + digit);
	}
	if (digits % 2 && (bytes[pos + address_bytes - 1] >> 4) != 0x0f)
	{
		return {};
	}
	pos += address_bytes;
	// TP-PID
	if (bytes[pos++] != 0)
	{
		return {};
	}
	// TP-DCS
	const uint8_t DCS = bytes[pos++];
	const bool GSM7 = DCS == 0x00 || (DCS & 0xfc) == 0x10 || (DCS & 0xfc) == 0xf0;
	const bool UCS2 = DCS == 0x08 || (DCS & 0xfc) == 0x18;
	if (!GSM7 && !UCS2)
	{
		return {};
	}
	// TP-SCTS
	pos += 7;
	// TP-UDL
	const size_t UDL = bytes[pos++];
	const size_t octets = GSM7 ? (UDL * 7 + 7) / 8 : UDL;
	if (octets > 140 || size - pos != octets || (UCS2 && UDL % 2))
	{
		return {};
	}
	// Unicode -> UTF-8
	const auto append_UTF8 = [&result](const char32_t c)
	{
		if (c < 0x80)
		{
			result.m_text += static_cast<char>(c);
		}
		else if (c < 0x800)
		{
			result.m_text += static_cast<char>(0xc0 | (c >> 6));
			result.m_text += static_cast<char>(0x80 | (c & 0x3f));
		}
		else
		{
			result.m_text += static_cast<char>(0xe0 | (c >> 12));
			result.m_text += static_cast<char>(0x80 | ((c >> 6) & 0x3f));
			result.m_text += static_cast<char>(0x80 | (c & 0x3f));
		}
	};
	// UCS-2
	if (UCS2)
	{
		for (size_t i = 0; i < UDL; i += 2)
		{
			const char32_t c = (bytes[pos + i] << 8) | bytes[pos + i + 1];
			if (c == 0 || (c >= 0xd800 && c <= 0xdfff))
			{
				return {};
			}
			append_UTF8(c);
		}
		return result;
	}
	// GSM 7-bit default alphabet
	static constexpr char32_t ALPHABET[]{
		U"@£$¥èéùìòÇ\nØø\rÅå"
		U"Δ_ΦΓΛΩΠΨΣΘΞ\x1bÆæßÉ"
		U" !\"#¤%&'()*+,-./"
		U"0123456789:;<=>?"
		U"¡ABCDEFGHIJKLMNOPQRSTUVWXYZÄÖÑÜ§"
		U"¿abcdefghijklmnopqrstuvwxyzäöñüà"
	};
	static_assert(std::size(ALPHABET) == 129);
	bool escaped = false;
	for (size_t i = 0; i < UDL; ++i)
	{
		const size_t bit = i * 7;
		const size_t shift = bit % 8;
		unsigned int value = bytes[pos + bit / 8] >> shift;
		if (shift > 1)
		{
			value |= static_cast<unsigned int>(
					bytes[pos + bit / 8 + 1]) << (8 - shift);
		}
		value &= 0x7f;
		if (escaped)
		{
			char32_t c{};
			switch (value)
			{
				case 0x0a:
					c = U'\f';
					break;
				case 0x14:
					c = U'^';
					break;
				case 0x28:
					c = U'{';
					break;
				case 0x29:
					c = U'}';
					break;
				case 0x2f:
					c = U'\\';
					break;
				case 0x3c:
					c = U'[';
					break;
				case 0x3d:
					c = U'~';
					break;
				case 0x3e:
					c = U']';
					break;
				case 0x40:
					c = U'|';
					break;
				case 0x65:
					c = U'€';
					break;
				default:
					return {};
			}
			append_UTF8(c);
			escaped = false;
		}
		else if (value == 0x1b)
		{
			escaped = true;
		}
		else
		{
			append_UTF8(ALPHABET[value]);
		}
	}
	if (escaped)
	{
		return {};
	}
	return result;
}

bool ROBO_SIM800L::push_SMS(command& command, const std::string& phone, const std::string& message)
{
	if (command.busy() || m_state != e_states::IDLE)
	{
		return false;
	}
	if (phone.size() < 2 || phone.size() > 16 || phone.front() != '+' || phone[1] == '0' || phone.find_first_not_of("0123456789", 1) != std::string::npos)
	{
		return false;
	}
	if (message.empty() || message.size() > 160)
	{
		return false;
	}
	for (const unsigned char c: message)
	{
		if ((c < 0x20 && c != '\r' && c != '\n') || c > 0x7e)
		{
			return false;
		}
	}
	command.set(COMMAND_AT_CMGS_PREFIX + '"' + phone + '"');
	command.set_text(message);
	command.m_SMS = true;
	command.m_timeout_millis = SMS_PROMPT_TIMEOUT_MILLIS;
	push_command(command);
	return true;
}

esp_err_t ROBO_SIM800L::initialize()
{
	ROBO_UART::initialize(m_uart_port, m_TX_gpio_num, m_RX_gpio_num, UART_BAUD_RATE, UART_DRIVER_BUFFER_SIZE);
	m_command_AT_GSN.set(COMMAND_AT_GSN);
	m_command_AT_COPS.set(COMMAND_AT_COPS_QUERY);
	m_command_AT_CSQ.set(COMMAND_AT_CSQ);
	set_interval_millis(SYSTEM_UPDATE_INTERVAL_MILLIS);
	reset();
	return ESP_OK;
}

void ROBO_SIM800L::process_event()
{
	if (m_state != e_states::IDLE)
	{
		return;
	}
	switch (m_command_AT_GSN.get_state())
	{
		case command::e_states::OK:
			{
				const auto GSN = m_command_AT_GSN.get_response([](const std::string &response) { return response.size() == 15 && response.find_first_not_of("0123456789") == std::string::npos; });
				if (std::nullopt == GSN)
				{
					ESP_LOGE(TAG, "GSN: bad response");
				}
				else
				{
					m_GSN = *GSN;
				}
				m_command_AT_GSN.reset();
				break;
			}
		case command::e_states::PROMPT:
		case command::e_states::ERROR:
		case command::e_states::TIMEOUT:
			{
				ESP_LOGE(TAG, "GSN: command failed");
				m_command_AT_GSN.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	switch (m_command_AT_COPS.get_state())
	{
		case command::e_states::OK:
			{
				const auto COPS = m_command_AT_COPS.get_response([](const std::string &response) { return response.starts_with("+COPS:"); });
				if (std::nullopt == COPS)
				{
					ESP_LOGE(TAG, "COPS: bad response");
				}
				else
				{
					m_COPS = *COPS;
					m_operator.clear();
					std::string::size_type pos = m_COPS.find(DOUBLE_QUOTES);
					if (pos != std::string::npos)
					{
						++pos;
						const std::string::size_type pos_end = m_COPS.find(DOUBLE_QUOTES, pos);
						if (pos_end != std::string::npos)
						{
							m_operator = m_COPS.substr(pos, pos_end - pos);
						}
					}
				}
				m_command_AT_COPS.reset();
				break;
			}
		case command::e_states::PROMPT:
		case command::e_states::ERROR:
		case command::e_states::TIMEOUT:
			{
				ESP_LOGE(TAG, "COPS: command failed");
				m_command_AT_COPS.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	switch (m_command_AT_CSQ.get_state())
	{
		case command::e_states::OK:
			{
				m_RSSI.reset();
				m_RSSI_dBm.reset();
				const auto CSQ = m_command_AT_CSQ.get_response([](const std::string &response) { return response.starts_with("+CSQ:"); });
				if (std::nullopt == CSQ)
				{
					ESP_LOGE(TAG, "CSQ: bad response");
				}
				else
				{
					m_CSQ = *CSQ;
					std::string::size_type space_pos = m_CSQ.find(SPACE);
					if (space_pos != std::string::npos)
					{
						++space_pos;
						std::string::size_type CSQ_len = m_CSQ.find(COMMA, space_pos);
						if (CSQ_len != std::string::npos)
						{
							CSQ_len -= space_pos;
						}
						const auto RSSI = std::string_view(m_CSQ).substr(space_pos, CSQ_len);
						m_RSSI = ROBO_std::stoi_optional(RSSI, 0, RSSI_MAX);
						if (m_RSSI)
						{
							m_RSSI_dBm = -113 + *m_RSSI * 2;
						}
					}
				}
				m_command_AT_CSQ.reset();
				break;
			}
		case command::e_states::PROMPT:
		case command::e_states::ERROR:
		case command::e_states::TIMEOUT:
			{
				ESP_LOGE(TAG, "CSQ: command failed");
				m_RSSI.reset();
				m_RSSI_dBm.reset();
				m_command_AT_CSQ.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	if (m_GSN.empty() && command::e_states::NONE == m_command_AT_GSN.get_state())
	{
		push_command(m_command_AT_GSN);
	}
	if (command::e_states::NONE == m_command_AT_COPS.get_state())
	{
		push_command(m_command_AT_COPS);
	}
	if (command::e_states::NONE == m_command_AT_CSQ.get_state())
	{
		push_command(m_command_AT_CSQ);
	}
}

void ROBO_SIM800L::process_raw()
{
	uint8_t UART_buffer[UART_BUFFER_SIZE]{};
	const int length = ROBO_UART::read(m_uart_port, UART_buffer, UART_BUFFER_SIZE);
	for (int i = 0; i < length; ++i)
	{
		const char c = UART_buffer[i];
		if (LF == c || std::isprint(static_cast<unsigned char>(c)))
		{
			m_receive_buffer += c;
			if (m_receive_buffer.size() > RECEIVE_BUFFER_MAX_SIZE)
			{
				m_receive_buffer.clear();
				ESP_LOGE(TAG, "Receive buffer overflow");
			}
		}
	}
	for (size_t EOL = std::string::npos; (EOL = m_receive_buffer.find(LF)) != std::string::npos;)
	{
		std::string received_line = m_receive_buffer.substr(0, EOL);
		if (received_line == USM_SMS_READY)
		{
			m_SMS_Ready = true;
		}
		else if (received_line.starts_with(USM_CMTI))
		{
			process_CMTI(received_line);
		}
		else if (!received_line.empty())
		{
			m_receive_queue.push(std::move(received_line));
		}
		m_receive_buffer.erase(0, EOL + 1);
	}
	if (m_receive_buffer.starts_with(command::RESPONSE_PROMPT))
	{
		m_receive_queue.push(command::RESPONSE_PROMPT);
		m_receive_buffer.erase(0, command::RESPONSE_PROMPT_LENGTH);
	}
	if (m_state == e_states::SMS_RECOVERY || m_state == e_states::SMS_RECOVERY_PROBE)
	{
		process_SMS_recovery();
		return;
	}
	if (!m_command_executing)
	{
		while (!m_receive_queue.empty())
		{
			std::string received_line = std::move(m_receive_queue.front());
			m_receive_queue.pop();
			ESP_LOGW(TAG, "USM: %s", received_line.c_str());
		}
	}
	if (m_command_executing)
	{
		while (m_command_executing && !m_receive_queue.empty())
		{
			std::string received_line = std::move(m_receive_queue.front());
			m_receive_queue.pop();
			if (received_line == command::RESPONSE_OK)
			{
				if (m_command_executing->m_SMS && (m_command_executing->m_state != command::e_states::PROMPT || !m_command_executing->m_SMS_reference))
				{
					continue;
				}
				m_command_executing->m_state = command::e_states::OK;
				m_command_executing = nullptr;
			}
			else if (received_line == command::RESPONSE_PROMPT)
			{
				if (!m_command_executing->m_SMS || m_command_executing->m_state != command::e_states::EXECUTING)
				{
					continue;
				}
				m_command_executing->m_state = command::e_states::PROMPT;
				m_command_executing->m_start_millis = ROBO_timer::millis();
				const std::string text_SUB = m_command_executing->m_text + SUB;
				const int written = ROBO_UART::write(m_uart_port, text_SUB.c_str(), text_SUB.length());
				if (written < 0 || static_cast<size_t>(written) != text_SUB.length())
				{
					ESP_LOGE(TAG, "UART write failed");
					if (m_command_executing->m_SMS)
					{
						begin_SMS_recovery();
					}
					m_command_executing->m_state = command::e_states::ERROR;
					m_command_executing = nullptr;
				}
			}
			else if (received_line == command::RESPONSE_ERROR || received_line.starts_with(command::RESPONSE_CME_ERROR) || received_line.starts_with(command::RESPONSE_CMS_ERROR))
			{
				m_command_executing->m_response_queue.push(std::move(received_line));
				m_command_executing->m_state = command::e_states::ERROR;
				m_command_executing = nullptr;
			}
			else
			{
				if (m_command_executing->m_SMS && m_command_executing->m_state == command::e_states::PROMPT && received_line.starts_with("+CMGS:"))
				{
					std::string reference = received_line.substr(6);
					ROBO_std::trim(reference);
					m_command_executing->m_SMS_reference = ROBO_std::stoi_optional(reference, 0, 255);
				}
				m_command_executing->m_response_queue.push(std::move(received_line));
			}
		}
	}
	if (m_command_executing)
	{
		if ((command::e_states::EXECUTING == m_command_executing->m_state && ROBO_timer::exceeded(ROBO_timer::millis(), m_command_executing->m_start_millis, m_command_executing->m_timeout_millis)) || (command::e_states::PROMPT == m_command_executing->m_state && ROBO_timer::exceeded(ROBO_timer::millis(), m_command_executing->m_start_millis, command::PROMPT_TIMEOUT_MILLIS)))
		{
			if (m_command_executing->m_SMS)
			{
				begin_SMS_recovery();
			}
			m_command_executing->m_state = command::e_states::TIMEOUT;
			m_command_executing = nullptr;
		}
	}
	switch (m_state)
	{
		case e_states::RESET_DELAY:
			{
				if (ROBO_timer::exceeded(ROBO_timer::millis(), m_delay_millis, RESET_DELAY_MILLIS))
				{
					m_state = e_states::INITIALIZATION;
					m_initialization_state = e_initialization_states::NONE;
				}
				break;
			}
		case e_states::INITIALIZATION:
			{
				switch (m_initialization_state)
				{
					case e_initialization_states::NONE:
						{
							m_command.set(COMMAND_AT);
							execute_command(m_command);
							m_initialization_state = e_initialization_states::AT;
							break;
						}
					case e_initialization_states::AT:
						{
							switch (m_command.get_state())
							{
								case command::e_states::OK:
									{
										m_command.set(COMMAND_ATE0);
										execute_command(m_command);
										m_initialization_state = e_initialization_states::ATE0;
										break;
									}
								case command::e_states::PROMPT:
								case command::e_states::ERROR:
								case command::e_states::TIMEOUT:
									{
										m_initialization_state = e_initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case e_initialization_states::ATE0:
						{
							switch (m_command.get_state())
							{
								case command::e_states::OK:
									{
										ESP_LOGI(TAG, "waiting \"SMS Ready\"");
										m_initialization_state = e_initialization_states::WAITING_SMS_READY;
										m_delay_millis = ROBO_timer::millis();
										break;
									}
								case command::e_states::PROMPT:
								case command::e_states::ERROR:
								case command::e_states::TIMEOUT:
									{
										m_initialization_state = e_initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case e_initialization_states::WAITING_SMS_READY:
						{
							if (m_SMS_Ready)
							{
								m_command.set(COMMAND_AT_CMGF_1);
								execute_command(m_command);
								m_initialization_state = e_initialization_states::AT_CMGF_1;
							}
							else if (ROBO_timer::exceeded(ROBO_timer::millis(), m_delay_millis, SMS_READY_TIMEOUT_MILLIS))
							{
								ESP_LOGE(TAG, "SMS Ready timeout");
								m_initialization_state = e_initialization_states::FAILED;
							}
							break;
						}
					case e_initialization_states::AT_CMGF_1:
						{
							switch (m_command.get_state())
							{
								case command::e_states::OK:
									{
										m_command.set(COMMAND_AT_CNMI);
										m_command.m_timeout_millis = SMS_CNMI_TIMEOUT_MILLIS;
										execute_command(m_command);
										m_initialization_state = e_initialization_states::AT_CNMI;
										break;
									}
								case command::e_states::PROMPT:
								case command::e_states::ERROR:
								case command::e_states::TIMEOUT:
									{
										m_initialization_state = e_initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case e_initialization_states::AT_CNMI:
						{
							switch (m_command.get_state())
							{
								case command::e_states::OK:
									{
										m_initialization_state = e_initialization_states::SUCCESS;
										break;
									}
								case command::e_states::ERROR:
									{
										ROBO_log::write("SIM800L CNMI configuration failed", ROBO_log::e_level::WARNING);
										m_initialization_state = e_initialization_states::SUCCESS;
										break;
									}
								case command::e_states::PROMPT:
								case command::e_states::TIMEOUT:
									{
										m_initialization_state = e_initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case e_initialization_states::SUCCESS:
						{
							ROBO_log::write("SIM800L initialized");
							m_state = e_states::IDLE;
							break;
						}
					case e_initialization_states::FAILED:
						{
							ROBO_log::write("SIM800L initialization failed", ROBO_log::e_level::ERROR);
							m_state = e_states::INITIALIZATION_FAILED;
							break;
						}
				}
				break;
			}
		case e_states::INITIALIZATION_FAILED:
			{
				break;
			}
			case e_states::IDLE:
			{
				if (m_command_executing || !m_receive_queue.empty())
				{
					break;
				}
				if (!m_commands_queue.empty())
				{
					execute_command(m_commands_queue.front());
					m_commands_queue.pop();
				}
				else if (m_SMS_PDU && m_SMS_PDU_state == e_SMS_PDU_states::DELETE_PENDING)
				{
					m_state = e_states::SMS_READ;
					execute_SMS_read_command(e_SMS_read_states::AT_DELETE_CPMS, COMMAND_AT_CPMS_PREFIX + '"' + m_SMS_locations.front().m_memory + '"');
				}
				else if (!m_SMS_locations.empty() && !m_SMS_PDU)
				{
					m_state = e_states::SMS_READ;
					execute_SMS_read_command(e_SMS_read_states::AT_CPMS, COMMAND_AT_CPMS_PREFIX + '"' + m_SMS_locations.front().m_memory + '"');
				}
				else if (!m_SMS_PDU)
				{
					process_SMS_scan();
				}
				break;
			}
		case e_states::SMS_READ:
			{
				process_SMS_read();
				break;
			}
		case e_states::SMS_RECOVERY:
		case e_states::SMS_RECOVERY_PROBE:
		case e_states::SMS_RECOVERY_FAILED:
			{
				break;
			}
	}
}
