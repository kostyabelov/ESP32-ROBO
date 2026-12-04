#include "CLI.h"

namespace CLI
{
	struct ROOM
	{
		struct SECTIONS
		{
			static constexpr auto POWER = "POWER";
			static constexpr auto SENSORS = "SENSORS";
		};
		struct VARIABLES
		{
			static constexpr auto AUTOMATIC_TEMPERATURE = "AUTOMATICTEMPERATURE";
			static constexpr auto POWER_RELAY_MODE = "POWERRELAYMODE";
			static constexpr auto MAX_HEATERS = "MAXHEATERS";
			static constexpr auto HEATING_MODE = "HEATINGMODE";
			static constexpr auto RS_NAME = "RSNAME";
			static constexpr auto RS_STATE = "RSSTATE";
			static constexpr auto RS_TIMER_ENABLED = "RSTIMERENABLED";
			static constexpr auto RS_TIMER_HOUR_ON = "RSTIMERHOURON";
			static constexpr auto RS_TIMER_HOUR_OFF = "RSTIMERHOUROFF";
			static constexpr auto LIGHTS_12_MODE = "LIGHTS12MODE";
			static constexpr auto LIGHTS_23_MODE = "LIGHTS23MODE";
			static constexpr auto LIGHTS_34_MODE = "LIGHTS34MODE";
			static constexpr auto BUTTON_MODE_BUTTON = "BUTTON";
			static constexpr auto BUTTON_MODE_MODE = "MODE";
			static constexpr auto LIGHTS_TIMEOUT = "LIGHTSTIMEOUT";
			static constexpr auto MAX_LIGHTS = "MAXLIGHTS";
			static constexpr auto LIGHT_STATE_LIGHT = "LIGHT";
			static constexpr auto LIGHT_STATE_STATE = "STATE";
			static constexpr auto POWER_OVERRIDEN = "POWEROVERRIDEN";
			static constexpr auto S_CONNECTION_CHANGE_DELAY = "SCONNECTIONCHANGEDELAY";
		};
		struct TITLES
		{
			struct NVRAM
			{
				static constexpr auto AUTOMATIC_TEMPERATURE = "Automatic temperature";
				static constexpr auto POWER_RELAY_MODE = "Power relay mode";
				static constexpr auto MAX_HEATERS = "Max heaters";
				static constexpr auto HEATING_MODE = "Heating mode";
				static constexpr auto HEATING_STATE = "Heating state (*)";
				static constexpr auto RS_ENABLED = "RS enabled";
				static constexpr auto RS_NAME = "RS name";
				static constexpr auto RS_STATE = "RS state";
				static constexpr auto RS_TIMER_ENABLED = "RS timer enabled";
				static constexpr auto RS_TIMER_HOUR_ON = "RS timer hour on";
				static constexpr auto RS_TIMER_HOUR_OFF = "RS timer hour off";
				static constexpr auto LIGHTS_12_MODE = "Lights 12 mode";
				static constexpr auto LIGHTS_23_MODE = "Lights 23 mode";
				static constexpr auto LIGHTS_34_MODE = "Lights 34 mode";
				static constexpr auto BUTTON_MODE_BUTTON = "Button ";
				static constexpr auto BUTTON_MODE_MODE = " mode";
				static constexpr auto LIGHTS_TIMEOUT = "Lights timeout";
				static constexpr auto MAX_LIGHTS = "Max lights";
				static constexpr auto LIGHT_STATE_LIGHT = "Light ";
				static constexpr auto LIGHT_STATE_STATE = " state";
				static constexpr auto S_CONNECTION_CHANGE_DELAY = "S connection change delay";
			};
			struct POWER
			{
				static constexpr auto SOURCE = "Power source";
				static constexpr auto OVERRIDEN = "Power overriden";
			};
			struct SENSORS
			{
				static constexpr auto TEMPERATURE = "Temperature (C)";
				static constexpr auto HUMIDITY = "Humidity (%)";
				static constexpr auto PRESSURE = "Pressure (mmHg)";
			};
		};
	};
}

void ROOM_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	print_parameter(CLI::ROOM::TITLES::NVRAM::AUTOMATIC_TEMPERATURE, m_settings.automatic_temperature(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::POWER_RELAY_MODE, m_settings.power_relay_mode(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::MAX_HEATERS, m_settings.max_heaters(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::HEATING_MODE, m_settings.heating_mode(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::HEATING_STATE, m_room.heating_state(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_ENABLED, m_settings.RS_enabled(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_NAME, m_settings.RS_name(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_STATE, m_settings.RS_state(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_TIMER_ENABLED, m_settings.RS_timer_enabled(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_TIMER_HOUR_ON, m_settings.RS_timer_hour_on(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_TIMER_HOUR_OFF, m_settings.RS_timer_hour_off(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_12_MODE, m_settings.lights_12_mode(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_23_MODE, m_settings.lights_23_mode(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_34_MODE, m_settings.lights_34_mode(), true);
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		print_parameter((std::string() + CLI::ROOM::TITLES::NVRAM::BUTTON_MODE_BUTTON + char(CHAR_1 + i) + CLI::ROOM::TITLES::NVRAM::BUTTON_MODE_MODE), m_settings.button_mode(i), true);
	}
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_TIMEOUT, m_settings.lights_timeout(), true);
	print_parameter(CLI::ROOM::TITLES::NVRAM::MAX_LIGHTS, m_settings.max_lights(), true);
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		print_parameter((std::string() + CLI::ROOM::TITLES::NVRAM::LIGHT_STATE_LIGHT + char(CHAR_1 + i) + CLI::ROOM::TITLES::NVRAM::LIGHT_STATE_STATE), m_settings.light_state(i), true);
	}
	print_parameter(CLI::ROOM::TITLES::NVRAM::S_CONNECTION_CHANGE_DELAY, m_settings.S_connection_change_delay(), true);
}

void ROOM_CLI::sh_power()
{
	print_section(CLI::ROOM::SECTIONS::POWER);
	print_parameter(CLI::ROOM::TITLES::POWER::SOURCE, static_cast<int>(m_room.S_connection()), true);
	print_parameter(CLI::ROOM::TITLES::POWER::OVERRIDEN, m_room.S_connection_overriden(), true);
}

void ROOM_CLI::sh_sensors()
{
	print_section(CLI::ROOM::SECTIONS::SENSORS);
	print_parameter(CLI::ROOM::TITLES::SENSORS::TEMPERATURE, m_room.AHT21().temperature(), true);
	print_parameter(CLI::ROOM::TITLES::SENSORS::HUMIDITY, m_room.AHT21().humidity(), true);
	print_parameter(CLI::ROOM::TITLES::SENSORS::PRESSURE, m_room.BMP280().pressure_mmHg(), true);
}

bool ROOM_CLI::sh_section(const std::string& section)
{
	if (HOME_CLI::sh_section(section))
	{
		return true;
	}
	if (CLI::ROOM::SECTIONS::POWER == section)
	{
		sh_power();
	}
	else if (CLI::ROOM::SECTIONS::SENSORS == section)
	{
		sh_sensors();
	}
	else
	{
		return false;
	}
	return true;
}

void ROOM_CLI::sh_sections_override()
{
	HOME_CLI::sh_sections_override();
	sh_power();
	sh_sensors();
}

bool ROOM_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (HOME_CLI::set_parameter(name, value))
	{
		return true;
	}
	if (name == CLI::ROOM::VARIABLES::AUTOMATIC_TEMPERATURE)
	{
		return set_automatic_temperature(value);
	}
	else if (name == CLI::ROOM::VARIABLES::POWER_RELAY_MODE)
	{
		return set_power_relay_mode(value);
	}
	else if (name == CLI::ROOM::VARIABLES::MAX_HEATERS)
	{
		return set_max_heaters(value);
	}
	else if (name == CLI::ROOM::VARIABLES::LIGHTS_12_MODE)
	{
		return set_lights_12_mode(value);
	}
	else if (name == CLI::ROOM::VARIABLES::LIGHTS_23_MODE)
	{
		return set_lights_23_mode(value);
	}
	else if (name == CLI::ROOM::VARIABLES::LIGHTS_34_MODE)
	{
		return set_lights_34_mode(value);
	}
	else if (name == CLI::ROOM::VARIABLES::LIGHTS_TIMEOUT)
	{
		return set_lights_timeout(value);
	}
	else if (name == CLI::ROOM::VARIABLES::MAX_LIGHTS)
	{
		return set_max_lights(value);
	}
	else if (name == CLI::ROOM::VARIABLES::HEATING_MODE)
	{
		return set_heating_mode(value);
	}
	else if (name == CLI::ROOM::VARIABLES::RS_NAME)
	{
		set_RS_name(value);
	}
	else if (name == CLI::ROOM::VARIABLES::RS_STATE)
	{
		return set_RS_state(value);
	}
	else if (name == CLI::ROOM::VARIABLES::RS_TIMER_ENABLED)
	{
		return set_RS_timer_enabled(value);
	}
	else if (name == CLI::ROOM::VARIABLES::RS_TIMER_HOUR_ON)
	{
		return set_RS_timer_hour_on(value);
	}
	else if (name == CLI::ROOM::VARIABLES::RS_TIMER_HOUR_OFF)
	{
		return set_RS_timer_hour_off(value);
	}
	else if (name == CLI::ROOM::VARIABLES::POWER_OVERRIDEN)
	{
		return set_power_overriden(value);
	}
	else if (name == CLI::ROOM::VARIABLES::S_CONNECTION_CHANGE_DELAY)
	{
		return set_S_connection_change_delay(value);
	}
	else
	{
		for (uint8_t light = 0; light < MAX_LIGHTS; ++light)
		{
			if (std::string(CLI::ROOM::VARIABLES::BUTTON_MODE_BUTTON) + char(CHAR_1 + light) + CLI::ROOM::VARIABLES::BUTTON_MODE_MODE == name)
			{
				return set_button_mode(light, value);
			}
			if (std::string(CLI::ROOM::VARIABLES::LIGHT_STATE_LIGHT) + char(CHAR_1 + light) + CLI::ROOM::VARIABLES::LIGHT_STATE_STATE == name)
			{
				return set_light_state(light, value);
			}
		}
		return false;
	}
	return true;
}

bool ROOM_CLI::set_automatic_temperature(const std::string& value)
{
	const auto temperature = ROBO_std::stof_optional(value, ROOM_settings::AUTOMATIC_TEMPERATURE::MINIMAL, ROOM_settings::AUTOMATIC_TEMPERATURE::MAXIMAL);
	if (!temperature)
	{
		return false;
	}
	m_settings.set_automatic_temperature(*temperature);
	print_parameter(CLI::ROOM::TITLES::NVRAM::AUTOMATIC_TEMPERATURE, m_settings.automatic_temperature());
	return true;
}

bool ROOM_CLI::set_power_relay_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, ROOM_settings::POWER_RELAY::MAX_MODE);
	if (!mode)
	{
		return false;
	}
	m_settings.set_power_relay_mode(static_cast<uint8_t>(*mode));
	print_parameter(CLI::ROOM::TITLES::NVRAM::POWER_RELAY_MODE, m_settings.power_relay_mode());
	return true;
}

bool ROOM_CLI::set_max_heaters(const std::string& value)
{
	const auto heaters = ROBO_std::stoi_optional(value, 0, MAX_HEATERS);
	if (!heaters)
	{
		return false;
	}
	m_settings.set_max_heaters(static_cast<uint8_t>(*heaters));
	print_parameter(CLI::ROOM::TITLES::NVRAM::MAX_HEATERS, m_settings.max_heaters());
	return true;
}

bool ROOM_CLI::set_heating_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, ROOM_settings::HEATING_MODES::OFF, ROOM_settings::HEATING_MODES::AUTOMATIC);
	if (!mode)
	{
		return false;
	}
	m_settings.set_heating_mode(static_cast<uint8_t>(*mode));
	print_parameter(CLI::ROOM::TITLES::NVRAM::HEATING_MODE, m_settings.heating_mode());
	return true;
}

void ROOM_CLI::set_RS_name(const std::string& value)
{
	m_settings.set_RS_name(value);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_NAME, m_settings.RS_name());
}

bool ROOM_CLI::set_RS_state(const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, ROBO_settings::TOGGLE);
	if (!state)
	{
		return false;
	}
	m_settings.set_RS_state(*state);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_STATE, m_settings.RS_state());
	return true;
}

bool ROOM_CLI::set_RS_timer_enabled(const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, ROBO_settings::TOGGLE);
	if (!state)
	{
		return false;
	}
	m_settings.set_RS_timer_enabled(*state);
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_TIMER_ENABLED, m_settings.RS_timer_enabled());
	return true;
}

bool ROOM_CLI::set_RS_timer_hour_on(const std::string& value)
{
	const auto hour = ROBO_std::stoi_optional(value, 0, ROOM_settings::RS_TIMER_MAX_HOUR);
	if (!hour)
	{
		return false;
	}
	m_settings.set_RS_timer_hour_on(static_cast<uint8_t>(*hour));
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_TIMER_HOUR_ON, m_settings.RS_timer_hour_on());
	return true;
}

bool ROOM_CLI::set_RS_timer_hour_off(const std::string& value)
{
	const auto hour = ROBO_std::stoi_optional(value, 0, ROOM_settings::RS_TIMER_MAX_HOUR);
	if (!hour)
	{
		return false;
	}
	m_settings.set_RS_timer_hour_off(static_cast<uint8_t>(*hour));
	print_parameter(CLI::ROOM::TITLES::NVRAM::RS_TIMER_HOUR_OFF, m_settings.RS_timer_hour_off());
	return true;
}

bool ROOM_CLI::set_lights_12_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, 255);
	if (!mode)
	{
		return false;
	}
	m_settings.set_lights_12_mode(static_cast<uint8_t>(*mode));
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_12_MODE, m_settings.lights_12_mode());
	return true;
}

bool ROOM_CLI::set_lights_23_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, 255);
	if (!mode)
	{
		return false;
	}
	m_settings.set_lights_23_mode(static_cast<uint8_t>(*mode));
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_23_MODE, m_settings.lights_23_mode());
	return true;
}

bool ROOM_CLI::set_lights_34_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, 255);
	if (!mode)
	{
		return false;
	}
	m_settings.set_lights_34_mode(static_cast<uint8_t>(*mode));
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_34_MODE, m_settings.lights_34_mode());
	return true;
}

bool ROOM_CLI::set_lights_timeout(const std::string& value)
{
	const auto timeout = ROBO_std::stoi_optional(value, ROOM_settings::MIN_LIGHTS_TIMEOUT, ROOM_settings::MAX_LIGHTS_TIMEOUT);
	if (!timeout)
	{
		return false;
	}
	m_settings.set_lights_timeout(*timeout);
	print_parameter(CLI::ROOM::TITLES::NVRAM::LIGHTS_TIMEOUT, m_settings.lights_timeout());
	return true;
}

bool ROOM_CLI::set_max_lights(const std::string& value)
{
	const auto lights = ROBO_std::stoi_optional(value, 0, MAX_LIGHTS);
	if (!lights)
	{
		return false;
	}
	m_settings.set_max_lights(static_cast<uint8_t>(*lights));
	print_parameter(CLI::ROOM::TITLES::NVRAM::MAX_LIGHTS, m_settings.max_lights());
	return true;
}

bool ROOM_CLI::set_button_mode(const uint8_t button, const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, ROOM_settings::BUTTON_MODES::LOW, ROOM_settings::BUTTON_MODES::CHANGE);
	if (!mode)
	{
		return false;
	}
	m_settings.set_button_mode(button, static_cast<uint8_t>(*mode));
	print_parameter((std::string() + CLI::ROOM::TITLES::NVRAM::BUTTON_MODE_BUTTON + char(CHAR_1 + button) + CLI::ROOM::TITLES::NVRAM::BUTTON_MODE_MODE), m_settings.button_mode(button));
	message_need_to_restart();
	return true;
}

bool ROOM_CLI::set_light_state(const uint8_t light, const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, ROBO_settings::TOGGLE);
	if (!state)
	{
		return false;
	}
	m_settings.set_light_state(light, *state);
	print_parameter((std::string() + CLI::ROOM::TITLES::NVRAM::LIGHT_STATE_LIGHT + char(CHAR_1 + light) + CLI::ROOM::TITLES::NVRAM::LIGHT_STATE_STATE), m_settings.light_state(light));
	return true;
}

bool ROOM_CLI::set_power_overriden(const std::string& value)
{
	const auto overriden = ROBO_std::stoi_optional(value, 0, 1);
	if (!overriden)
	{
		return false;
	}
	m_room.set_S_connection_overriden(*overriden == 1);
	print_parameter(CLI::ROOM::TITLES::POWER::OVERRIDEN, m_room.S_connection_overriden());
	return true;
}

bool ROOM_CLI::set_S_connection_change_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, ROOM_settings::MINIMAL_S_CONNECTION_CHANGE_DELAY, ROOM_settings::MAXIMAL_S_CONNECTION_CHANGE_DELAY);
	if (!delay)
	{
		return false;
	}
	m_settings.set_S_connection_change_delay(static_cast<uint8_t>(*delay));
	print_parameter(CLI::ROOM::TITLES::NVRAM::S_CONNECTION_CHANGE_DELAY, m_settings.S_connection_change_delay());
	return true;
}

void ROOM_CLI::welcome_2()
{
	m_CLI_device.print("Device name: ");
	m_CLI_device.println(DEVICE_NAME);
	m_CLI_device.print("Firmware version: ");
	m_CLI_device.println(FIRMWARE_VERSION);
}
