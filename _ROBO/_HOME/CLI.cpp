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
		return set_display_mode(value);
	}
	else if (name == __HOME::variables::display_detect_range)
	{
		return set_display_detect_range(value);
	}
	else if (name == __HOME::variables::display_delay)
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
	_settings.set_MQTT_WST_unit(value.c_str());
	print_parameter(__HOME::titles::NVRAM::MQTT_WST_unit, _settings.MQTT_WST_unit());
	message_need_to_restart();
}

bool HOME_CLI::set_display_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, HOME_settings::__display_modes::off, HOME_settings::__display_modes::automatic);
	if (!mode)
	{
		return false;
	}
	_settings.set_display_mode(static_cast<uint8_t>(*mode));
	print_parameter(__HOME::titles::NVRAM::display_mode, _settings.display_mode());
	return true;
}

bool HOME_CLI::set_display_detect_range(const std::string& value)
{
	const auto range = ROBO_std::stoi_optional(value, HOME_settings::__minimal_display_detect_range, HOME_settings::__maximal_display_detect_range);
	if (!range)
	{
		return false;
	}
	_settings.set_display_detect_range(static_cast<uint16_t>(*range));
	print_parameter(__HOME::titles::NVRAM::display_detect_range, _settings.display_detect_range());
	return true;
}

bool HOME_CLI::set_display_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, HOME_settings::__minimal_display_delay, HOME_settings::__maximal_display_delay);
	if (!delay)
	{
		return false;
	}
	_settings.set_display_delay(static_cast<uint8_t>(*delay));
	print_parameter(__HOME::titles::NVRAM::display_delay, _settings.display_delay());
	return true;
}
