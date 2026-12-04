#include "SIM800L.h"
#include <array>
#include <charconv>
#include <cctype>
#include <esp_log.h>

void ROBO_SIM800L::execute_command(__command& command)
{
	execute_command(&command);
}

void ROBO_SIM800L::execute_command(__command* command)
{
	if (nullptr == command_executing_)
	{
		command_executing_ = command;
		const std::string command_EOL = command_executing_->command_ + command_executing_->EOL_;
		const int written = ROBO_UART::write(uart_port_, command_EOL.c_str(), command_EOL.length());
		if (written < 0 || static_cast<size_t>(written) != command_EOL.length())
		{
			ESP_LOGE(TAG, "UART write failed");
			if (command_executing_->SMS_)
			{
				begin_SMS_recovery();
			}
			command_executing_->state_ = __command::__states::ERROR;
			command_executing_ = nullptr;
			return;
		}
		command_executing_->start_millis_ = ROBO_timer::millis();
		command_executing_->state_ = __command::__states::EXECUTING;
	}
}

void ROBO_SIM800L::reset()
{
	if (command_executing_)
	{
		command_executing_->reset();
		command_executing_ = nullptr;
	}
	if (RST_gpio_num_ != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_output(RST_gpio_num_);
		ROBO_GPIO::set_level(RST_gpio_num_, RST_SET);
		vTaskDelay(pdMS_TO_TICKS(RST_DELAY));
		ROBO_GPIO::set_level(RST_gpio_num_, RST_UNSET);
	}
	delay_millis_ = ROBO_timer::millis();
	state_ = __states::RESET_DELAY;
	initialization_state_ = __initialization_states::NONE;
	SMS_Ready_ = false;
	SMS_recovery_CMGF_ = false;
	GSN_.clear();
	COPS_.clear();
	operator_.clear();
	CSQ_.clear();
	RSSI_.reset();
	RSSI_dBm_.reset();
	command_AT_GSN_.reset();
	command_AT_COPS_.reset();
	command_AT_CSQ_.reset();
	while (!commands_queue_.empty())
	{
		commands_queue_.front()->reset();
		commands_queue_.pop();
	}
	SMS_locations_.clear();
	SMS_PDU_.reset();
	SMS_PDU_state_ = __SMS_PDU_states::READY;
	command_SMS_read_.reset();
	SMS_read_state_ = __SMS_read_states::AT_CPMS;
	SMS_scan_requested_ = true;
	SMS_scan_memory_ = SMS_SCAN_MEMORIES_COUNT;
	SMS_scan_index_ = 0;
	SMS_scan_total_ = 0;
	receive_buffer_.clear();
	while (!receive_queue_.empty())
	{
		receive_queue_.pop();
	}
}

void ROBO_SIM800L::begin_SMS_recovery()
{
	ESP_LOGW(TAG, "SMS recovery");
	SMS_recovery_CMGF_ = false;
	delay_millis_ = ROBO_timer::millis();
	state_ = __states::SMS_RECOVERY;
}

void ROBO_SIM800L::fail_SMS_recovery()
{
	ESP_LOGE(TAG, "SMS recovery failed");
	state_ = __states::SMS_RECOVERY_FAILED;
	while (!commands_queue_.empty())
	{
		commands_queue_.front()->state_ = __command::__states::ERROR;
		commands_queue_.pop();
	}
	RSSI_.reset();
	RSSI_dBm_.reset();
}

void ROBO_SIM800L::process_SMS_recovery()
{
	bool completed = false;
	while (!receive_queue_.empty())
	{
		const std::string response = receive_queue_.front();
		receive_queue_.pop();
		if (response == __command::RESPONSE_PROMPT)
		{
			if (ROBO_UART::write(uart_port_, ESC, 1) != 1)
			{
				fail_SMS_recovery();
				return;
			}
			SMS_recovery_CMGF_ = false;
			completed = false;
			continue;
		}
		if (state_ == __states::SMS_RECOVERY)
		{
			if (response == __command::RESPONSE_OK || response == __command::RESPONSE_ERROR || response.starts_with(__command::RESPONSE_CME_ERROR) || response.starts_with(__command::RESPONSE_CMS_ERROR))
			{
				completed = true;
			}
		}
		else
		{
			if (response == "+CMGF: 1")
			{
				SMS_recovery_CMGF_ = true;
			}
			else if (response == __command::RESPONSE_OK &&
					SMS_recovery_CMGF_)
			{
				completed = true;
			}
		}
	}
	const auto now = ROBO_timer::millis();
	if (state_ == __states::SMS_RECOVERY)
	{
		if (completed || ROBO_timer::exceeded(now, delay_millis_, SMS_RECOVERY_TIMEOUT_MILLIS))
		{
			const std::string command = completed ? "AT+CMGF?\r\n" : "\x1b\rAT+CMGF?\r\n";
			const int written = ROBO_UART::write(uart_port_, command.c_str(), command.size());
			if (written < 0 || static_cast<size_t>(written) != command.size())
			{
				fail_SMS_recovery();
				return;
			}
			SMS_recovery_CMGF_ = false;
			delay_millis_ = ROBO_timer::millis();
			state_ = __states::SMS_RECOVERY_PROBE;
		}
	}
	else if (completed)
	{
		ESP_LOGI(TAG, "SMS recovery completed");
		state_ = __states::IDLE;
	}
	else if (ROBO_timer::exceeded(now, delay_millis_, SMS_RECOVERY_PROBE_TIMEOUT_MILLIS))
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
	for (const auto& location: SMS_locations_)
	{
		if (location.memory_ == memory && location.index_ == *index)
		{
			SMS_scan_requested_ = true;
			return;
		}
	}
	if (SMS_locations_.size() >= SMS_LOCATIONS_MAX_SIZE)
	{
		ESP_LOGW(TAG, "SMS locations queue overflow");
		SMS_scan_requested_ = true;
		return;
	}
	SMS_locations_.push_back({memory, *index});
	ESP_LOGI(TAG, "SMS queued: %s,%d", memory.c_str(), *index);
}

void ROBO_SIM800L::execute_SMS_read_command(const __SMS_read_states state, const std::string& command)
{
	SMS_read_state_ = state;
	command_SMS_read_.set(command);
	command_SMS_read_.timeout_millis_ = SMS_READ_TIMEOUT_MILLIS;
	execute_command(command_SMS_read_);
}

string_optional_t ROBO_SIM800L::read_SMS_PDU()
{
	const auto header = command_SMS_read_.get_response([](const std::string& response) { return response.starts_with("+CMGR:"); });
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
	const auto PDU = command_SMS_read_.get_response();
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
	const auto response = command_SMS_read_.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); });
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
	ESP_LOGI(TAG, "SMS memory %s: %d/%d", SMS_SCAN_MEMORIES[SMS_scan_memory_], *used, *total);
	return *used ? *total : 0;
}

void ROBO_SIM800L::process_SMS_scan()
{
	if (SMS_scan_memory_ == SMS_SCAN_MEMORIES_COUNT)
	{
		if (!SMS_scan_requested_)
		{
			return;
		}
		SMS_scan_requested_ = false;
		SMS_scan_memory_ = 0;
		SMS_scan_index_ = 0;
		SMS_scan_total_ = 0;
		ESP_LOGI(TAG, "SMS scan started");
	}
	const char* memory = SMS_SCAN_MEMORIES[SMS_scan_memory_];
	if (SMS_scan_index_ == 0)
	{
		state_ = __states::SMS_READ;
		execute_SMS_read_command(__SMS_read_states::AT_SCAN_CPMS, COMMAND_AT_CPMS_PREFIX + '"' + memory + '"');
		return;
	}
	if (SMS_scan_index_ <= SMS_scan_total_)
	{
		SMS_locations_.push_back({memory, SMS_scan_index_, true});
		++SMS_scan_index_;
		return;
	}
	++SMS_scan_memory_;
	SMS_scan_index_ = 0;
	SMS_scan_total_ = 0;
	if (SMS_scan_memory_ == SMS_SCAN_MEMORIES_COUNT)
	{
		ESP_LOGI(TAG, "SMS scan completed");
	}
}

void ROBO_SIM800L::finish_SMS_delete(const bool success)
{
	const auto& location = SMS_locations_.front();

	if (success)
	{
		ESP_LOGI(TAG, "SMS deleted: %s,%d", location.memory_.c_str(), location.index_);
		SMS_PDU_.reset();
		SMS_locations_.pop_front();
		SMS_PDU_state_ = __SMS_PDU_states::READY;
	}
	else
	{
		ESP_LOGE(TAG, "SMS delete failed: %s,%d", location.memory_.c_str(), location.index_);
		SMS_PDU_state_ = __SMS_PDU_states::DELETE_FAILED;
	}
	command_SMS_read_.reset();
	state_ = __states::IDLE;
}

void ROBO_SIM800L::process_SMS_read()
{
	if (command_SMS_read_.busy() || !receive_queue_.empty())
	{
		return;
	}
	using states = __SMS_read_states;
	using command_states = __command::__states;
	const auto fail = [this]()
	{
		ESP_LOGE(TAG, "SMS read synchronization failed");
		SMS_PDU_.reset();
		command_SMS_read_.reset();
		fail_SMS_recovery();
	};
	const bool OK = command_SMS_read_.get_state() == command_states::OK;
	const bool ERROR = command_SMS_read_.get_state() == command_states::ERROR && !command_SMS_read_.response_queue_.empty();
	if (!OK && !ERROR)
	{
		fail();
		return;
	}
	switch (SMS_read_state_)
	{
		case states::AT_CPMS:
			{
				if (!OK)
				{
					ESP_LOGW(TAG, "SMS memory selection failed");
					SMS_locations_.pop_front();
					command_SMS_read_.reset();
					state_ = __states::IDLE;
					break;
				}
				if (!command_SMS_read_.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::AT_CMGF_0, COMMAND_AT_CMGF_0);
				break;
			}
		case states::AT_CMGF_0:
			{
				if (OK)
				{
					execute_SMS_read_command(states::VERIFY_PDU, COMMAND_AT_CMGF_QUERY);
				}
				else
				{
					execute_SMS_read_command(states::AT_CMGF_1, COMMAND_AT_CMGF_1);
				}
				break;
			}
		case states::VERIFY_PDU:
			{
				if (!OK || !command_SMS_read_.get_response([](const std::string& response) { return response == "+CMGF: 0"; }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::AT_CMGR, COMMAND_AT_CMGR_PREFIX + std::to_string(SMS_locations_.front().index_));
				break;
			}

		case states::AT_CMGR:
			{
				if (OK)
				{
					SMS_PDU_ = read_SMS_PDU();
				}
				execute_SMS_read_command(states::AT_CMGF_1, COMMAND_AT_CMGF_1);
				break;
			}

		case states::AT_CMGF_1:
			{
				if (!OK)
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::VERIFY_TEXT, COMMAND_AT_CMGF_QUERY);
				break;
			}
		case states::VERIFY_TEXT:
			{
				if (!OK || !command_SMS_read_.get_response([](const std::string& response) { return response == "+CMGF: 1"; }))
				{
					fail();
					break;
				}
				if (SMS_PDU_)
				{
					SMS_PDU_state_ = __SMS_PDU_states::READY;
					ESP_LOGI(TAG, "SMS PDU ready: %s,%d", SMS_locations_.front().memory_.c_str(), SMS_locations_.front().index_);
				}
				else
				{
					if (SMS_locations_.front().scan_)
					{
						ESP_LOGD(TAG, "SMS scan miss: %s,%d", SMS_locations_.front().memory_.c_str(), SMS_locations_.front().index_);
					}
					else
					{
						ESP_LOGW(TAG, "SMS read failed");
					}
					SMS_locations_.pop_front();
				}
				command_SMS_read_.reset();
				state_ = __states::IDLE;
				break;
			}
		case states::AT_DELETE_CPMS:
			{
				if (!OK)
				{
					finish_SMS_delete(false);
					break;
				}
				if (!command_SMS_read_.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::AT_CMGD, COMMAND_AT_CMGD_PREFIX + std::to_string(SMS_locations_.front().index_) + ",0");
				break;
			}
		case states::AT_CMGD:
			{
				finish_SMS_delete(OK);
				break;
			}
		case states::AT_SCAN_CPMS:
			{
				if (OK)
				{
					const auto capacity = read_SMS_scan_capacity();
					if (!capacity)
					{
						fail();
						break;
					}
					SMS_scan_total_ = *capacity;
				}
				else
				{
					ESP_LOGW(TAG, "SMS scan memory unavailable: %s", SMS_SCAN_MEMORIES[SMS_scan_memory_]);
					SMS_scan_total_ = 0;
				}
				SMS_scan_index_ = 1;
				command_SMS_read_.reset();
				state_ = __states::IDLE;
				break;
			}
	}
}

std::optional<ROBO_SIM800L::__SMS_PDU> ROBO_SIM800L::get_SMS_PDU()
{
	if (state_ != __states::IDLE || !SMS_PDU_ || SMS_locations_.empty() || SMS_PDU_state_ != __SMS_PDU_states::READY)
	{
		return {};
	}
	__SMS_PDU result {SMS_locations_.front().memory_, SMS_locations_.front().index_, *SMS_PDU_ };
	SMS_PDU_state_ = __SMS_PDU_states::DELIVERED;
	return result;
}

bool ROBO_SIM800L::acknowledge_SMS_PDU()
{
	if (!SMS_PDU_ || SMS_locations_.empty() || SMS_PDU_state_ != __SMS_PDU_states::DELIVERED)
	{
		return false;
	}
	SMS_PDU_state_ = __SMS_PDU_states::DELETE_PENDING;
	return true;
}

std::optional<ROBO_SIM800L::__SMS_message> ROBO_SIM800L::decode_SMS_PDU(const __SMS_PDU& PDU)
{
	const auto& hex = PDU.PDU_;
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
	__SMS_message result{PDU.memory_, PDU.index_, "+", {}};
	for (size_t i = 0; i < digits; ++i)
	{
		const unsigned int digit = (bytes[pos + i / 2] >> (4 * (i % 2))) & 0x0f;
		if (digit > 9 || (i == 0 && digit == 0))
		{
			return {};
		}
		result.phone_ += static_cast<char>('0' + digit);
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
			result.text_ += static_cast<char>(c);
		}
		else if (c < 0x800)
		{
			result.text_ += static_cast<char>(0xc0 | (c >> 6));
			result.text_ += static_cast<char>(0x80 | (c & 0x3f));
		}
		else
		{
			result.text_ += static_cast<char>(0xe0 | (c >> 12));
			result.text_ += static_cast<char>(0x80 | ((c >> 6) & 0x3f));
			result.text_ += static_cast<char>(0x80 | (c & 0x3f));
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
	static constexpr char32_t ALPHABET[] =
		U"@£$¥èéùìòÇ\nØø\rÅå"
		U"Δ_ΦΓΛΩΠΨΣΘΞ\x1bÆæßÉ"
		U" !\"#¤%&'()*+,-./"
		U"0123456789:;<=>?"
		U"¡ABCDEFGHIJKLMNOPQRSTUVWXYZÄÖÑÜ§"
		U"¿abcdefghijklmnopqrstuvwxyzäöñüà";
	static_assert(sizeof(ALPHABET) / sizeof(ALPHABET[0]) == 129);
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

bool ROBO_SIM800L::push_SMS(__command& command, const std::string& phone, const std::string& message)
{
	if (command.busy() || state_ != __states::IDLE)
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
	command.SMS_ = true;
	command.timeout_millis_ = SMS_PROMPT_TIMEOUT_MILLIS;
	push_command(command);
	return true;
}

esp_err_t ROBO_SIM800L::initialize()
{
	ROBO_UART::initialize(uart_port_, TX_gpio_num_, RX_gpio_num_, UART_BAUD_RATE, UART_DRIVER_BUFFER_SIZE);
	command_AT_GSN_.set(COMMAND_AT_GSN);
	command_AT_COPS_.set(COMMAND_AT_COPS_QUERY);
	command_AT_CSQ_.set(COMMAND_AT_CSQ);
	set_interval_millis(SYSTEM_UPDATE_INTERVAL_MILLIS);
	reset();
	return ESP_OK;
}

void ROBO_SIM800L::process_event()
{
	if (state_ != __states::IDLE)
	{
		return;
	}
	switch (command_AT_GSN_.get_state())
	{
		case __command::__states::OK:
			{
				const auto GSN = command_AT_GSN_.get_response([](const std::string &response) { return response.size() == 15 && response.find_first_not_of("0123456789") == std::string::npos; });
				if (std::nullopt == GSN)
				{
					ESP_LOGE(TAG, "GSN: bad response");
				}
				else
				{
					GSN_ = *GSN;
				}
				command_AT_GSN_.reset();
				break;
			}
		case __command::__states::PROMPT:
		case __command::__states::ERROR:
		case __command::__states::TIMEOUT:
			{
				ESP_LOGE(TAG, "GSN: command failed");
				command_AT_GSN_.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	switch (command_AT_COPS_.get_state())
	{
		case __command::__states::OK:
			{
				const auto COPS = command_AT_COPS_.get_response([](const std::string &response) { return response.starts_with("+COPS:"); });
				if (std::nullopt == COPS)
				{
					ESP_LOGE(TAG, "COPS: bad response");
				}
				else
				{
					COPS_ = *COPS;
					operator_.clear();
					std::string::size_type pos = COPS_.find(DOUBLE_QUOTES);
					if (pos != std::string::npos)
					{
						++pos;
						const std::string::size_type pos_end = COPS_.find(DOUBLE_QUOTES, pos);
						if (pos_end != std::string::npos)
						{
							operator_ = COPS_.substr(pos, pos_end - pos);
						}
					}
				}
				command_AT_COPS_.reset();
				break;
			}
		case __command::__states::PROMPT:
		case __command::__states::ERROR:
		case __command::__states::TIMEOUT:
			{
				ESP_LOGE(TAG, "COPS: command failed");
				command_AT_COPS_.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	switch (command_AT_CSQ_.get_state())
	{
		case __command::__states::OK:
			{
				RSSI_.reset();
				RSSI_dBm_.reset();
				const auto CSQ = command_AT_CSQ_.get_response([](const std::string &response) { return response.starts_with("+CSQ:"); });
				if (std::nullopt == CSQ)
				{
					ESP_LOGE(TAG, "CSQ: bad response");
				}
				else
				{
					CSQ_ = *CSQ;
					std::string::size_type space_pos = CSQ_.find(SPACE);
					if (space_pos != std::string::npos)
					{
						++space_pos;
						std::string::size_type CSQ_len = CSQ_.find(COMMA, space_pos);
						if (CSQ_len != std::string::npos)
						{
							CSQ_len -= space_pos;
						}
						const std::string RSSI = CSQ_.substr(space_pos, CSQ_len);
						RSSI_ = ROBO_std::stoi_optional(RSSI, 0, RSSI_MAX);
						if (RSSI_)
						{
							RSSI_dBm_ = -113 + *RSSI_ * 2;
						}
					}
				}
				command_AT_CSQ_.reset();
				break;
			}
		case __command::__states::PROMPT:
		case __command::__states::ERROR:
		case __command::__states::TIMEOUT:
			{
				ESP_LOGE(TAG, "CSQ: command failed");
				RSSI_.reset();
				RSSI_dBm_.reset();
				command_AT_CSQ_.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	if (GSN_.empty() && __command::__states::NONE == command_AT_GSN_.get_state())
	{
		push_command(command_AT_GSN_);
	}
	if (__command::__states::NONE == command_AT_COPS_.get_state())
	{
		push_command(command_AT_COPS_);
	}
	if (__command::__states::NONE == command_AT_CSQ_.get_state())
	{
		push_command(command_AT_CSQ_);
	}
}

void ROBO_SIM800L::process_raw()
{
	uint8_t UART_buffer[UART_BUFFER_SIZE]{};
	const int length = ROBO_UART::read(uart_port_, UART_buffer, UART_BUFFER_SIZE);
	for (int i = 0; i < length; ++i)
	{
		const char c = UART_buffer[i];
		if (LF == c || std::isprint(static_cast<unsigned char>(c)))
		{
			receive_buffer_ += c;
			if (receive_buffer_.size() > RECEIVE_BUFFER_MAX_SIZE)
			{
				receive_buffer_.clear();
				ESP_LOGE(TAG, "Receive buffer overflow");
			}
		}
	}
	for (size_t EOL = std::string::npos; (EOL = receive_buffer_.find(LF)) != std::string::npos;)
	{
		std::string received_line = receive_buffer_.substr(0, EOL);
		if (received_line == USM_SMS_READY)
		{
			SMS_Ready_ = true;
		}
		else if (received_line.starts_with(USM_CMTI))
		{
			process_CMTI(received_line);
		}
		else if (!received_line.empty())
		{
			receive_queue_.push(received_line);
		}
		receive_buffer_ = receive_buffer_.substr(EOL + 1);
	}
	if (receive_buffer_.substr(0, __command::RESPONSE_PROMPT_LENGTH) == __command::RESPONSE_PROMPT)
	{
		receive_queue_.push(__command::RESPONSE_PROMPT);
		receive_buffer_ = receive_buffer_.substr(__command::RESPONSE_PROMPT_LENGTH);
	}
	if (state_ == __states::SMS_RECOVERY || state_ == __states::SMS_RECOVERY_PROBE)
	{
		process_SMS_recovery();
		return;
	}
	if (!command_executing_)
	{
		while (!receive_queue_.empty())
		{
			std::string received_line = receive_queue_.front();
			receive_queue_.pop();
			ESP_LOGW(TAG, "USM: %s", received_line.c_str());
		}
	}
	if (command_executing_)
	{
		while (command_executing_ && !receive_queue_.empty())
		{
			std::string received_line = receive_queue_.front();
			receive_queue_.pop();
			if (received_line == __command::RESPONSE_OK)
			{
				if (command_executing_->SMS_ && (command_executing_->state_ != __command::__states::PROMPT || !command_executing_->SMS_reference_))
				{
					continue;
				}
				command_executing_->state_ = __command::__states::OK;
				command_executing_ = nullptr;
			}
			else if (received_line == __command::RESPONSE_PROMPT)
			{
				if (!command_executing_->SMS_ || command_executing_->state_ != __command::__states::EXECUTING)
				{
					continue;
				}
				command_executing_->state_ = __command::__states::PROMPT;
				command_executing_->start_millis_ = ROBO_timer::millis();
				const std::string text_SUB = command_executing_->text_ + SUB;
				const int written = ROBO_UART::write(uart_port_, text_SUB.c_str(), text_SUB.length());
				if (written < 0 || static_cast<size_t>(written) != text_SUB.length())
				{
					ESP_LOGE(TAG, "UART write failed");
					if (command_executing_->SMS_)
					{
						begin_SMS_recovery();
					}
					command_executing_->state_ = __command::__states::ERROR;
					command_executing_ = nullptr;
				}
			}
			else if (received_line == __command::RESPONSE_ERROR || received_line.starts_with(__command::RESPONSE_CME_ERROR) || received_line.starts_with(__command::RESPONSE_CMS_ERROR))
			{
				command_executing_->response_queue_.push(received_line);
				command_executing_->state_ = __command::__states::ERROR;
				command_executing_ = nullptr;
			}
			else
			{
				if (command_executing_->SMS_ && command_executing_->state_ == __command::__states::PROMPT && received_line.starts_with("+CMGS:"))
				{
					std::string reference = received_line.substr(6);
					ROBO_std::trim(reference);
					command_executing_->SMS_reference_ = ROBO_std::stoi_optional(reference, 0, 255);
				}
				command_executing_->response_queue_.push(received_line);
			}
		}
	}
	if (command_executing_)
	{
		if ((__command::__states::EXECUTING == command_executing_->state_ && ROBO_timer::exceeded(ROBO_timer::millis(), command_executing_->start_millis_, command_executing_->timeout_millis_)) || (__command::__states::PROMPT == command_executing_->state_ && ROBO_timer::exceeded(ROBO_timer::millis(), command_executing_->start_millis_, __command::PROMPT_TIMEOUT_MILLIS)))
		{
			if (command_executing_->SMS_)
			{
				begin_SMS_recovery();
			}
			command_executing_->state_ = __command::__states::TIMEOUT;
			command_executing_ = nullptr;
		}
	}
	switch (state_)
	{
		case __states::RESET_DELAY:
			{
				if (ROBO_timer::exceeded(ROBO_timer::millis(), delay_millis_, RESET_DELAY_MILLIS))
				{
					state_ = __states::INITIALIZATION;
					initialization_state_ = __initialization_states::NONE;
				}
				break;
			}
		case __states::INITIALIZATION:
			{
				switch (initialization_state_)
				{
					case __initialization_states::NONE:
						{
							command_.set(COMMAND_AT);
							execute_command(command_);
							initialization_state_ = __initialization_states::AT;
							break;
						}
					case __initialization_states::AT:
						{
							switch (command_.get_state())
							{
								case __command::__states::OK:
									{
										command_.set(COMMAND_ATE0);
										execute_command(command_);
										initialization_state_ = __initialization_states::ATE0;
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::ERROR:
								case __command::__states::TIMEOUT:
									{
										initialization_state_ = __initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case __initialization_states::ATE0:
						{
							switch (command_.get_state())
							{
								case __command::__states::OK:
									{
										ESP_LOGI(TAG, "waiting \"SMS Ready\"");
										initialization_state_ = __initialization_states::WAITING_SMS_READY;
										delay_millis_ = ROBO_timer::millis();
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::ERROR:
								case __command::__states::TIMEOUT:
									{
										initialization_state_ = __initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case __initialization_states::WAITING_SMS_READY:
						{
							if (SMS_Ready_)
							{
								command_.set(COMMAND_AT_CMGF_1);
								execute_command(command_);
								initialization_state_ = __initialization_states::AT_CMGF_1;
							}
							else if (ROBO_timer::exceeded(ROBO_timer::millis(), delay_millis_, SMS_READY_TIMEOUT_MILLIS))
							{
								ESP_LOGE(TAG, "SMS Ready timeout");
								initialization_state_ = __initialization_states::FAILED;
							}
							break;
						}
					case __initialization_states::AT_CMGF_1:
						{
							switch (command_.get_state())
							{
								case __command::__states::OK:
									{
										command_.set(COMMAND_AT_CNMI);
										command_.timeout_millis_ = SMS_CNMI_TIMEOUT_MILLIS;
										execute_command(command_);
										initialization_state_ = __initialization_states::AT_CNMI;
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::ERROR:
								case __command::__states::TIMEOUT:
									{
										initialization_state_ = __initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case __initialization_states::AT_CNMI:
						{
							switch (command_.get_state())
							{
								case __command::__states::OK:
									{
										initialization_state_ = __initialization_states::SUCCESS;
										break;
									}
								case __command::__states::ERROR:
									{
										ESP_LOGE(TAG, "CNMI configuration failed");
										initialization_state_ = __initialization_states::SUCCESS;
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::TIMEOUT:
									{
										initialization_state_ = __initialization_states::FAILED;
										break;
									}
								default:
									{
										break;
									}
							}
							break;
						}
					case __initialization_states::SUCCESS:
						{
							ESP_LOGI(TAG, "successfully initialized");
							state_ = __states::IDLE;
							break;
						}
					case __initialization_states::FAILED:
						{
							ESP_LOGE(TAG, "initialization failed");
							state_ = __states::INITIALIZATION_FAILED;
							break;
						}
				}
				break;
			}
		case __states::INITIALIZATION_FAILED:
			{
				break;
			}
			case __states::IDLE:
			{
				if (command_executing_ || !receive_queue_.empty())
				{
					break;
				}
				if (!commands_queue_.empty())
				{
					execute_command(commands_queue_.front());
					commands_queue_.pop();
				}
				else if (SMS_PDU_ && SMS_PDU_state_ == __SMS_PDU_states::DELETE_PENDING)
				{
					state_ = __states::SMS_READ;
					execute_SMS_read_command(__SMS_read_states::AT_DELETE_CPMS, COMMAND_AT_CPMS_PREFIX + '"' + SMS_locations_.front().memory_ + '"');
				}
				else if (!SMS_locations_.empty() && !SMS_PDU_)
				{
					state_ = __states::SMS_READ;
					execute_SMS_read_command(__SMS_read_states::AT_CPMS, COMMAND_AT_CPMS_PREFIX + '"' + SMS_locations_.front().memory_ + '"');
				}
				else if (!SMS_PDU_)
				{
					process_SMS_scan();
				}
				break;
			}
		case __states::SMS_READ:
			{
				process_SMS_read();
				break;
			}
		case __states::SMS_RECOVERY:
		case __states::SMS_RECOVERY_PROBE:
		case __states::SMS_RECOVERY_FAILED:
			{
				break;
			}
	}
}
