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
		if (name.length() < __parameter_title_length - 1)
		{
			_CLI_device.print(std::string(__parameter_title_length - name.length() - 1, ' '));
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

void ROBO_CLI::print_parameter(const std::string& name, const __type_int_optional value, const bool tabulation)
{
	print_parameter(name, value ? std::to_string(*value) : __values::no_data, tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const __type_float_optional value, const bool tabulation)
{
	print_parameter(name, value ? std::format("{:.1f}", *value) : __values::no_data, tabulation);
}

void ROBO_CLI::print_parameter(const std::string& name, const float value, const bool tabulation)
{
	print_parameter(name, std::isnan(value) ? __values::no_data : std::format("{:.1f}", value), tabulation);
}

void ROBO_CLI::print_parameter_precision_5(const std::string& name, const float value, const bool tabulation)
{
	print_parameter(name, std::isnan(value) ? __values::no_data : std::format("{:.5f}", value), tabulation);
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
	print_parameter(name, value ? __values::bool_true : __values::bool_false, tabulation);
}

void ROBO_CLI::message(const std::string& message)
{
	_CLI_device.println(message);
}

void ROBO_CLI::message_need_to_restart()
{
	message(__ROBO::messages::need_to_restart);
}

void ROBO_CLI::message_NTP_synchronization_forced()
{
	message(__ROBO::messages::NTP_synchronization_forced);
}

void ROBO_CLI::print_section(const std::string& name)
{
	_CLI_device.println(std::string("[") + name + "]");
}

void ROBO_CLI::sh_NVRAM()
{
	print_section(__ROBO::sections::NVRAM);
	print_parameter(__ROBO::titles::NVRAM::device_name, _settings.device_name(), true);
	print_parameter(__ROBO::titles::NVRAM::device_password, _settings.device_password(), true);
	print_parameter(__ROBO::titles::NVRAM::WIFI_SSID, _settings.WIFI_SSID(), true);
	print_parameter(__ROBO::titles::NVRAM::WIFI_password, _settings.WIFI_password(), true);
	print_parameter(__ROBO::titles::NVRAM::update_host, _settings.update_host(), true);
	print_parameter(__ROBO::titles::NVRAM::update_port, _settings.update_port(), true);
	print_parameter(__ROBO::titles::NVRAM::update_binary, _settings.update_binary(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_host, _settings.MQTT_host(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_port, _settings.MQTT_port(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_login, _settings.MQTT_login(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_password, _settings.MQTT_password(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_ID, _settings.MQTT_ID(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_site, _settings.MQTT_site(), true);
	print_parameter(__ROBO::titles::NVRAM::MQTT_unit, _settings.MQTT_unit(), true);
	print_parameter(__ROBO::titles::NVRAM::NTP_host, _settings.NTP_host(), true);
	print_parameter(__ROBO::titles::NVRAM::NTP_secondary_host, _settings.NTP_secondary_host(), true);
	print_parameter(__ROBO::titles::NVRAM::NTP_request_interval, _settings.NTP_request_interval(), true);
	print_parameter(__ROBO::titles::NVRAM::NTP_retry_interval, _settings.NTP_retry_interval(), true);
	print_parameter(__ROBO::titles::NVRAM::TZ, _settings.TZ(), true);
	print_parameter(__ROBO::titles::NVRAM::tabulation, _settings.tabulation(), true);
}

bool ROBO_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	return false;
}

void ROBO_CLI::sh_system()
{
	print_section(__ROBO::sections::system);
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
	print_parameter(__ROBO::titles::system::model, model, true);
	print_parameter(__ROBO::titles::system::revision, chip_info.revision, true);
	print_parameter(__ROBO::titles::system::cores, chip_info.cores, true);
	print_parameter(__ROBO::titles::system::embedded_flash, (chip_info.features & CHIP_FEATURE_EMB_FLASH) != 0, true);
	print_parameter(__ROBO::titles::system::embedded_PSRAM, (chip_info.features & CHIP_FEATURE_EMB_PSRAM) != 0, true);
	print_parameter(__ROBO::titles::system::WiFi_2_4_GHz, (chip_info.features & CHIP_FEATURE_WIFI_BGN) != 0, true);
	print_parameter(__ROBO::titles::system::BT, (chip_info.features & CHIP_FEATURE_BT) != 0, true);
	print_parameter(__ROBO::titles::system::BLE, (chip_info.features & CHIP_FEATURE_BLE) != 0, true);
	print_parameter(__ROBO::titles::system::IEEE_802_15_4, (chip_info.features & CHIP_FEATURE_IEEE802154) != 0, true);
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
	print_parameter(__ROBO::titles::system::reset_reason, reset_reason, true);
#ifndef CONFIG_IDF_TARGET_ESP32C3
	ROBO_esp::__type_backtrace_optional backtrace = ROBO_esp::backtrace();
	if (backtrace)
	{
		std::string s;
		for (int i = 0; i < ROBO_esp::__backtrace_depth; ++i)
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
			print_parameter(__ROBO::titles::system::backtrace, s, true);
		}
	}
#endif
}

void ROBO_CLI::sh_memory()
{
	print_section(__ROBO::sections::memory);
	print_parameter(__ROBO::titles::memory::PSRAM_size, int(ROBO_esp::PSRAM_size()), true);
	print_parameter(__ROBO::titles::memory::PSRAM_heap_size, int(ROBO_esp::PSRAM_heap_size()), true);
	print_parameter(__ROBO::titles::memory::DRAM_heap_size, int(ROBO_esp::DRAM_heap_size()), true);
	print_parameter(__ROBO::titles::memory::stack_high_water_mark, int(uxTaskGetStackHighWaterMark(nullptr)), true);
}

void ROBO_CLI::sh_WIFI()
{
	print_section(__ROBO::sections::WIFI);
	const bool connected = ROBO_WIFI_device::connected();
	print_parameter(__ROBO::titles::WIFI::status, connected ? __values::connected : __values::not_connected, true);
	if (connected)
	{
		print_parameter(__ROBO::titles::WIFI::SSID, ROBO_WIFI_device::SSID(), true);
		print_parameter(__ROBO::titles::WIFI::RSSI, ROBO_WIFI_device::RSSI(), true);
		print_parameter(__ROBO::titles::WIFI::MAC_address, ROBO_WIFI_device::MAC_address(), true);
		print_parameter(__ROBO::titles::WIFI::IP_address, ROBO_std::to_string(ROBO_WIFI_device::IP()), true);
		print_parameter(__ROBO::titles::WIFI::netmask, ROBO_std::to_string(ROBO_WIFI_device::netmask()), true);
		print_parameter(__ROBO::titles::WIFI::gateway, ROBO_std::to_string(ROBO_WIFI_device::gatewayIP()), true);
		print_parameter(__ROBO::titles::WIFI::DNS, ROBO_std::to_string(ROBO_WIFI_device::DNSIP()), true);
	}
}

void ROBO_CLI::sh_date_time()
{
	print_section(__ROBO::sections::date_time);
	ROBO_date_time::set();
	print_parameter(__ROBO::titles::date_time::date, std::format("{:02d}.{:02d}.{:02d}, {}", ROBO_date_time::mday(), ROBO_date_time::month(), ROBO_date_time::year(), ROBO_date_time::wday_cstr()), true);
	print_parameter(__ROBO::titles::date_time::time, std::format("{:02d}:{:02d}.{:02d}", ROBO_date_time::hour(), ROBO_date_time::minutes(), ROBO_date_time::seconds()), true);
}

void ROBO_CLI::sh_runtime()
{
	print_section(__ROBO::sections::runtime);
	print_parameter(__ROBO::titles::runtime::uptime, ROBO_timer::seconds(), true);
	print_parameter(__ROBO::titles::runtime::loop, ROBO_debug::get_loop_micros(), true);
	for (int i = 0; i < ROBO_debug::__values_quantity; ++i)
	{
		print_parameter((std::string(__ROBO::titles::runtime::debug_value) + std::to_string(i)).c_str(), ROBO_debug::get(i), true);
	}
}

bool ROBO_CLI::sh_section(const std::string& section)
{
	if (__ROBO::sections::system == section)
	{
		sh_system();
	}
	else if (__ROBO::sections::memory == section)
	{
		sh_memory();
	}
	else if (__ROBO::sections::NVRAM == section)
	{
		sh_NVRAM();
	}
	else if (__ROBO::sections::WIFI == section)
	{
		sh_WIFI();
	}
	else if (__ROBO::sections::date_time == section)
	{
		sh_date_time();
	}
	else if (__ROBO::sections::runtime == section)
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
			std::string section = _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_1);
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
		std::string parameter_1 = _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_1);
		ROBO_std::to_upper(parameter_1);
		std::string parameter_2;
		if (_CLI_device._command_line.tokens_quantity() > 2)
		{
			parameter_2 = _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_2);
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
	print_parameter(__ROBO::titles::NVRAM::device_name, _settings.device_name());
	_CLI_device.set_device_name(_settings.device_name());
}

void ROBO_CLI::set_device_password(const std::string& value)
{
	if (value.size() > ROBO_settings::__device_password_max_length)
	{
		_CLI_device.println(std::format("Device password is too long (maximum {} bytes).", ROBO_settings::__device_password_max_length));
		return;
	}
	_settings.set_device_password(value);
	print_parameter(__ROBO::titles::NVRAM::device_password, _settings.device_password());
}

void ROBO_CLI::set_WIFI_SSID(const std::string& value)
{
	if (value.size() > ROBO_settings::__WIFI_SSID_max_length)
	{
		_CLI_device.println(std::format("Wi-Fi SSID is too long (maximum {} bytes).", ROBO_settings::__WIFI_SSID_max_length));
		return;
	}
	_settings.set_WIFI_SSID(value);
	print_parameter(__ROBO::titles::NVRAM::WIFI_SSID, _settings.WIFI_SSID());
	message_need_to_restart();
}

void ROBO_CLI::set_WIFI_password(const std::string& value)
{
	if (value.size() < ROBO_settings::__WIFI_password_min_length ||
	    value.size() > ROBO_settings::__WIFI_password_max_length)
	{
		_CLI_device.println(std::format(
			"Wi-Fi password must be {} to {} bytes.",
			ROBO_settings::__WIFI_password_min_length,
			ROBO_settings::__WIFI_password_max_length));
		return;
	}
	_settings.set_WIFI_password(value);
	print_parameter(__ROBO::titles::NVRAM::WIFI_password, _settings.WIFI_password());
	message_need_to_restart();
}

void ROBO_CLI::set_update_host(const std::string& value)
{
	_settings.set_update_host(value);
	print_parameter(__ROBO::titles::NVRAM::update_host, _settings.update_host());
}

bool ROBO_CLI::set_update_port(const std::string& value)
{
	const auto port = ROBO_std::stoi_optional(value, ROBO_settings::__min_port, ROBO_settings::__max_port);
	if (!port)
	{
		return false;
	}
	_settings.set_update_port(static_cast<uint16_t>(*port));
	print_parameter(__ROBO::titles::NVRAM::update_port, _settings.update_port());
	return true;
}

void ROBO_CLI::set_update_binary(const std::string& value)
{
	_settings.set_update_binary(value);
	print_parameter(__ROBO::titles::NVRAM::update_binary, _settings.update_binary());
}

void ROBO_CLI::set_MQTT_host(const std::string& value)
{
	_settings.set_MQTT_host(value);
	print_parameter(__ROBO::titles::NVRAM::MQTT_host, _settings.MQTT_host());
	message_need_to_restart();
}

bool ROBO_CLI::set_MQTT_port(const std::string& value)
{
	const auto port = ROBO_std::stoi_optional(value, ROBO_settings::__min_port, ROBO_settings::__max_port);
	if (!port)
	{
		return false;
	}
	_settings.set_MQTT_port(static_cast<uint16_t>(*port));
	print_parameter(__ROBO::titles::NVRAM::MQTT_port, _settings.MQTT_port());
	message_need_to_restart();
	return true;
}

void ROBO_CLI::set_MQTT_login(const std::string& value)
{
	if (value.size() > ROBO_settings::__MQTT_login_max_length)
	{
		_CLI_device.println(std::format("MQTT login is too long (maximum {} bytes).", ROBO_settings::__MQTT_login_max_length));
		return;
	}
	_settings.set_MQTT_login(value);
	print_parameter(__ROBO::titles::NVRAM::MQTT_login, _settings.MQTT_login());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_password(const std::string& value)
{
	if (value.size() > ROBO_settings::__MQTT_password_max_length)
	{
		_CLI_device.println(std::format("MQTT password is too long (maximum {} bytes).", ROBO_settings::__MQTT_password_max_length));
		return;
	}
	_settings.set_MQTT_password(value);
	print_parameter(__ROBO::titles::NVRAM::MQTT_password, _settings.MQTT_password());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_ID(const std::string& value)
{
	if (value.size() > ROBO_settings::__MQTT_ID_max_length)
	{
		_CLI_device.println(std::format("MQTT client ID is too long (maximum {} bytes).", ROBO_settings::__MQTT_ID_max_length));
		return;
	}
	_settings.set_MQTT_ID(value);
	print_parameter(__ROBO::titles::NVRAM::MQTT_ID, _settings.MQTT_ID());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_site(const std::string& value)
{
	if (value.size() > ROBO_settings::__MQTT_site_max_length)
	{
		_CLI_device.println(std::format("MQTT site is too long (maximum {} bytes).", ROBO_settings::__MQTT_site_max_length));
		return;
	}
	_settings.set_MQTT_site(value);
	print_parameter(__ROBO::titles::NVRAM::MQTT_site, _settings.MQTT_site());
	message_need_to_restart();
}

void ROBO_CLI::set_MQTT_unit(const std::string& value)
{
	if (value.size() > ROBO_settings::__MQTT_unit_max_length)
	{
		_CLI_device.println(std::format("MQTT unit is too long (maximum {} bytes).", ROBO_settings::__MQTT_unit_max_length));
		return;
	}
	_settings.set_MQTT_unit(value);
	print_parameter(__ROBO::titles::NVRAM::MQTT_unit, _settings.MQTT_unit());
	message_need_to_restart();
}

void ROBO_CLI::set_NTP_host(const std::string& value)
{
	_settings.set_NTP_host(value);
	print_parameter(__ROBO::titles::NVRAM::NTP_host, _settings.NTP_host());
}

void ROBO_CLI::set_NTP_secondary_host(const std::string& value)
{
	_settings.set_NTP_secondary_host(value);
	print_parameter(__ROBO::titles::NVRAM::NTP_secondary_host, _settings.NTP_secondary_host());
}

bool ROBO_CLI::set_NTP_request_interval(const std::string& value)
{
	const auto interval = ROBO_std::stoi_optional(value, 0, ROBO_settings::__NTP::maximal_request_interval);
	if (!interval)
	{
		return false;
	}
	_settings.set_NTP_request_interval(static_cast<uint16_t>(*interval));
	print_parameter(__ROBO::titles::NVRAM::NTP_request_interval, _settings.NTP_request_interval());
	message_NTP_synchronization_forced();
	ROBO_SNTP::__flags::time_request.set();
	return true;
}

bool ROBO_CLI::set_NTP_retry_interval(const std::string& value)
{
	const auto interval = ROBO_std::stoi_optional(value, ROBO_settings::__NTP::minimal_retry_interval, ROBO_settings::__NTP::maximal_retry_interval);
	if (!interval)
	{
		return false;
	}
	_settings.set_NTP_retry_interval(static_cast<uint8_t>(*interval));
	print_parameter(__ROBO::titles::NVRAM::NTP_retry_interval, _settings.NTP_retry_interval());
	return true;
}

void ROBO_CLI::set_TZ(const std::string& value)
{
	_settings.set_TZ(value);
	print_parameter(__ROBO::titles::NVRAM::TZ, _settings.TZ());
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
	print_parameter(__ROBO::titles::NVRAM::tabulation, _settings.tabulation());
	return true;
}

bool ROBO_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (name == __ROBO::variables::device_name)
	{
		set_device_name(value);
	}
	else if (name == __ROBO::variables::device_password)
	{
		set_device_password(value);
	}
	else if (name == __ROBO::variables::WIFI_SSID)
	{
		set_WIFI_SSID(value);
	}
	else if (name == __ROBO::variables::WIFI_password)
	{
		set_WIFI_password(value);
	}
	else if (name == __ROBO::variables::update_host)
	{
		set_update_host(value);
	}
	else if (name == __ROBO::variables::update_port)
	{
		return set_update_port(value);
	}
	else if (name == __ROBO::variables::update_binary)
	{
		set_update_binary(value);
	}
	else if (name == __ROBO::variables::MQTT_host)
	{
		set_MQTT_host(value);
	}
	else if (name == __ROBO::variables::MQTT_port)
	{
		return set_MQTT_port(value);
	}
	else if (name == __ROBO::variables::MQTT_login)
	{
		set_MQTT_login(value);
	}
	else if (name == __ROBO::variables::MQTT_password)
	{
		set_MQTT_password(value);
	}
	else if (name == __ROBO::variables::MQTT_ID)
	{
		set_MQTT_ID(value);
	}
	else if (name == __ROBO::variables::MQTT_site)
	{
		set_MQTT_site(value);
	}
	else if (name == __ROBO::variables::MQTT_unit)
	{
		set_MQTT_unit(value);
	}
	else if (name == __ROBO::variables::NTP_host)
	{
		set_NTP_host(value);
	}
	else if (name == __ROBO::variables::NTP_secondary_host)
	{
		set_NTP_secondary_host(value);
	}
	else if (name == __ROBO::variables::NTP_request_interval)
	{
		return set_NTP_request_interval(value);
	}
	else if (name == __ROBO::variables::NTP_retry_interval)
	{
		return set_NTP_retry_interval(value);
	}
	else if (name == __ROBO::variables::TZ)
	{
		set_TZ(value);
	}
	else if (name == __ROBO::variables::tabulation)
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
	std::string name = _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_1);
	ROBO_std::to_upper(name);
	const std::string value = _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_2);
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
	return _telnet_server.start(__telnet_port);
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
				if (_CLI_device._command_line.tokens_quantity() == ROBO_CLI_device::__command_line::__error_quantity)
				{
					_CLI_device.error();
				}
				else if (0 != _CLI_device._command_line.tokens_quantity())
				{
					std::string command = _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_0);
					ROBO_std::to_upper(command);
					const bool no_arguments_allowed =
						command == __ROBO::commands::NTP ||
						command == __ROBO::commands::restart ||
						command == __ROBO::commands::update ||
						command == __ROBO::commands::exit ||
						command == __ROBO::commands::quit;
					if (no_arguments_allowed && _CLI_device._command_line.tokens_quantity() != 1)
					{
						_CLI_device.error();
					}
					else if (command == __ROBO::commands::NTP)
					{
						ROBO_SNTP::__flags::time_request.set();
						message_NTP_synchronization_forced();
					}
					else if (command == __ROBO::commands::restart)
					{
						_CLI_device.quit();
						ROBO_flags::restart.set();
					}
					else if (command == __ROBO::commands::sh)
					{
						handler_sh();
					}
					else if (command == __ROBO::commands::set)
					{
						handler_set();
					}
					else if (command == __ROBO::commands::update)
					{
						FWOTA();
					}
					else if (command == __ROBO::commands::exit || command == __ROBO::commands::quit)
					{
						_CLI_device.quit();
					}
					else if (!handler_commands(command, _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_1), _CLI_device._command_line.token(ROBO_CLI_device::__command_line::__token_2)))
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
			_CLI_device.print(ROBO_CLI_device::__special_characters::CR + std::to_string(total_read) + " bytes written");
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
