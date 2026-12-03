#include "_ROBO/CLI.h"
#include <cstring>
#include <esp_chip_info.h>
#include <cmath>
#include <format>
#include "esp.h"
#include "debug.h"
#include "flags.h"
#include "WIFI.h"
#include "SNTP.h"
#include "FWOTA.h"

ROBO_server ROBO_CLI::_telnet_server;

void ROBO_CLI::print_parameter(const std::string& name, const std::string& value, const bool tabulation)
{
	_CLI_device.print(name + ":");
	if (tabulation && _settings.tabulation())
	{
		if (name.length() < PARAMETER_TITLE_LENGTH - 1)
		{
			_CLI_device.print(std::string(PARAMETER_TITLE_LENGTH - name.length() - 1, ' '));
		}
	}
	else
	{
		_CLI_device.print(" ");
	}
	_CLI_device.println(value);
}

void ROBO_CLI::print_parameter(const std::string& name, const char* value, const bool tabulation)
{
	print_parameter(name, std::string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const int_optional_t value, const bool tabulation)
{
	print_parameter(name, value ? std::to_string(*value) : values_t::NO_DATA, tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const float_optional_t value, const bool tabulation)
{
	print_parameter(name, value ? std::format("{:.1f}", *value) : values_t::NO_DATA, tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const float value, const bool tabulation)
{
	print_parameter(name, std::isnan(value) ? values_t::NO_DATA : std::format("{:.1f}", value), tabulation);
}

void ROBO_CLI::print_parameter_precision_5(const std::string& name, const float value, const bool tabulation)
{
	print_parameter(name, std::isnan(value) ? values_t::NO_DATA : std::format("{:.5f}", value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const int value, const bool tabulation)
{
	print_parameter(name, std::to_string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const unsigned int value, const bool tabulation)
{
	print_parameter(name, std::to_string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const long value, const bool tabulation)
{
	print_parameter(name, std::to_string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const unsigned long value, const bool tabulation)
{
	print_parameter(name, std::to_string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const long long value, const bool tabulation)
{
	print_parameter(name, std::to_string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const unsigned long long value, const bool tabulation)
{
	print_parameter(name, std::to_string(value), tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const bool value, const bool tabulation)
{
	print_parameter(name, value ? values_t::BOOL_TRUE : values_t::BOOL_FALSE, tabulation);
}

void ROBO_CLI::message(const std::string& message)
{
	_CLI_device.println(message);
}

void ROBO_CLI::message_need_to_restart()
{
	message(robo_t::messages::NEED_TO_RESTART);
}

void ROBO_CLI::message_NTP_synchronization_forced()
{
	message(robo_t::messages::NTP_SYNCHRONIZATION_FORCED);
}

void ROBO_CLI::print_section(const std::string& name)
{
	_CLI_device.println(std::string("[") + name + "]");
}

void ROBO_CLI::sh_NVRAM()
{
	print_section(robo_t::sections::NVRAM);
	print_parameter(robo_t::titles::NVRAM::DEVICE_NAME, _settings.device_name(), true);
	print_parameter(robo_t::titles::NVRAM::DEVICE_PASSWORD, _settings.device_password(), true);
	print_parameter(robo_t::titles::NVRAM::WIFI_SSID, _settings.WIFI_SSID(), true);
	print_parameter(robo_t::titles::NVRAM::WIFI_PASSWORD, _settings.WIFI_password(), true);
	print_parameter(robo_t::titles::NVRAM::UPDATE_HOST, _settings.update_host(), true);
	print_parameter(robo_t::titles::NVRAM::UPDATE_PORT, _settings.update_port(), true);
	print_parameter(robo_t::titles::NVRAM::UPDATE_BINARY, _settings.update_binary(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_HOST, _settings.MQTT_host(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_PORT, _settings.MQTT_port(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_LOGIN, _settings.MQTT_login(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_PASSWORD, _settings.MQTT_password(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_ID, _settings.MQTT_ID(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_SITE, _settings.MQTT_site(), true);
	print_parameter(robo_t::titles::NVRAM::MQTT_UNIT, _settings.MQTT_unit(), true);
	print_parameter(robo_t::titles::NVRAM::NTP_HOST, _settings.NTP_host(), true);
	print_parameter(robo_t::titles::NVRAM::NTP_SECONDARY_HOST, _settings.NTP_secondary_host(), true);
	print_parameter(robo_t::titles::NVRAM::NTP_REQUEST_INTERVAL, _settings.NTP_request_interval(), true);
	print_parameter(robo_t::titles::NVRAM::NTP_RETRY_INTERVAL, _settings.NTP_retry_interval(), true);
	print_parameter(robo_t::titles::NVRAM::TZ, _settings.TZ(), true);
	print_parameter(robo_t::titles::NVRAM::TABULATION, _settings.tabulation(), true);
}

bool ROBO_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	return false;
}

void ROBO_CLI::sh_system()
{
	print_section(robo_t::sections::SYSTEM);
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
	std::string model = "UNKNOWN";
	switch (chip_info.model)
	{
		case CHIP_ESP32:
			{
				model = "ESP32";
				break;
			}
		case CHIP_ESP32C2:
			{
				model = "ESP32-C2";
				break;
			}
		case CHIP_ESP32C3:
			{
				model = "ESP32-C3";
				break;
			}
		case CHIP_ESP32C5:
			{
				model = "ESP32-C5";
				break;
			}
		case CHIP_ESP32C6:
			{
				model = "ESP32-C6";
				break;
			}
		case CHIP_ESP32C61:
			{
				model = "ESP32-C61";
				break;
			}
		case CHIP_ESP32S2:
			{
				model = "ESP32-S2";
				break;
			}
		case CHIP_ESP32S3:
			{
				model = "ESP32-S3";
				break;
			}
		case CHIP_ESP32H2:
			{
				model = "ESP32-H2";
				break;
			}
		case CHIP_ESP32H21:
			{
				model = "ESP32-H21";
				break;
			}
		case CHIP_ESP32H4:
			{
				model = "ESP32-H4";
				break;
			}
		case CHIP_ESP32P4:
			{
				model = "ESP32-P4";
				break;
			}
		case CHIP_POSIX_LINUX:
			{
				model = "POSIX/Linux simulator";
				break;
			}
	}
	print_parameter(robo_t::titles::system::MODEL, model, true);
	print_parameter(robo_t::titles::system::REVISION, chip_info.revision, true);
	print_parameter(robo_t::titles::system::CORES, chip_info.cores, true);
	print_parameter(robo_t::titles::system::EMBEDDED_FLASH, (chip_info.features & CHIP_FEATURE_EMB_FLASH) != 0, true);
	print_parameter(robo_t::titles::system::EMBEDDED_PSRAM, (chip_info.features & CHIP_FEATURE_EMB_PSRAM) != 0, true);
	print_parameter(robo_t::titles::system::WI_FI_2_4_G_HZ, (chip_info.features & CHIP_FEATURE_WIFI_BGN) != 0, true);
	print_parameter(robo_t::titles::system::BT, (chip_info.features & CHIP_FEATURE_BT) != 0, true);
	print_parameter(robo_t::titles::system::BLE, (chip_info.features & CHIP_FEATURE_BLE) != 0, true);
	print_parameter(robo_t::titles::system::IEEE_802_15_4, (chip_info.features & CHIP_FEATURE_IEEE802154) != 0, true);
	std::string reset_reason = "UNKNOWN";
	switch (esp_reset_reason())
	{
		case ESP_RST_UNKNOWN:
			{
				reset_reason = "ESP_RST_UNKNOWN";
				break;
			}
		case ESP_RST_POWERON:
			{
				reset_reason = "ESP_RST_POWERON";
				break;
			}
		case ESP_RST_EXT:
			{
				reset_reason = "ESP_RST_EXT";
				break;
			}
		case ESP_RST_SW:
			{
				reset_reason = "ESP_RST_SW";
				break;
			}
		case ESP_RST_PANIC:
			{
				reset_reason = "ESP_RST_PANIC";
				break;
			}
		case ESP_RST_INT_WDT:
			{
				reset_reason = "ESP_RST_INT_WDT";
				break;
			}
		case ESP_RST_TASK_WDT:
			{
				reset_reason = "ESP_RST_TASK_WDT";
				break;
			}
		case ESP_RST_WDT:
			{
				reset_reason = "ESP_RST_WDT";
				break;
			}
		case ESP_RST_DEEPSLEEP:
			{
				reset_reason = "ESP_RST_DEEPSLEEP";
				break;
			}
		case ESP_RST_BROWNOUT:
			{
				reset_reason = "ESP_RST_BROWNOUT";
				break;
			}
		case ESP_RST_SDIO:
			{
				reset_reason = "ESP_RST_SDIO";
				break;
			}
		case ESP_RST_USB:
			{
				reset_reason = "ESP_RST_USB";
				break;
			}
		case ESP_RST_JTAG:
			{
				reset_reason = "ESP_RST_JTAG";
				break;
			}
		case ESP_RST_EFUSE:
			{
				reset_reason = "ESP_RST_EFUSE";
				break;
			}
		case ESP_RST_PWR_GLITCH:
			{
				reset_reason = "ESP_RST_PWR_GLITCH";
				break;
			}
		case ESP_RST_CPU_LOCKUP:
			{
				reset_reason = "ESP_RST_CPU_LOCKUP";
				break;
			}
	}
	print_parameter(robo_t::titles::system::RESET_REASON, reset_reason, true);
#ifndef CONFIG_IDF_TARGET_ESP32C3
	ROBO_esp::backtrace_optional_t backtrace = ROBO_esp::backtrace();
	if (backtrace)
	{
		std::string s;
		for (int i = 0; i < ROBO_esp::BACKTRACE_DEPTH; ++i)
		{
			if (0 == backtrace->_frames[i])
			{
				break;
			}
			if (s.length())
			{
				s += " ";
			}
			s += std::format("0x{:x}", backtrace->_frames[i]);
		}
		if (s.length())
		{
			print_parameter(robo_t::titles::system::BACKTRACE, s, true);
		}
	}
#endif
}

void ROBO_CLI::sh_memory()
{
	print_section(robo_t::sections::MEMORY);
	print_parameter(robo_t::titles::memory::PSRAM_SIZE, int(ROBO_esp::PSRAM_size()), true);
	print_parameter(robo_t::titles::memory::PSRAM_HEAP_SIZE, int(ROBO_esp::PSRAM_heap_size()), true);
	print_parameter(robo_t::titles::memory::DRAM_HEAP_SIZE, int(ROBO_esp::DRAM_heap_size()), true);
	print_parameter(robo_t::titles::memory::STACK_HIGH_WATER_MARK, int(uxTaskGetStackHighWaterMark(nullptr)), true);
}

void ROBO_CLI::sh_WIFI()
{
	print_section(robo_t::sections::WIFI);
	const bool connected = ROBO_WIFI_device::connected();
	print_parameter(robo_t::titles::WIFI::STATUS, connected ? values_t::CONNECTED : values_t::NOT_CONNECTED, true);
	if (connected)
	{
		print_parameter(robo_t::titles::WIFI::SSID, ROBO_WIFI_device::SSID(), true);
		print_parameter(robo_t::titles::WIFI::RSSI, ROBO_WIFI_device::RSSI(), true);
		print_parameter(robo_t::titles::WIFI::MAC_ADDRESS, ROBO_WIFI_device::MAC_address(), true);
		print_parameter(robo_t::titles::WIFI::IP_ADDRESS, ROBO_std::to_string(ROBO_WIFI_device::IP()), true);
		print_parameter(robo_t::titles::WIFI::NETMASK, ROBO_std::to_string(ROBO_WIFI_device::netmask()), true);
		print_parameter(robo_t::titles::WIFI::GATEWAY, ROBO_std::to_string(ROBO_WIFI_device::gatewayIP()), true);
		print_parameter(robo_t::titles::WIFI::DNS, ROBO_std::to_string(ROBO_WIFI_device::DNSIP()), true);
	}
}

void ROBO_CLI::sh_date_time()
{
	print_section(robo_t::sections::DATE_TIME);
	ROBO_date_time::set();
	print_parameter(robo_t::titles::date_time::DATE, std::format("{:02d}.{:02d}.{:02d}, {}", ROBO_date_time::mday(), ROBO_date_time::month(), ROBO_date_time::year(), ROBO_date_time::wday_cstr()), true);
	print_parameter(robo_t::titles::date_time::TIME, std::format("{:02d}:{:02d}.{:02d}", ROBO_date_time::hour(), ROBO_date_time::minutes(), ROBO_date_time::seconds()), true);
}

void ROBO_CLI::sh_runtime()
{
	print_section(robo_t::sections::RUNTIME);
	print_parameter(robo_t::titles::runtime::UPTIME, ROBO_timer::seconds(), true);
	print_parameter(robo_t::titles::runtime::LOOP, ROBO_debug::get_loop_micros(), true);
	for (int i = 0; i < ROBO_debug::VALUES_QUANTITY; ++i)
	{
		print_parameter((std::string(robo_t::titles::runtime::DEBUG_VALUE) + std::to_string(i)).c_str(), ROBO_debug::get(i), true);
	}
}

bool ROBO_CLI::sh_section(const std::string& section)
{
	if (robo_t::sections::SYSTEM == section)
	{
		sh_system();
	}
	else if (robo_t::sections::MEMORY == section)
	{
		sh_memory();
	}
	else if (robo_t::sections::NVRAM == section)
	{
		sh_NVRAM();
	}
	else if (robo_t::sections::WIFI == section)
	{
		sh_WIFI();
	}
	else if (robo_t::sections::DATE_TIME == section)
	{
		sh_date_time();
	}
	else if (robo_t::sections::RUNTIME == section)
	{
		sh_runtime();
	}
	else
	{
		return false;
	}
	return true;
}

void ROBO_CLI::sh_sections()
{
	sh_system();
	sh_memory();
	sh_NVRAM();
	sh_WIFI();
	sh_date_time();
	sh_sections_override();
	sh_runtime();
}

void ROBO_CLI::handler_sh()
{
	switch (_CLI_device._command_line.tokens_quantity())
	{
		case 1:
		{
			sh_sections();
			break;
		}
		case 2:
		{
			std::string section = _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::TOKEN_1);
			ROBO_std::to_upper(section);
			if (!sh_section(section))
			{
				_CLI_device.error();
			}
			break;
		}
		default:
		{
			_CLI_device.error();
			break;
		}
	}
}

/*
void ROBO_CLI::handler_MSC()
{
	if (_CLI_device._command_line.tokens_quantity() < 2)
	{
		_CLI_device.error();
	}
	else
	{
		std::string parameter_1 = _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::__token_1);
		ROBO_std::to_upper(parameter_1);
		std::string parameter_2;
		if (_CLI_device._command_line.tokens_quantity() > 2)
		{
			parameter_2 = _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::__token_2);
			ROBO_std::to_upper(parameter_2);
		}
		if (!MSC(parameter_1, parameter_2))
		{
			_CLI_device.error();
		}
	}
}
*/

void ROBO_CLI::set_device_name(const std::string& value)
{
	_settings.set_device_name(value);
	print_parameter(robo_t::titles::NVRAM::DEVICE_NAME, _settings.device_name());
	_CLI_device.set_device_name(_settings.device_name());
}

void ROBO_CLI::set_device_password(const std::string& value)
{
	if (value.size() > ROBO_settings::DEVICE_PASSWORD_MAX_LENGTH)
	{
		_CLI_device.println(std::format("Device password is too long (maximum {} bytes).", ROBO_settings::DEVICE_PASSWORD_MAX_LENGTH));
		return;
	}
	_settings.set_device_password(value);
	print_parameter(robo_t::titles::NVRAM::DEVICE_PASSWORD, _settings.device_password());
}

void ROBO_CLI::set_WIFI_SSID(const std::string& value)
{
	if (value.size() > ROBO_settings::WIFI_SSID_MAX_LENGTH)
	{
		_CLI_device.println(std::format("Wi-Fi SSID is too long (maximum {} bytes).", ROBO_settings::WIFI_SSID_MAX_LENGTH));
		return;
	}
	_settings.set_WIFI_SSID(value);
	print_parameter(robo_t::titles::NVRAM::WIFI_SSID, _settings.WIFI_SSID());
	message_need_to_restart();
}

void ROBO_CLI::set_WIFI_password(const std::string& value)
{
	if (value.size() < ROBO_settings::WIFI_PASSWORD_MIN_LENGTH ||
	    value.size() > ROBO_settings::WIFI_PASSWORD_MAX_LENGTH)
	{
		_CLI_device.println(std::format(
			"Wi-Fi password must be {} to {} bytes.",
			ROBO_settings::WIFI_PASSWORD_MIN_LENGTH,
			ROBO_settings::WIFI_PASSWORD_MAX_LENGTH));
		return;
	}
	_settings.set_WIFI_password(value);
	print_parameter(robo_t::titles::NVRAM::WIFI_PASSWORD, _settings.WIFI_password());
	message_need_to_restart();
}

void ROBO_CLI::set_update_host(const std::string& value)
{
	_settings.set_update_host(value);
	print_parameter(robo_t::titles::NVRAM::UPDATE_HOST, _settings.update_host());
}

bool ROBO_CLI::set_update_port(const std::string& value)
{
	const auto port = ROBO_std::stoi_optional(value, ROBO_settings::MIN_PORT, ROBO_settings::MAX_PORT);
	if (!port)
	{
		return false;
	}
	_settings.set_update_port(static_cast<uint16_t>(*port));
	print_parameter(robo_t::titles::NVRAM::UPDATE_PORT, _settings.update_port());
	return true;
}

void ROBO_CLI::set_update_binary(const std::string& value)
{
	_settings.set_update_binary(value);
	print_parameter(robo_t::titles::NVRAM::UPDATE_BINARY, _settings.update_binary());
}

void ROBO_CLI::set_MQTT_host(const std::string& value)
{
	_settings.set_MQTT_host(value);
	print_parameter(robo_t::titles::NVRAM::MQTT_HOST, _settings.MQTT_host());
	message_need_to_restart();
}

bool ROBO_CLI::set_MQTT_port(const std::string& value)
{
	const auto port = ROBO_std::stoi_optional(value, ROBO_settings::MIN_PORT, ROBO_settings::MAX_PORT);
	if (!port)
	{
		return false;
	}
	_settings.set_MQTT_port(static_cast<uint16_t>(*port));
	print_parameter(robo_t::titles::NVRAM::MQTT_PORT, _settings.MQTT_port());
	message_need_to_restart();
	return true;
}

void ROBO_CLI::set_MQTT_login(const std::string& value)
{
	if (value.size() > ROBO_settings::MQTT_LOGIN_MAX_LENGTH)
	{
		_CLI_device.println(std::format("MQTT login is too long (maximum {} bytes).", ROBO_settings::MQTT_LOGIN_MAX_LENGTH));
		return;
	}
	_settings.set_MQTT_login(value);
	print_parameter(robo_t::titles::NVRAM::MQTT_LOGIN, _settings.MQTT_login());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_password(const std::string& value)
{
	if (value.size() > ROBO_settings::MQTT_PASSWORD_MAX_LENGTH)
	{
		_CLI_device.println(std::format("MQTT password is too long (maximum {} bytes).", ROBO_settings::MQTT_PASSWORD_MAX_LENGTH));
		return;
	}
	_settings.set_MQTT_password(value);
	print_parameter(robo_t::titles::NVRAM::MQTT_PASSWORD, _settings.MQTT_password());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_ID(const std::string& value)
{
	if (value.size() > ROBO_settings::MQTT_ID_MAX_LENGTH)
	{
		_CLI_device.println(std::format("MQTT client ID is too long (maximum {} bytes).", ROBO_settings::MQTT_ID_MAX_LENGTH));
		return;
	}
	_settings.set_MQTT_ID(value);
	print_parameter(robo_t::titles::NVRAM::MQTT_ID, _settings.MQTT_ID());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_site(const std::string& value)
{
	if (value.size() > ROBO_settings::MQTT_SITE_MAX_LENGTH)
	{
		_CLI_device.println(std::format("MQTT site is too long (maximum {} bytes).", ROBO_settings::MQTT_SITE_MAX_LENGTH));
		return;
	}
	_settings.set_MQTT_site(value);
	print_parameter(robo_t::titles::NVRAM::MQTT_SITE, _settings.MQTT_site());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_unit(const std::string& value)
{
	if (value.size() > ROBO_settings::MQTT_UNIT_MAX_LENGTH)
	{
		_CLI_device.println(std::format("MQTT unit is too long (maximum {} bytes).", ROBO_settings::MQTT_UNIT_MAX_LENGTH));
		return;
	}
	_settings.set_MQTT_unit(value);
	print_parameter(robo_t::titles::NVRAM::MQTT_UNIT, _settings.MQTT_unit());
	message_need_to_restart();
}

void ROBO_CLI::set_NTP_host(const std::string& value)
{
	_settings.set_NTP_host(value);
	print_parameter(robo_t::titles::NVRAM::NTP_HOST, _settings.NTP_host());
}

void ROBO_CLI::set_NTP_secondary_host(const std::string& value)
{
	_settings.set_NTP_secondary_host(value);
	print_parameter(robo_t::titles::NVRAM::NTP_SECONDARY_HOST, _settings.NTP_secondary_host());
}

bool ROBO_CLI::set_NTP_request_interval(const std::string& value)
{
	const auto interval = ROBO_std::stoi_optional(value, 0, ROBO_settings::ntp_t::MAXIMAL_REQUEST_INTERVAL);
	if (!interval)
	{
		return false;
	}
	_settings.set_NTP_request_interval(static_cast<uint16_t>(*interval));
	print_parameter(robo_t::titles::NVRAM::NTP_REQUEST_INTERVAL, _settings.NTP_request_interval());
	message_NTP_synchronization_forced();
	ROBO_SNTP::flags_t::time_request.set();
	return true;
}

bool ROBO_CLI::set_NTP_retry_interval(const std::string& value)
{
	const auto interval = ROBO_std::stoi_optional(value, ROBO_settings::ntp_t::MINIMAL_RETRY_INTERVAL, ROBO_settings::ntp_t::MAXIMAL_RETRY_INTERVAL);
	if (!interval)
	{
		return false;
	}
	_settings.set_NTP_retry_interval(static_cast<uint8_t>(*interval));
	print_parameter(robo_t::titles::NVRAM::NTP_RETRY_INTERVAL, _settings.NTP_retry_interval());
	return true;
}

void ROBO_CLI::set_TZ(const std::string& value)
{
	_settings.set_TZ(value);
	print_parameter(robo_t::titles::NVRAM::TZ, _settings.TZ());
	ROBO_date_time::TZ_set(_settings.TZ());
}

bool ROBO_CLI::set_tabulation(const std::string& value)
{
	const auto tabulation = ROBO_std::stoi_optional(value, 0, 1);
	if (!tabulation)
	{
		return false;
	}
	_settings.set_tabulation(tabulation == 1);
	print_parameter(robo_t::titles::NVRAM::TABULATION, _settings.tabulation());
	return true;
}

bool ROBO_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (name == robo_t::variables::DEVICE_NAME)
	{
		set_device_name(value);
	}
	else if (name == robo_t::variables::DEVICE_PASSWORD)
	{
		set_device_password(value);
	}
	else if (name == robo_t::variables::WIFI_SSID)
	{
		set_WIFI_SSID(value);
	}
	else if (name == robo_t::variables::WIFI_PASSWORD)
	{
		set_WIFI_password(value);
	}
	else if (name == robo_t::variables::UPDATE_HOST)
	{
		set_update_host(value);
	}
	else if (name == robo_t::variables::UPDATE_PORT)
	{
		return set_update_port(value);
	}
	else if (name == robo_t::variables::UPDATE_BINARY)
	{
		set_update_binary(value);
	}
	else if (name == robo_t::variables::MQTT_HOST)
	{
		set_MQTT_host(value);
	}
	else if (name == robo_t::variables::MQTT_PORT)
	{
		return set_MQTT_port(value);
	}
	else if (name == robo_t::variables::MQTT_LOGIN)
	{
		set_MQTT_login(value);
	}
	else if (name == robo_t::variables::MQTT_PASSWORD)
	{
		set_MQTT_password(value);
	}
	else if (name == robo_t::variables::MQTT_ID)
	{
		set_MQTT_ID(value);
	}
	else if (name == robo_t::variables::MQTT_SITE)
	{
		set_MQTT_site(value);
	}
	else if (name == robo_t::variables::MQTT_UNIT)
	{
		set_MQTT_unit(value);
	}
	else if (name == robo_t::variables::NTP_HOST)
	{
		set_NTP_host(value);
	}
	else if (name == robo_t::variables::NTP_SECONDARY_HOST)
	{
		set_NTP_secondary_host(value);
	}
	else if (name == robo_t::variables::NTP_REQUEST_INTERVAL)
	{
		return set_NTP_request_interval(value);
	}
	else if (name == robo_t::variables::NTP_RETRY_INTERVAL)
	{
		return set_NTP_retry_interval(value);
	}
	else if (name == robo_t::variables::TZ)
	{
		set_TZ(value);
	}
	else if (name == robo_t::variables::TABULATION)
	{
		return set_tabulation(value);
	}
	else
	{
		return false;
	}
	return true;
}

void ROBO_CLI::handler_set()
{
	if (_CLI_device._command_line.tokens_quantity() != 3)
	{
		_CLI_device.error();
		return;
	}
	std::string name = _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::TOKEN_1);
	ROBO_std::to_upper(name);
	const std::string value = _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::TOKEN_2);
	if (set_parameter(name, value))
	{
		return;
	}
	_CLI_device.error();
}

void ROBO_CLI::welcome()
{
	_CLI_device.println();
	_CLI_device.println("Welcome to ROBO controller!");
	_CLI_device.println();
	welcome_2();
	_CLI_device.println();
	_CLI_device.set_authorization(_settings.device_password().length());
	_CLI_device.request();
}

void ROBO_CLI::welcome_2()
{
}

esp_err_t ROBO_CLI::initialize()
{
	_CLI_device.set_device_name(_settings.device_name());
	return _telnet_server.start(TELNET_PORT);
}

void ROBO_CLI::process_raw()
{
	const int socket_fd = _telnet_server.accept_socket();
	if (socket_fd != -1)
	{
		_CLI_device.set_socket_fd(socket_fd);
		welcome();
	}
	if (_CLI_device.process())
	{
		if (_CLI_device.end_of_text())
		{
			_CLI_device.println();
		}
		else if (_CLI_device.end_of_file())
		{
			_CLI_device.quit();
		}
		else
		{
			if (_CLI_device.authorization())
			{
				if (_CLI_device._command_line.line() == _settings.device_password())
				{
					_CLI_device.set_authorization(false);
				}
				_CLI_device._command_line.clear_line();
			}
			else
			{
				if (_CLI_device._command_line.tokens_quantity() == ROBO_CLI_device::command_line_t::ERROR_QUANTITY)
				{
					_CLI_device.error();
				}
				else if (0 != _CLI_device._command_line.tokens_quantity())
				{
					std::string command = _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::TOKEN_0);
					ROBO_std::to_upper(command);
					const bool no_arguments_allowed =
						command == robo_t::commands::NTP ||
						command == robo_t::commands::RESTART ||
						command == robo_t::commands::UPDATE ||
						command == robo_t::commands::EXIT ||
						command == robo_t::commands::QUIT;
					if (no_arguments_allowed && _CLI_device._command_line.tokens_quantity() != 1)
					{
						_CLI_device.error();
					}
					else if (command == robo_t::commands::NTP)
					{
						ROBO_SNTP::flags_t::time_request.set();
						message_NTP_synchronization_forced();
					}
					else if (command == robo_t::commands::RESTART)
					{
						_CLI_device.quit();
						ROBO_flags::restart.set();
					}
					else if (command == robo_t::commands::SH)
					{
						handler_sh();
					}
					else if (command == robo_t::commands::SET)
					{
						handler_set();
					}
					else if (command == robo_t::commands::UPDATE)
					{
						FWOTA();
					}
					else if (command == robo_t::commands::EXIT || command == robo_t::commands::QUIT)
					{
						_CLI_device.quit();
					}
					else if (!handler_commands(command, _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::TOKEN_1), _CLI_device._command_line.token(ROBO_CLI_device::command_line_t::TOKEN_2)))
					{
						_CLI_device.error();
					}
				}
			}
		}
		_CLI_device.request();
	}
}

std::string ROBO_CLI::get_header_value(const std::string& line, const std::string& header) const
{
	return line.substr(strlen(header.c_str()));
}

void ROBO_CLI::FWOTA()
{
	if (_restart_required)
	{
		_CLI_device.println("OTA already completed. Restart required.");
		_CLI_device.flush();
		return;
	}
	_CLI_device.println(std::string("Fetching http://") + _settings.update_host() + ":" + std::to_string(_settings.update_port()) + _settings.update_binary());
	_CLI_device.flush();
	const int content_length = ROBO_FWOTA::HTTP_open(_settings.update_host(), _settings.update_port(), _settings.update_binary());
	if (content_length > 0)
	{
		if (const esp_err_t err = ROBO_FWOTA::OTA_start(content_length); err != ESP_OK)
		{
			ROBO_FWOTA::HTTP_close();
			_CLI_device.println(std::string("OTA start failed: ") + esp_err_to_name(err));
			_CLI_device.flush();
			return;
		}
		_CLI_device.println(std::string("FW size: " + std::to_string(content_length) + " bytes"));
		_CLI_device.flush();
		int total_read{};
		bool need_LN{};
		while (total_read < content_length)
		{
			const int bytes_read = ROBO_FWOTA::HTTP_read();
			if (bytes_read <= 0 || bytes_read > content_length - total_read)
			{
				break;
			}
			if (ROBO_FWOTA::OTA_write() != ESP_OK)
			{
				_CLI_device.println("OTA write error");
				_CLI_device.flush();
				break;
			}
			total_read += bytes_read;
			_CLI_device.print(ROBO_CLI_device::special_characters_t::CR + std::to_string(total_read) + " bytes written");
			_CLI_device.flush();
			need_LN = true;
		}
		if (need_LN)
		{
			_CLI_device.println();
			_CLI_device.flush();
		}
		if (content_length == total_read)
		{
			esp_err_t err = ROBO_FWOTA::OTA_finish();
			if (ESP_OK == err)
			{
				err = ROBO_FWOTA::OTA_set_boot_partition();
				if (ESP_OK == err)
				{
					_restart_required = true;
					_CLI_device.println(std::string("OTA completed"));
					message_need_to_restart();
					_CLI_device.flush();
				}
				else
				{
					_CLI_device.println(std::string("Failed to set boot partition"));
					_CLI_device.flush();
				}
			}
			else
			{
				_CLI_device.println(std::string("OTA finishing failed"));
				_CLI_device.flush();
			}
		}
		else
		{
			_CLI_device.println(std::string("Fetching failed"));
			_CLI_device.flush();
			ROBO_FWOTA::OTA_abort();
		}
	}
	else
	{
		_CLI_device.println(std::string("Connection failed"));
		_CLI_device.flush();
	}
	ROBO_FWOTA::HTTP_close();
}
