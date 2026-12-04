#include "CLI.h"

namespace CLI
{
	struct HOME
	{
		struct VARIABLES
		{
			static constexpr auto MQTT_WST_UNIT = "MQTTWSTUNIT";
			static constexpr auto DISPLAY_MODE = "DISPLAYMODE";
			static constexpr auto DISPLAY_DETECT_RANGE = "DISPLAYDETECTRANGE";
			static constexpr auto DISPLAY_DELAY = "DISPLAYDELAY";
		};
		struct TITLES
		{
			struct NVRAM
			{
				static constexpr auto MQTT_WST_UNIT = "MQTT WST unit";
				static constexpr auto DISPLAY_MODE = "Display mode";
				static constexpr auto DISPLAY_DETECT_RANGE = "Display detect range (cm)";
				static constexpr auto DISPLAY_DELAY = "Display delay (sec)";
			};
		};
	};
}

void HOME_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(CLI::HOME::TITLES::NVRAM::MQTT_WST_UNIT, m_settings.MQTT_WST_unit(), true);
	print_parameter(CLI::HOME::TITLES::NVRAM::DISPLAY_MODE, m_settings.display_mode(), true);
	print_parameter(CLI::HOME::TITLES::NVRAM::DISPLAY_DETECT_RANGE, m_settings.display_detect_range(), true);
	print_parameter(CLI::HOME::TITLES::NVRAM::DISPLAY_DELAY, m_settings.display_delay(), true);
}

bool HOME_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (ROBO_CLI::set_parameter(name, value))
	{
		return true;
	}
	if (name == CLI::HOME::VARIABLES::MQTT_WST_UNIT)
	{
		set_MQTT_WST_unit(value);
	}
	else if (name == CLI::HOME::VARIABLES::DISPLAY_MODE)
	{
		return set_display_mode(value);
	}
	else if (name == CLI::HOME::VARIABLES::DISPLAY_DETECT_RANGE)
	{
		return set_display_detect_range(value);
	}
	else if (name == CLI::HOME::VARIABLES::DISPLAY_DELAY)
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
	m_settings.set_MQTT_WST_unit(value);
	print_parameter(CLI::HOME::TITLES::NVRAM::MQTT_WST_UNIT, m_settings.MQTT_WST_unit());
	message_need_to_restart();
}

bool HOME_CLI::set_display_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, HOME_settings::DISPLAY_MODES::OFF, HOME_settings::DISPLAY_MODES::AUTOMATIC);
	if (!mode)
	{
		return false;
	}
	m_settings.set_display_mode(static_cast<uint8_t>(*mode));
	print_parameter(CLI::HOME::TITLES::NVRAM::DISPLAY_MODE, m_settings.display_mode());
	return true;
}

bool HOME_CLI::set_display_detect_range(const std::string& value)
{
	const auto range = ROBO_std::stoi_optional(value, HOME_settings::MINIMAL_DISPLAY_DETECT_RANGE, HOME_settings::MAXIMAL_DISPLAY_DETECT_RANGE);
	if (!range)
	{
		return false;
	}
	m_settings.set_display_detect_range(static_cast<uint16_t>(*range));
	print_parameter(CLI::HOME::TITLES::NVRAM::DISPLAY_DETECT_RANGE, m_settings.display_detect_range());
	return true;
}

bool HOME_CLI::set_display_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, HOME_settings::MINIMAL_DISPLAY_DELAY, HOME_settings::MAXIMAL_DISPLAY_DELAY);
	if (!delay)
	{
		return false;
	}
	m_settings.set_display_delay(static_cast<uint8_t>(*delay));
	print_parameter(CLI::HOME::TITLES::NVRAM::DISPLAY_DELAY, m_settings.display_delay());
	return true;
}
