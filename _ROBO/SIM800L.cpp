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
	if (nullptr == _command_executing)
	{
		_command_executing = command;
		const std::string command_EOL = _command_executing->_command + _command_executing->_EOL;
		const int written = ROBO_UART::write(_uart_port, command_EOL.c_str(), command_EOL.length());
		if (written < 0 || static_cast<size_t>(written) != command_EOL.length())
		{
			ESP_LOGE(__TAG, "UART write failed");
			if (_command_executing->_SMS)
			{
				begin_SMS_recovery();
			}
			_command_executing->_state = __command::__states::ERROR;
			_command_executing = nullptr;
			return;
		}
		_command_executing->_start_millis = ROBO_timer::millis();
		_command_executing->_state = __command::__states::EXECUTING;
	}
}

void ROBO_SIM800L::reset()
{
	if (_command_executing)
	{
		_command_executing->reset();
		_command_executing = nullptr;
	}
	if (_RST_gpio_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_output(_RST_gpio_num);
		ROBO_GPIO::set_level(_RST_gpio_num, __RST_set);
		vTaskDelay(pdMS_TO_TICKS(__RST_delay));
		ROBO_GPIO::set_level(_RST_gpio_num, __RST_unset);
	}
	_delay_millis = ROBO_timer::millis();
	_state = __states::RESET_DELAY;
	_initialization_state = __initialization_states::NONE;
	_SMS_Ready = false;
	_SMS_recovery_CMGF = false;
	_GSN.clear();
	_COPS.clear();
	_operator.clear();
	_CSQ.clear();
	_RSSI.reset();
	_RSSI_dBm.reset();
	_command_AT_GSN.reset();
	_command_AT_COPS_.reset();
	_command_AT_CSQ.reset();
	while (!_commands_queue.empty())
	{
		_commands_queue.front()->reset();
		_commands_queue.pop();
	}
	_SMS_locations.clear();
	_SMS_PDU.reset();
	_SMS_PDU_state = __SMS_PDU_states::READY;
	_command_SMS_read.reset();
	_SMS_read_state = __SMS_read_states::AT_CPMS;
	_SMS_scan_requested = true;
	_SMS_scan_memory = __SMS_scan_memories_count;
	_SMS_scan_index = 0;
	_SMS_scan_total = 0;
	_receive_buffer.clear();
	while (!_receive_queue.empty())
	{
		_receive_queue.pop();
	}
}

void ROBO_SIM800L::begin_SMS_recovery()
{
	ESP_LOGW(__TAG, "SMS recovery");
	_SMS_recovery_CMGF = false;
	_delay_millis = ROBO_timer::millis();
	_state = __states::SMS_RECOVERY;
}

void ROBO_SIM800L::fail_SMS_recovery()
{
	ESP_LOGE(__TAG, "SMS recovery failed");
	_state = __states::SMS_RECOVERY_FAILED;
	while (!_commands_queue.empty())
	{
		_commands_queue.front()->_state = __command::__states::ERROR;
		_commands_queue.pop();
	}
	_RSSI.reset();
	_RSSI_dBm.reset();
}

void ROBO_SIM800L::process_SMS_recovery()
{
	bool completed = false;
	while (!_receive_queue.empty())
	{
		const std::string response = _receive_queue.front();
		_receive_queue.pop();
		if (response == __command::__response_PROMPT)
		{
			if (ROBO_UART::write(_uart_port, __ESC, 1) != 1)
			{
				fail_SMS_recovery();
				return;
			}
			_SMS_recovery_CMGF = false;
			completed = false;
			continue;
		}
		if (_state == __states::SMS_RECOVERY)
		{
			if (response == __command::__response_OK || response == __command::__response_ERROR || response.starts_with(__command::__response_CME_ERROR) || response.starts_with(__command::__response_CMS_ERROR))
			{
				completed = true;
			}
		}
		else
		{
			if (response == "+CMGF: 1")
			{
				_SMS_recovery_CMGF = true;
			}
			else if (response == __command::__response_OK &&
					_SMS_recovery_CMGF)
			{
				completed = true;
			}
		}
	}
	const auto now = ROBO_timer::millis();
	if (_state == __states::SMS_RECOVERY)
	{
		if (completed || ROBO_timer::exceeded(now, _delay_millis, __SMS_recovery_timeout_millis))
		{
			const std::string command = completed ? "AT+CMGF?\r\n" : "\x1b\rAT+CMGF?\r\n";
			const int written = ROBO_UART::write(_uart_port, command.c_str(), command.size());
			if (written < 0 || static_cast<size_t>(written) != command.size())
			{
				fail_SMS_recovery();
				return;
			}
			_SMS_recovery_CMGF = false;
			_delay_millis = ROBO_timer::millis();
			_state = __states::SMS_RECOVERY_PROBE;
		}
	}
	else if (completed)
	{
		ESP_LOGI(__TAG, "SMS recovery completed");
		_state = __states::IDLE;
	}
	else if (ROBO_timer::exceeded(now, _delay_millis, __SMS_recovery_probe_timeout_millis))
	{
		fail_SMS_recovery();
	}
}

void ROBO_SIM800L::process_CMTI(const std::string& response)
{
	const std::string value = response.substr(6);
	const auto comma = value.find(__comma);
	if (comma == std::string::npos)
	{
		ESP_LOGW(__TAG, "Invalid CMTI");
		return;
	}
	std::string memory = value.substr(0, comma);
	std::string index_string = value.substr(comma + 1);
	ROBO_std::trim(memory);
	ROBO_std::trim(index_string);
	if (memory != "\"SM\"" && memory != "\"ME\"")
	{
		ESP_LOGW(__TAG, "Unsupported SMS memory: %s", memory.c_str());
		return;
	}
	const auto index = ROBO_std::stoi_optional(index_string);
	if (!index || *index <= 0)
	{
		ESP_LOGW(__TAG, "Invalid SMS index");
		return;
	}
	memory = memory.substr(1, 2);
	for (const auto& location: _SMS_locations)
	{
		if (location._memory == memory && location._index == *index)
		{
			if (location._scan)
			{
				_SMS_scan_requested = true;
			}
			return;
		}
	}
	if (_SMS_locations.size() >= __SMS_locations_max_size)
	{
		ESP_LOGW(__TAG, "SMS locations queue overflow");
		_SMS_scan_requested = true;
		return;
	}
	_SMS_locations.push_back({memory, *index});
	ESP_LOGI(__TAG, "SMS queued: %s,%d", memory.c_str(), *index);
}

void ROBO_SIM800L::execute_SMS_read_command(const __SMS_read_states state, const std::string& command)
{
	_SMS_read_state = state;
	_command_SMS_read.set(command);
	_command_SMS_read._timeout_millis = __SMS_read_timeout_millis;
	execute_command(_command_SMS_read);
}

__type_string_optional ROBO_SIM800L::read_SMS_PDU()
{
	const auto header = _command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CMGR:"); });
	if (!header)
	{
		return {};
	}
	const auto first = header->find(__comma);
	const auto last = header->rfind(__comma);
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
	const auto PDU = _command_SMS_read.get_response();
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

__type_int_optional ROBO_SIM800L::read_SMS_scan_capacity()
{
	const auto response = _command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); });
	if (!response)
	{
		return {};
	}
	const auto first = response->find(__comma);
	if (first == std::string::npos)
	{
		return {};
	}
	const auto second = response->find(__comma, first + 1);
	if (second == std::string::npos)
	{
		return {};
	}
	std::string used_string = response->substr(6, first - 6);
	std::string total_string = response->substr(first + 1, second - first - 1);
	ROBO_std::trim(used_string);
	ROBO_std::trim(total_string);
	const auto total = ROBO_std::stoi_optional(total_string, 0, __SMS_scan_max_slots);
	if (!total)
	{
		return {};
	}
	const auto used = ROBO_std::stoi_optional(used_string, 0, *total);
	if (!used)
	{
		return {};
	}
	ESP_LOGI(__TAG, "SMS memory %s: %d/%d", __SMS_scan_memories[_SMS_scan_memory], *used, *total);
	return *used ? *total : 0;
}

void ROBO_SIM800L::process_SMS_scan()
{
	if (_SMS_scan_memory == __SMS_scan_memories_count)
	{
		if (!_SMS_scan_requested)
		{
			return;
		}
		_SMS_scan_requested = false;
		_SMS_scan_memory = 0;
		_SMS_scan_index = 0;
		_SMS_scan_total = 0;
		ESP_LOGI(__TAG, "SMS scan started");
	}
	const char* memory = __SMS_scan_memories[_SMS_scan_memory];
	if (_SMS_scan_index == 0)
	{
		_state = __states::SMS_READ;
		execute_SMS_read_command(__SMS_read_states::AT_SCAN_CPMS, __command_AT_CPMS_ + '"' + memory + '"');
		return;
	}
	if (_SMS_scan_index <= _SMS_scan_total)
	{
		_SMS_locations.push_back({memory, _SMS_scan_index, true});
		++_SMS_scan_index;
		return;
	}
	++_SMS_scan_memory;
	_SMS_scan_index = 0;
	_SMS_scan_total = 0;
	if (_SMS_scan_memory == __SMS_scan_memories_count)
	{
		ESP_LOGI(__TAG, "SMS scan completed");
	}
}

void ROBO_SIM800L::finish_SMS_delete(const bool success)
{
	const auto& location = _SMS_locations.front();

	if (success)
	{
		ESP_LOGI(__TAG, "SMS deleted: %s,%d", location._memory.c_str(), location._index);
		_SMS_PDU.reset();
		_SMS_locations.pop_front();
		_SMS_PDU_state = __SMS_PDU_states::READY;
	}
	else
	{
		ESP_LOGE(__TAG, "SMS delete failed: %s,%d", location._memory.c_str(), location._index);
		_SMS_PDU_state = __SMS_PDU_states::DELETE_FAILED;
	}
	_command_SMS_read.reset();
	_state = __states::IDLE;
}

void ROBO_SIM800L::process_SMS_read()
{
	if (_command_SMS_read.busy() || !_receive_queue.empty())
	{
		return;
	}
	using states = __SMS_read_states;
	using command_states = __command::__states;
	const auto fail = [this]()
	{
		ESP_LOGE(__TAG, "SMS read synchronization failed");
		_SMS_PDU.reset();
		_command_SMS_read.reset();
		fail_SMS_recovery();
	};
	const bool OK = _command_SMS_read.get_state() == command_states::OK;
	const bool ERROR = _command_SMS_read.get_state() == command_states::ERROR && !_command_SMS_read._response_queue.empty();
	if (!OK && !ERROR)
	{
		fail();
		return;
	}
	switch (_SMS_read_state)
	{
		case states::AT_CPMS:
			{
				if (!OK)
				{
					ESP_LOGW(__TAG, "SMS memory selection failed");
					_SMS_locations.pop_front();
					_command_SMS_read.reset();
					_state = __states::IDLE;
					break;
				}
				if (!_command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::AT_CMGF_0, __command_AT_CMGF_0);
				break;
			}
		case states::AT_CMGF_0:
			{
				if (OK)
				{
					execute_SMS_read_command(states::VERIFY_PDU, __command_AT_CMGF_);
				}
				else
				{
					execute_SMS_read_command(states::AT_CMGF_1, __command_AT_CMGF_1);
				}
				break;
			}
		case states::VERIFY_PDU:
			{
				if (!OK || !_command_SMS_read.get_response([](const std::string& response) { return response == "+CMGF: 0"; }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::AT_CMGR, __command_AT_CMGR_ + std::to_string(_SMS_locations.front()._index));
				break;
			}

		case states::AT_CMGR:
			{
				if (OK)
				{
					_SMS_PDU = read_SMS_PDU();
				}
				execute_SMS_read_command(states::AT_CMGF_1, __command_AT_CMGF_1);
				break;
			}

		case states::AT_CMGF_1:
			{
				if (!OK)
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::VERIFY_TEXT, __command_AT_CMGF_);
				break;
			}
		case states::VERIFY_TEXT:
			{
				if (!OK || !_command_SMS_read.get_response([](const std::string& response) { return response == "+CMGF: 1"; }))
				{
					fail();
					break;
				}
				if (_SMS_PDU)
				{
					_SMS_PDU_state = __SMS_PDU_states::READY;
					ESP_LOGI(__TAG, "SMS PDU ready: %s,%d", _SMS_locations.front()._memory.c_str(), _SMS_locations.front()._index);
				}
				else
				{
					if (_SMS_locations.front()._scan)
					{
						ESP_LOGD(__TAG, "SMS scan miss: %s,%d", _SMS_locations.front()._memory.c_str(), _SMS_locations.front()._index);
					}
					else
					{
						ESP_LOGW(__TAG, "SMS read failed");
					}
					_SMS_locations.pop_front();
				}
				_command_SMS_read.reset();
				_state = __states::IDLE;
				break;
			}
		case states::AT_DELETE_CPMS:
			{
				if (!OK)
				{
					finish_SMS_delete(false);
					break;
				}
				if (!_command_SMS_read.get_response([](const std::string& response) { return response.starts_with("+CPMS:"); }))
				{
					fail();
					break;
				}
				execute_SMS_read_command(states::AT_CMGD, __command_AT_CMGD_ + std::to_string(_SMS_locations.front()._index) + ",0");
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
					_SMS_scan_total = *capacity;
				}
				else
				{
					ESP_LOGW(__TAG, "SMS scan memory unavailable: %s", __SMS_scan_memories[_SMS_scan_memory]);
					_SMS_scan_total = 0;
				}
				_SMS_scan_index = 1;
				_command_SMS_read.reset();
				_state = __states::IDLE;
				break;
			}
	}
}

std::optional<ROBO_SIM800L::__SMS_PDU> ROBO_SIM800L::get_SMS_PDU()
{
	if (_state != __states::IDLE || !_SMS_PDU || _SMS_locations.empty() || _SMS_PDU_state != __SMS_PDU_states::READY)
	{
		return {};
	}
	__SMS_PDU result {_SMS_locations.front()._memory, _SMS_locations.front()._index, *_SMS_PDU };
	_SMS_PDU_state = __SMS_PDU_states::DELIVERED;
	return result;
}

bool ROBO_SIM800L::acknowledge_SMS_PDU()
{
	if (!_SMS_PDU || _SMS_locations.empty() || _SMS_PDU_state != __SMS_PDU_states::DELIVERED)
	{
		return false;
	}
	_SMS_PDU_state = __SMS_PDU_states::DELETE_PENDING;
	return true;
}

std::optional<ROBO_SIM800L::__SMS_message> ROBO_SIM800L::decode_SMS_PDU(const __SMS_PDU& PDU)
{
	const auto& hex = PDU._PDU;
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
	__SMS_message result{PDU._memory, PDU._index, "+", {}};
	for (size_t i = 0; i < digits; ++i)
	{
		const unsigned int digit = (bytes[pos + i / 2] >> (4 * (i % 2))) & 0x0f;
		if (digit > 9 || (i == 0 && digit == 0))
		{
			return {};
		}
		result._phone += static_cast<char>('0' + digit);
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
			result._text += static_cast<char>(c);
		}
		else if (c < 0x800)
		{
			result._text += static_cast<char>(0xc0 | (c >> 6));
			result._text += static_cast<char>(0x80 | (c & 0x3f));
		}
		else
		{
			result._text += static_cast<char>(0xe0 | (c >> 12));
			result._text += static_cast<char>(0x80 | ((c >> 6) & 0x3f));
			result._text += static_cast<char>(0x80 | (c & 0x3f));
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
	static constexpr char32_t alphabet[] =
		U"@£$¥èéùìòÇ\nØø\rÅå"
		U"Δ_ΦΓΛΩΠΨΣΘΞ\x1bÆæßÉ"
		U" !\"#¤%&'()*+,-./"
		U"0123456789:;<=>?"
		U"¡ABCDEFGHIJKLMNOPQRSTUVWXYZÄÖÑÜ§"
		U"¿abcdefghijklmnopqrstuvwxyzäöñüà";
	static_assert(sizeof(alphabet) / sizeof(alphabet[0]) == 129);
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
			append_UTF8(alphabet[value]);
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
	if (command.busy() || _state != __states::IDLE)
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
	command.set(__command_AT_CMGS_ + '"' + phone + '"');
	command.set_text(message);
	command._SMS = true;
	command._timeout_millis = __SMS_prompt_timeout_millis;
	push_command(command);
	return true;
}

esp_err_t ROBO_SIM800L::initialize()
{
	ROBO_UART::initialize(_uart_port, _TX_gpio_num, _RX_gpio_num, __UART_baud_rate, __UART_driver_buffer_size);
	_command_AT_GSN.set(__command_AT_GSN);
	_command_AT_COPS_.set(__command_AT_COPS_);
	_command_AT_CSQ.set(__command_AT_CSQ);
	set_interval_millis(__system_update_interval_millis);
	reset();
	return ESP_OK;
}

void ROBO_SIM800L::process_event()
{
	if (_state != __states::IDLE)
	{
		return;
	}
	switch (_command_AT_GSN.get_state())
	{
		case __command::__states::OK:
			{
				const auto GSN = _command_AT_GSN.get_response([](const std::string &response) { return response.size() == 15 && response.find_first_not_of("0123456789") == std::string::npos; });
				if (std::nullopt == GSN)
				{
					ESP_LOGE(__TAG, "GSN: bad response");
				}
				else
				{
					_GSN = *GSN;
				}
				_command_AT_GSN.reset();
				break;
			}
		case __command::__states::PROMPT:
		case __command::__states::ERROR:
		case __command::__states::TIMEOUT:
			{
				ESP_LOGE(__TAG, "GSN: command failed");
				_command_AT_GSN.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	switch (_command_AT_COPS_.get_state())
	{
		case __command::__states::OK:
			{
				const auto COPS = _command_AT_COPS_.get_response([](const std::string &response) { return response.starts_with("+COPS:"); });
				if (std::nullopt == COPS)
				{
					ESP_LOGE(__TAG, "COPS: bad response");
				}
				else
				{
					_COPS = *COPS;
					_operator.clear();
					std::string::size_type pos = _COPS.find(__double_quotes);
					if (pos != std::string::npos)
					{
						++pos;
						const std::string::size_type pos_end = _COPS.find(__double_quotes, pos);
						if (pos_end != std::string::npos)
						{
							_operator = _COPS.substr(pos, pos_end - pos);
						}
					}
				}
				_command_AT_COPS_.reset();
				break;
			}
		case __command::__states::PROMPT:
		case __command::__states::ERROR:
		case __command::__states::TIMEOUT:
			{
				ESP_LOGE(__TAG, "COPS: command failed");
				_command_AT_COPS_.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	switch (_command_AT_CSQ.get_state())
	{
		case __command::__states::OK:
			{
				_RSSI.reset();
				_RSSI_dBm.reset();
				const auto CSQ = _command_AT_CSQ.get_response([](const std::string &response) { return response.starts_with("+CSQ:"); });
				if (std::nullopt == CSQ)
				{
					ESP_LOGE(__TAG, "CSQ: bad response");
				}
				else
				{
					_CSQ = *CSQ;
					std::string::size_type space_pos = _CSQ.find(__space);
					if (space_pos != std::string::npos)
					{
						++space_pos;
						std::string::size_type CSQ_len = _CSQ.find(__comma, space_pos);
						if (CSQ_len != std::string::npos)
						{
							CSQ_len -= space_pos;
						}
						const std::string RSSI = _CSQ.substr(space_pos, CSQ_len);
						_RSSI = ROBO_std::stoi_optional(RSSI, 0, __RSSI_max);
						if (_RSSI)
						{
							_RSSI_dBm = -113 + *_RSSI * 2;
						}
					}
				}
				_command_AT_CSQ.reset();
				break;
			}
		case __command::__states::PROMPT:
		case __command::__states::ERROR:
		case __command::__states::TIMEOUT:
			{
				ESP_LOGE(__TAG, "CSQ: command failed");
				_RSSI.reset();
				_RSSI_dBm.reset();
				_command_AT_CSQ.reset();
				break;
			}
		default:
			{
				break;
			}
	}
	if (_GSN.empty() && __command::__states::NONE == _command_AT_GSN.get_state())
	{
		push_command(_command_AT_GSN);
	}
	if (__command::__states::NONE == _command_AT_COPS_.get_state())
	{
		push_command(_command_AT_COPS_);
	}
	if (__command::__states::NONE == _command_AT_CSQ.get_state())
	{
		push_command(_command_AT_CSQ);
	}
}

void ROBO_SIM800L::process_raw()
{
	uint8_t UART_buffer[__UART_buffer_size]{};
	const int length = ROBO_UART::read(_uart_port, UART_buffer, __UART_buffer_size);
	for (int i = 0; i < length; ++i)
	{
		const char c = UART_buffer[i];
		if (__LF == c || std::isprint(static_cast<unsigned char>(c)))
		{
			_receive_buffer += c;
			if (_receive_buffer.size() > __receive_buffer_max_size)
			{
				_receive_buffer.clear();
				ESP_LOGE(__TAG, "Receive buffer overflow");
			}
		}
	}
	for (size_t EOL = std::string::npos; (EOL = _receive_buffer.find(__LF)) != std::string::npos;)
	{
		std::string received_line = _receive_buffer.substr(0, EOL);
		if (received_line == __USM_SMS_Ready)
		{
			_SMS_Ready = true;
		}
		else if (received_line.starts_with(__USM_CMTI))
		{
			process_CMTI(received_line);
		}
		else if (!received_line.empty())
		{
			_receive_queue.push(received_line);
		}
		_receive_buffer = _receive_buffer.substr(EOL + 1);
	}
	if (_receive_buffer.substr(0, __command::__response_PROMPT_length) == __command::__response_PROMPT)
	{
		_receive_queue.push(__command::__response_PROMPT);
		_receive_buffer = _receive_buffer.substr(__command::__response_PROMPT_length);
	}
	if (_state == __states::SMS_RECOVERY || _state == __states::SMS_RECOVERY_PROBE)
	{
		process_SMS_recovery();
		return;
	}
	if (!_command_executing)
	{
		while (!_receive_queue.empty())
		{
			std::string received_line = _receive_queue.front();
			_receive_queue.pop();
			ESP_LOGW(__TAG, "USM: %s", received_line.c_str());
		}
	}
	if (_command_executing)
	{
		while (_command_executing && !_receive_queue.empty())
		{
			std::string received_line = _receive_queue.front();
			_receive_queue.pop();
			if (received_line == __command::__response_OK)
			{
				if (_command_executing->_SMS && (_command_executing->_state != __command::__states::PROMPT || !_command_executing->_SMS_reference))
				{
					continue;
				}
				_command_executing->_state = __command::__states::OK;
				_command_executing = nullptr;
			}
			else if (received_line == __command::__response_PROMPT)
			{
				if (!_command_executing->_SMS || _command_executing->_state != __command::__states::EXECUTING)
				{
					continue;
				}
				_command_executing->_state = __command::__states::PROMPT;
				_command_executing->_start_millis = ROBO_timer::millis();
				const std::string text_SUB = _command_executing->_text + __SUB;
				const int written = ROBO_UART::write(_uart_port, text_SUB.c_str(), text_SUB.length());
				if (written < 0 || static_cast<size_t>(written) != text_SUB.length())
				{
					ESP_LOGE(__TAG, "UART write failed");
					if (_command_executing->_SMS)
					{
						begin_SMS_recovery();
					}
					_command_executing->_state = __command::__states::ERROR;
					_command_executing = nullptr;
				}
			}
			else if (received_line == __command::__response_ERROR || received_line.starts_with(__command::__response_CME_ERROR) || received_line.starts_with(__command::__response_CMS_ERROR))
			{
				_command_executing->_response_queue.push(received_line);
				_command_executing->_state = __command::__states::ERROR;
				_command_executing = nullptr;
			}
			else
			{
				if (_command_executing->_SMS && _command_executing->_state == __command::__states::PROMPT && received_line.starts_with("+CMGS:"))
				{
					std::string reference = received_line.substr(6);
					ROBO_std::trim(reference);
					_command_executing->_SMS_reference = ROBO_std::stoi_optional(reference, 0, 255);
				}
				_command_executing->_response_queue.push(received_line);
			}
		}
	}
	if (_command_executing)
	{
		if ((__command::__states::EXECUTING == _command_executing->_state && ROBO_timer::exceeded(ROBO_timer::millis(), _command_executing->_start_millis, _command_executing->_timeout_millis)) || (__command::__states::PROMPT == _command_executing->_state && ROBO_timer::exceeded(ROBO_timer::millis(), _command_executing->_start_millis, __command::__prompt_timeout_millis)))
		{
			if (_command_executing->_SMS)
			{
				begin_SMS_recovery();
			}
			_command_executing->_state = __command::__states::TIMEOUT;
			_command_executing = nullptr;
		}
	}
	switch (_state)
	{
		case __states::RESET_DELAY:
			{
				if (ROBO_timer::exceeded(ROBO_timer::millis(), _delay_millis, __reset_delay_millis))
				{
					_state = __states::INITIALIZATION;
					_initialization_state = __initialization_states::NONE;
				}
				break;
			}
		case __states::INITIALIZATION:
			{
				switch (_initialization_state)
				{
					case __initialization_states::NONE:
						{
							_command.set(__command_AT);
							execute_command(_command);
							_initialization_state = __initialization_states::AT;
							break;
						}
					case __initialization_states::AT:
						{
							switch (_command.get_state())
							{
								case __command::__states::OK:
									{
										_command.set(__command_ATE0);
										execute_command(_command);
										_initialization_state = __initialization_states::ATE0;
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::ERROR:
								case __command::__states::TIMEOUT:
									{
										_initialization_state = __initialization_states::FAILED;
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
							switch (_command.get_state())
							{
								case __command::__states::OK:
									{
										ESP_LOGI(__TAG, "waiting \"SMS Ready\"");
										_initialization_state = __initialization_states::WAITING_SMS_READY;
										_delay_millis = ROBO_timer::millis();
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::ERROR:
								case __command::__states::TIMEOUT:
									{
										_initialization_state = __initialization_states::FAILED;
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
							if (_SMS_Ready)
							{
								_command.set(__command_AT_CMGF_1);
								execute_command(_command);
								_initialization_state = __initialization_states::AT_CMGF_1;
							}
							else if (ROBO_timer::exceeded(ROBO_timer::millis(), _delay_millis, __SMS_ready_timeout_millis))
							{
								ESP_LOGE(__TAG, "SMS Ready timeout");
								_initialization_state = __initialization_states::FAILED;
							}
							break;
						}
					case __initialization_states::AT_CMGF_1:
						{
							switch (_command.get_state())
							{
								case __command::__states::OK:
									{
										_command.set(__command_AT_CNMI);
										_command._timeout_millis = __SMS_CNMI_timeout_millis;
										execute_command(_command);
										_initialization_state = __initialization_states::AT_CNMI;
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::ERROR:
								case __command::__states::TIMEOUT:
									{
										_initialization_state = __initialization_states::FAILED;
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
							switch (_command.get_state())
							{
								case __command::__states::OK:
									{
										_initialization_state = __initialization_states::SUCCESS;
										break;
									}
								case __command::__states::ERROR:
									{
										ESP_LOGE(__TAG, "CNMI configuration failed");
										_initialization_state = __initialization_states::SUCCESS;
										break;
									}
								case __command::__states::PROMPT:
								case __command::__states::TIMEOUT:
									{
										_initialization_state = __initialization_states::FAILED;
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
							ESP_LOGI(__TAG, "successfully initialized");
							_state = __states::IDLE;
							break;
						}
					case __initialization_states::FAILED:
						{
							ESP_LOGE(__TAG, "initialization failed");
							_state = __states::INITIALIZATION_FAILED;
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
				if (_command_executing || !_receive_queue.empty())
				{
					break;
				}
				if (!_commands_queue.empty())
				{
					execute_command(_commands_queue.front());
					_commands_queue.pop();
				}
				else if (_SMS_PDU && _SMS_PDU_state == __SMS_PDU_states::DELETE_PENDING)
				{
					_state = __states::SMS_READ;
					execute_SMS_read_command(__SMS_read_states::AT_DELETE_CPMS, __command_AT_CPMS_ + '"' + _SMS_locations.front()._memory + '"');
				}
				else if (!_SMS_locations.empty() && !_SMS_PDU)
				{
					_state = __states::SMS_READ;
					execute_SMS_read_command(__SMS_read_states::AT_CPMS, __command_AT_CPMS_ + '"' + _SMS_locations.front()._memory + '"');
				}
				else if (!_SMS_PDU)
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
