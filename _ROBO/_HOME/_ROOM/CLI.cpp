#include "CLI.h"

void ROOM_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	print_parameter(room_t::titles::NVRAM::AUTOMATIC_TEMPERATURE, _settings.automatic_temperature(), true);
	print_parameter(room_t::titles::NVRAM::POWER_RELAY_MODE, _settings.power_relay_mode(), true);
	print_parameter(room_t::titles::NVRAM::MAX_HEATERS, _settings.max_heaters(), true);
	print_parameter(room_t::titles::NVRAM::HEATING_MODE, _settings.heating_mode(), true);
	print_parameter(room_t::titles::NVRAM::HEATING_STATE, _room.heating_state(), true);
	print_parameter(room_t::titles::NVRAM::RS_ENABLED, _settings.RS_enabled(), true);
	print_parameter(room_t::titles::NVRAM::RS_NAME, _settings.RS_name(), true);
	print_parameter(room_t::titles::NVRAM::RS_STATE, _settings.RS_state(), true);
	print_parameter(room_t::titles::NVRAM::RS_TIMER_ENABLED, _settings.RS_timer_enabled(), true);
	print_parameter(room_t::titles::NVRAM::RS_TIMER_HOUR_ON, _settings.RS_timer_hour_on(), true);
	print_parameter(room_t::titles::NVRAM::RS_TIMER_HOUR_OFF, _settings.RS_timer_hour_off(), true);
	print_parameter(room_t::titles::NVRAM::LIGHTS_12_MODE, _settings.lights_12_mode(), true);
	print_parameter(room_t::titles::NVRAM::LIGHTS_23_MODE, _settings.lights_23_mode(), true);
	print_parameter(room_t::titles::NVRAM::LIGHTS_34_MODE, _settings.lights_34_mode(), true);
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		print_parameter((std::string() + room_t::titles::NVRAM::BUTTON_MODE_BUTTON + char(CHAR_1 + i) + room_t::titles::NVRAM::BUTTON_MODE_MODE), _settings.button_mode(i), true);
	}
	print_parameter(room_t::titles::NVRAM::LIGHTS_TIMEOUT, _settings.lights_timeout(), true);
	print_parameter(room_t::titles::NVRAM::MAX_LIGHTS, _settings.max_lights(), true);
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		print_parameter((std::string() + room_t::titles::NVRAM::LIGHT_STATE_LIGHT + char(CHAR_1 + i) + room_t::titles::NVRAM::LIGHT_STATE_STATE), _settings.light_state(i), true);
	}
	print_parameter(room_t::titles::NVRAM::S_CONNECTION_CHANGE_DELAY, _settings.S_connection_change_delay(), true);
}

void ROOM_CLI::sh_power()
{
	print_section(room_t::sections::POWER);
	print_parameter(room_t::titles::power::SOURCE, static_cast<int>(_room.S_connection()), true);
	print_parameter(room_t::titles::power::OVERRIDEN, _room.S_connection_overriden(), true);
}

void ROOM_CLI::sh_sensors()
{
	print_section(room_t::sections::SENSORS);
	print_parameter(room_t::titles::sensors::TEMPERATURE, _room.AHT21().temperature(), true);
	print_parameter(room_t::titles::sensors::HUMIDITY, _room.AHT21().humidity(), true);
	print_parameter(room_t::titles::sensors::PRESSURE, _room.BMP280().pressure_mmHg(), true);
}

bool ROOM_CLI::sh_section(const std::string& section)
{
	if (HOME_CLI::sh_section(section))
	{
		return true;
	}
	if (room_t::sections::POWER == section)
	{
		sh_power();
	}
	else if (room_t::sections::SENSORS == section)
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
	if (name == room_t::variables::AUTOMATIC_TEMPERATURE)
	{
		return set_automatic_temperature(value);
	}
	else if (name == room_t::variables::POWER_RELAY_MODE)
	{
		return set_power_relay_mode(value);
	}
	else if (name == room_t::variables::MAX_HEATERS)
	{
		return set_max_heaters(value);
	}
	else if (name == room_t::variables::LIGHTS_12_MODE)
	{
		return set_lights_12_mode(value);
	}
	else if (name == room_t::variables::LIGHTS_23_MODE)
	{
		return set_lights_23_mode(value);
	}
	else if (name == room_t::variables::LIGHTS_34_MODE)
	{
		return set_lights_34_mode(value);
	}
	else if (name == room_t::variables::LIGHTS_TIMEOUT)
	{
		return set_lights_timeout(value);
	}
	else if (name == room_t::variables::MAX_LIGHTS)
	{
		return set_max_lights(value);
	}
	else if (name == room_t::variables::HEATING_MODE)
	{
		return set_heating_mode(value);
	}
	else if (name == room_t::variables::RS_NAME)
	{
		set_RS_name(value);
	}
	else if (name == room_t::variables::RS_STATE)
	{
		return set_RS_state(value);
	}
	else if (name == room_t::variables::RS_TIMER_ENABLED)
	{
		return set_RS_timer_enabled(value);
	}
	else if (name == room_t::variables::RS_TIMER_HOUR_ON)
	{
		return set_RS_timer_hour_on(value);
	}
	else if (name == room_t::variables::RS_TIMER_HOUR_OFF)
	{
		return set_RS_timer_hour_off(value);
	}
	else if (name == room_t::variables::POWER_OVERRIDEN)
	{
		return set_power_overriden(value);
	}
	else if (name == room_t::variables::S_CONNECTION_CHANGE_DELAY)
	{
		return set_S_connection_change_delay(value);
	}
	else
	{
		for (uint8_t light = 0; light < MAX_LIGHTS; ++light)
		{
			if (std::string(room_t::variables::BUTTON_MODE_BUTTON) + char(CHAR_1 + light) + room_t::variables::BUTTON_MODE_MODE == name)
			{
				return set_button_mode(light, value);
			}
			if (std::string(room_t::variables::LIGHT_STATE_LIGHT) + char(CHAR_1 + light) + room_t::variables::LIGHT_STATE_STATE == name)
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
	const auto temperature = ROBO_std::stof_optional(value, ROOM_settings::automatic_temperature_t::MINIMAL, ROOM_settings::automatic_temperature_t::MAXIMAL);
	if (!temperature)
	{
		return false;
	}
	_settings.set_automatic_temperature(*temperature);
	print_parameter(room_t::titles::NVRAM::AUTOMATIC_TEMPERATURE, _settings.automatic_temperature());
	return true;
}

bool ROOM_CLI::set_power_relay_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, ROOM_settings::power_relay_t::MAX_MODE);
	if (!mode)
	{
		return false;
	}
	_settings.set_power_relay_mode(static_cast<uint8_t>(*mode));
	print_parameter(room_t::titles::NVRAM::POWER_RELAY_MODE, _settings.power_relay_mode());
	return true;
}

bool ROOM_CLI::set_max_heaters(const std::string& value)
{
	const auto heaters = ROBO_std::stoi_optional(value, 0, MAX_HEATERS);
	if (!heaters)
	{
		return false;
	}
	_settings.set_max_heaters(static_cast<uint8_t>(*heaters));
	print_parameter(room_t::titles::NVRAM::MAX_HEATERS, _settings.max_heaters());
	return true;
}

bool ROOM_CLI::set_heating_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, ROOM_settings::heating_modes_t::OFF, ROOM_settings::heating_modes_t::AUTOMATIC);
	if (!mode)
	{
		return false;
	}
	_settings.set_heating_mode(static_cast<uint8_t>(*mode));
	print_parameter(room_t::titles::NVRAM::HEATING_MODE, _settings.heating_mode());
	return true;
}

void ROOM_CLI::set_RS_name(const std::string& value)
{
	_settings.set_RS_name(value);
	print_parameter(room_t::titles::NVRAM::RS_NAME, _settings.RS_name());
}

bool ROOM_CLI::set_RS_state(const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, ROBO_settings::TOGGLE);
	if (!state)
	{
		return false;
	}
	_settings.set_RS_state(*state);
	print_parameter(room_t::titles::NVRAM::RS_STATE, _settings.RS_state());
	return true;
}

bool ROOM_CLI::set_RS_timer_enabled(const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, ROBO_settings::TOGGLE);
	if (!state)
	{
		return false;
	}
	_settings.set_RS_timer_enabled(*state);
	print_parameter(room_t::titles::NVRAM::RS_TIMER_ENABLED, _settings.RS_timer_enabled());
	return true;
}

bool ROOM_CLI::set_RS_timer_hour_on(const std::string& value)
{
	const auto hour = ROBO_std::stoi_optional(value, 0, ROOM_settings::RS_TIMER_MAX_HOUR);
	if (!hour)
	{
		return false;
	}
	_settings.set_RS_timer_hour_on(static_cast<uint8_t>(*hour));
	print_parameter(room_t::titles::NVRAM::RS_TIMER_HOUR_ON, _settings.RS_timer_hour_on());
	return true;
}

bool ROOM_CLI::set_RS_timer_hour_off(const std::string& value)
{
	const auto hour = ROBO_std::stoi_optional(value, 0, ROOM_settings::RS_TIMER_MAX_HOUR);
	if (!hour)
	{
		return false;
	}
	_settings.set_RS_timer_hour_off(static_cast<uint8_t>(*hour));
	print_parameter(room_t::titles::NVRAM::RS_TIMER_HOUR_OFF, _settings.RS_timer_hour_off());
	return true;
}

bool ROOM_CLI::set_lights_12_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, 255);
	if (!mode)
	{
		return false;
	}
	_settings.set_lights_12_mode(static_cast<uint8_t>(*mode));
	print_parameter(room_t::titles::NVRAM::LIGHTS_12_MODE, _settings.lights_12_mode());
	return true;
}

bool ROOM_CLI::set_lights_23_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, 255);
	if (!mode)
	{
		return false;
	}
	_settings.set_lights_23_mode(static_cast<uint8_t>(*mode));
	print_parameter(room_t::titles::NVRAM::LIGHTS_23_MODE, _settings.lights_23_mode());
	return true;
}

bool ROOM_CLI::set_lights_34_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, 255);
	if (!mode)
	{
		return false;
	}
	_settings.set_lights_34_mode(static_cast<uint8_t>(*mode));
	print_parameter(room_t::titles::NVRAM::LIGHTS_34_MODE, _settings.lights_34_mode());
	return true;
}

bool ROOM_CLI::set_lights_timeout(const std::string& value)
{
	const auto timeout = ROBO_std::stoi_optional(value, ROOM_settings::MIN_LIGHTS_TIMEOUT, ROOM_settings::MAX_LIGHTS_TIMEOUT);
	if (!timeout)
	{
		return false;
	}
	_settings.set_lights_timeout(*timeout);
	print_parameter(room_t::titles::NVRAM::LIGHTS_TIMEOUT, _settings.lights_timeout());
	return true;
}

bool ROOM_CLI::set_max_lights(const std::string& value)
{
	const auto lights = ROBO_std::stoi_optional(value, 0, MAX_LIGHTS);
	if (!lights)
	{
		return false;
	}
	_settings.set_max_lights(static_cast<uint8_t>(*lights));
	print_parameter(room_t::titles::NVRAM::MAX_LIGHTS, _settings.max_lights());
	return true;
}

bool ROOM_CLI::set_button_mode(const uint8_t button, const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, ROOM_settings::button_modes_t::LOW, ROOM_settings::button_modes_t::CHANGE);
	if (!mode)
	{
		return false;
	}
	_settings.set_button_mode(button, static_cast<uint8_t>(*mode));
	print_parameter((std::string() + room_t::titles::NVRAM::BUTTON_MODE_BUTTON + char(CHAR_1 + button) + room_t::titles::NVRAM::BUTTON_MODE_MODE), _settings.button_mode(button));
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
	_settings.set_light_state(light, *state);
	print_parameter((std::string() + room_t::titles::NVRAM::LIGHT_STATE_LIGHT + char(CHAR_1 + light) + room_t::titles::NVRAM::LIGHT_STATE_STATE), _settings.light_state(light));
	return true;
}

bool ROOM_CLI::set_power_overriden(const std::string& value)
{
	const auto overriden = ROBO_std::stoi_optional(value, 0, 1);
	if (!overriden)
	{
		return false;
	}
	_room.set_S_connection_overriden(*overriden == 1);
	print_parameter(room_t::titles::power::OVERRIDEN, _room.S_connection_overriden());
	return true;
}

bool ROOM_CLI::set_S_connection_change_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, ROOM_settings::MINIMAL_S_CONNECTION_CHANGE_DELAY, ROOM_settings::MAXIMAL_S_CONNECTION_CHANGE_DELAY);
	if (!delay)
	{
		return false;
	}
	_settings.set_S_connection_change_delay(static_cast<uint8_t>(*delay));
	print_parameter(room_t::titles::NVRAM::S_CONNECTION_CHANGE_DELAY, _settings.S_connection_change_delay());
	return true;
}

void ROOM_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(DEVICE_NAME);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(FIRMWARE_VERSION);
}
