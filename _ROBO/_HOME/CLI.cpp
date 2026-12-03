#include "CLI.h"

void HOME_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(__HOME::titles::NVRAM::MQTT_WST_UNIT, _settings.MQTT_WST_unit(), true);
	print_parameter(__HOME::titles::NVRAM::DISPLAY_MODE, _settings.display_mode(), true);
	print_parameter(__HOME::titles::NVRAM::DISPLAY_DETECT_RANGE, _settings.display_detect_range(), true);
	print_parameter(__HOME::titles::NVRAM::DISPLAY_DELAY, _settings.display_delay(), true);
}

bool HOME_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (ROBO_CLI::set_parameter(name, value))
	{
		return true;
	}
	if (name == __HOME::variables::MQTT_WST_UNIT)
	{
		set_MQTT_WST_unit(value);
	}
	else if (name == __HOME::variables::DISPLAY_MODE)
	{
		return set_display_mode(value);
	}
	else if (name == __HOME::variables::DISPLAY_DETECT_RANGE)
	{
		return set_display_detect_range(value);
	}
	else if (name == __HOME::variables::DISPLAY_DELAY)
	{
		return set_display_delay(value);
	}
	else
	{
		return false;
	}
	return true;
}

void HOME_CLI::set_MQTT_WST_unit(const std::string& value)
{
	_settings.set_MQTT_WST_unit(value);
	print_parameter(__HOME::titles::NVRAM::MQTT_WST_UNIT, _settings.MQTT_WST_unit());
	message_need_to_restart();
}

bool HOME_CLI::set_display_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, HOME_settings::__display_modes::OFF, HOME_settings::__display_modes::AUTOMATIC);
	if (!mode)
	{
		return false;
	}
	_settings.set_display_mode(static_cast<uint8_t>(*mode));
	print_parameter(__HOME::titles::NVRAM::DISPLAY_MODE, _settings.display_mode());
	return true;
}

bool HOME_CLI::set_display_detect_range(const std::string& value)
{
	const auto range = ROBO_std::stoi_optional(value, HOME_settings::MINIMAL_DISPLAY_DETECT_RANGE, HOME_settings::MAXIMAL_DISPLAY_DETECT_RANGE);
	if (!range)
	{
		return false;
	}
	_settings.set_display_detect_range(static_cast<uint16_t>(*range));
	print_parameter(__HOME::titles::NVRAM::DISPLAY_DETECT_RANGE, _settings.display_detect_range());
	return true;
}

bool HOME_CLI::set_display_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, HOME_settings::MINIMAL_DISPLAY_DELAY, HOME_settings::MAXIMAL_DISPLAY_DELAY);
	if (!delay)
	{
		return false;
	}
	_settings.set_display_delay(static_cast<uint8_t>(*delay));
	print_parameter(__HOME::titles::NVRAM::DISPLAY_DELAY, _settings.display_delay());
	return true;
}
