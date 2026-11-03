#include "CLI.h"

void HOME_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(__HOME::titles::NVRAM::MQTT_WST_unit, _settings.MQTT_WST_unit(), true);
	print_parameter(__HOME::titles::NVRAM::display_mode, _settings.display_mode(), true);
	print_parameter(__HOME::titles::NVRAM::display_detect_range, _settings.display_detect_range(), true);
	print_parameter(__HOME::titles::NVRAM::display_delay, _settings.display_delay(), true);
}

bool HOME_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (ROBO_CLI::set_parameter(name, value))
	{
		return true;
	}
	if (name == __HOME::variables::MQTT_WST_unit)
	{
		set_MQTT_WST_unit(value);
	}
	else if (name == __HOME::variables::display_mode)
	{
		set_display_mode(value);
	}
	else if (name == __HOME::variables::display_detect_range)
	{
		set_display_detect_range(value);
	}
	else if (name == __HOME::variables::display_delay)
	{
		set_display_delay(value);
	}
	else
	{
		return false;
	}
	return true;
}

void HOME_CLI::set_MQTT_WST_unit(const std::string& value)
{
	_settings.set_MQTT_WST_unit(value.c_str());
	print_parameter(__HOME::titles::NVRAM::MQTT_WST_unit, _settings.MQTT_WST_unit());
}

void HOME_CLI::set_display_mode(const std::string& value)
{
	_settings.set_display_mode(std::stol(value));
	print_parameter(__HOME::titles::NVRAM::display_mode, _settings.display_mode());
}

void HOME_CLI::set_display_detect_range(const std::string& value)
{
	_settings.set_display_detect_range(std::stol(value));
	print_parameter(__HOME::titles::NVRAM::display_detect_range, _settings.display_detect_range());
}

void HOME_CLI::set_display_delay(const std::string& value)
{
	_settings.set_display_delay(std::stol(value));
	print_parameter(__HOME::titles::NVRAM::display_delay, _settings.display_delay());
}
