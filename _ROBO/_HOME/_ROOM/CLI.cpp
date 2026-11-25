#include "CLI.h"

void ROOM_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	print_parameter(__ROOM::titles::NVRAM::MQTT_control_unit, _settings.MQTT_control_unit(), true);
	print_parameter(__ROOM::titles::NVRAM::automatic_temperature, _settings.automatic_temperature(), true);
	print_parameter(__ROOM::titles::NVRAM::power_relay_mode, _settings.power_relay_mode(), true);
	print_parameter(__ROOM::titles::NVRAM::max_heaters, _settings.max_heaters(), true);
	print_parameter(__ROOM::titles::NVRAM::heating_mode, _settings.heating_mode(), true);
	print_parameter(__ROOM::titles::NVRAM::heating_state, _room.heating_state(), true);
	print_parameter(__ROOM::titles::NVRAM::RS_enabled, _settings.RS_enabled(), true);
	print_parameter(__ROOM::titles::NVRAM::RS_name, _settings.RS_name(), true);
	print_parameter(__ROOM::titles::NVRAM::RS_state, _settings.RS_state(), true);
	print_parameter(__ROOM::titles::NVRAM::RS_timer_enabled, _settings.RS_timer_enabled(), true);
	print_parameter(__ROOM::titles::NVRAM::RS_timer_hour_on, _settings.RS_timer_hour_on(), true);
	print_parameter(__ROOM::titles::NVRAM::RS_timer_hour_off, _settings.RS_timer_hour_off(), true);
	print_parameter(__ROOM::titles::NVRAM::lights_12_mode, _settings.lights_12_mode(), true);
	print_parameter(__ROOM::titles::NVRAM::lights_23_mode, _settings.lights_23_mode(), true);
	print_parameter(__ROOM::titles::NVRAM::lights_34_mode, _settings.lights_34_mode(), true);
	for (uint8_t i = 0; i < __max_lights; ++i)
	{
		print_parameter((std::string() + __ROOM::titles::NVRAM::button_mode_button + char(__char_1 + i) + __ROOM::titles::NVRAM::button_mode_mode).c_str(), _settings.button_mode(i), true);
	}
	print_parameter(__ROOM::titles::NVRAM::lights_timeout, _settings.lights_timeout(), true);
	print_parameter(__ROOM::titles::NVRAM::max_lights, _settings.max_lights(), true);
	for (uint8_t i = 0; i < __max_lights; ++i)
	{
		print_parameter((std::string() + __ROOM::titles::NVRAM::light_state_light + char(__char_1 + i) + __ROOM::titles::NVRAM::light_state_state).c_str(), _settings.light_state(i), true);
	}
	print_parameter(__ROOM::titles::NVRAM::S_connection_change_delay, _settings.S_connection_change_delay(), true);
}

void ROOM_CLI::sh_power()
{
	print_section(__ROOM::sections::power);
	print_parameter(__ROOM::titles::power::source, static_cast<int>(_room.S_connection()), true);
	print_parameter(__ROOM::titles::power::overriden, _room.S_connection_overriden(), true);
}

void ROOM_CLI::sh_sensors()
{
	print_section(__ROOM::sections::sensors);
	print_parameter(__ROOM::titles::sensors::temperature, _room.AHT21().temperature(), true);
	print_parameter(__ROOM::titles::sensors::humidity, _room.AHT21().humidity(), true);
	print_parameter(__ROOM::titles::sensors::pressure, _room.BMP280().pressure_mmHg(), true);
}

bool ROOM_CLI::sh_section(const std::string& section)
{
	if (HOME_CLI::sh_section(section))
	{
		return true;
	}
	if (__ROOM::sections::power == section)
	{
		sh_power();
	}
	else if (__ROOM::sections::sensors == section)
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
	if (name == __ROOM::variables::MQTT_control_unit)
	{
		set_MQTT_control_unit(value);
	}
	else if (name == __ROOM::variables::automatic_temperature)
	{
		return set_automatic_temperature(value);
	}
	else if (name == __ROOM::variables::power_relay_mode)
	{
		return set_power_relay_mode(value);
	}
	else if (name == __ROOM::variables::max_heaters)
	{
		return set_max_heaters(value);
	}
	else if (name == __ROOM::variables::lights_12_mode)
	{
		return set_lights_12_mode(value);
	}
	else if (name == __ROOM::variables::lights_23_mode)
	{
		return set_lights_23_mode(value);
	}
	else if (name == __ROOM::variables::lights_34_mode)
	{
		return set_lights_34_mode(value);
	}
	else if (name == __ROOM::variables::lights_timeout)
	{
		return set_lights_timeout(value);
	}
	else if (name == __ROOM::variables::max_lights)
	{
		return set_max_lights(value);
	}
	else if (name == __ROOM::variables::heating_mode)
	{
		return set_heating_mode(value);
	}
	else if (name == __ROOM::variables::RS_name)
	{
		set_RS_name(value);
	}
	else if (name == __ROOM::variables::RS_state)
	{
		return set_RS_state(value);
	}
	else if (name == __ROOM::variables::RS_timer_enabled)
	{
		return set_RS_timer_enabled(value);
	}
	else if (name == __ROOM::variables::RS_timer_hour_on)
	{
		return set_RS_timer_hour_on(value);
	}
	else if (name == __ROOM::variables::RS_timer_hour_off)
	{
		return set_RS_timer_hour_off(value);
	}
	else if (name == __ROOM::variables::power_overriden)
	{
		return set_power_overriden(value);
	}
	else if (name == __ROOM::variables::S_connection_change_delay)
	{
		return set_S_connection_change_delay(value);
	}
	else
	{
		for (uint8_t light = 0; light < __max_lights; ++light)
		{
			if (std::string(__ROOM::variables::button_mode_button) + char(__char_1 + light) + __ROOM::variables::button_mode_mode == name)
			{
				return set_button_mode(light, value);
			}
			if (std::string(__ROOM::variables::light_state_light) + char(__char_1 + light) + __ROOM::variables::light_state_state == name)
			{
				return set_light_state(light, value);
			}
		}
		return false;
	}
	return true;
}

void ROOM_CLI::set_MQTT_control_unit(const std::string& value)
{
	_settings.set_MQTT_control_unit(value.c_str());
	print_parameter(__ROOM::titles::NVRAM::MQTT_control_unit, _settings.MQTT_control_unit());
}

bool ROOM_CLI::set_automatic_temperature(const std::string& value)
{
	const auto temperature = ROBO_std::stof_optional(value, ROOM_settings::__automatic_temperature::minimal, ROOM_settings::__automatic_temperature::maximal);
	if (!temperature)
	{
		return false;
	}
	_settings.set_automatic_temperature(*temperature);
	print_parameter(__ROOM::titles::NVRAM::automatic_temperature, _settings.automatic_temperature());
	return true;
}

bool ROOM_CLI::set_power_relay_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, 0, ROOM_settings::__power_relay::max_mode);
	if (!mode)
	{
		return false;
	}
	_settings.set_power_relay_mode(static_cast<uint8_t>(*mode));
	print_parameter(__ROOM::titles::NVRAM::power_relay_mode, _settings.power_relay_mode());
	return true;
}

bool ROOM_CLI::set_max_heaters(const std::string& value)
{
	const auto heaters = ROBO_std::stoi_optional(value, 0, __max_heaters);
	if (!heaters)
	{
		return false;
	}
	_settings.set_max_heaters(static_cast<uint8_t>(*heaters));
	print_parameter(__ROOM::titles::NVRAM::max_heaters, _settings.max_heaters());
	return true;
}

bool ROOM_CLI::set_heating_mode(const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, ROOM_settings::__heating_modes::off, ROOM_settings::__heating_modes::automatic);
	if (!mode)
	{
		return false;
	}
	_settings.set_heating_mode(static_cast<uint8_t>(*mode));
	print_parameter(__ROOM::titles::NVRAM::heating_mode, _settings.heating_mode());
	return true;
}

void ROOM_CLI::set_RS_name(const std::string& value)
{
	_settings.set_RS_name(value.c_str());
	print_parameter(__ROOM::titles::NVRAM::RS_name, _settings.RS_name());
}

bool ROOM_CLI::set_RS_state(const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, 2);
	if (!state)
	{
		return false;
	}
	_settings.set_RS_state(static_cast<uint8_t>(*state));
	print_parameter(__ROOM::titles::NVRAM::RS_state, _settings.RS_state());
	return true;
}

bool ROOM_CLI::set_RS_timer_enabled(const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, 2);
	if (!state)
	{
		return false;
	}
	_settings.set_RS_timer_enabled(static_cast<uint8_t>(*state));
	print_parameter(__ROOM::titles::NVRAM::RS_timer_enabled, _settings.RS_timer_enabled());
	return true;
}

bool ROOM_CLI::set_RS_timer_hour_on(const std::string& value)
{
	const auto hour = ROBO_std::stoi_optional(value, 0, ROOM_settings::__RS_timer_max_hour);
	if (!hour)
	{
		return false;
	}
	_settings.set_RS_timer_hour_on(static_cast<uint8_t>(*hour));
	print_parameter(__ROOM::titles::NVRAM::RS_timer_hour_on, _settings.RS_timer_hour_on());
	return true;
}

bool ROOM_CLI::set_RS_timer_hour_off(const std::string& value)
{
	const auto hour = ROBO_std::stoi_optional(value, 0, ROOM_settings::__RS_timer_max_hour);
	if (!hour)
	{
		return false;
	}
	_settings.set_RS_timer_hour_off(static_cast<uint8_t>(*hour));
	print_parameter(__ROOM::titles::NVRAM::RS_timer_hour_off, _settings.RS_timer_hour_off());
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
	print_parameter(__ROOM::titles::NVRAM::lights_12_mode, _settings.lights_12_mode());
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
	print_parameter(__ROOM::titles::NVRAM::lights_23_mode, _settings.lights_23_mode());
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
	print_parameter(__ROOM::titles::NVRAM::lights_34_mode, _settings.lights_34_mode());
	return true;
}

bool ROOM_CLI::set_lights_timeout(const std::string& value)
{
	const auto timeout = ROBO_std::stoi_optional(value, ROOM_settings::__min_lights_timeout, ROOM_settings::__max_lights_timeout);
	if (!timeout)
	{
		return false;
	}
	_settings.set_lights_timeout(*timeout);
	print_parameter(__ROOM::titles::NVRAM::lights_timeout, _settings.lights_timeout());
	return true;
}

bool ROOM_CLI::set_max_lights(const std::string& value)
{
	const auto lights = ROBO_std::stoi_optional(value, 0, __max_lights);
	if (!lights)
	{
		return false;
	}
	_settings.set_max_lights(static_cast<uint8_t>(*lights));
	print_parameter(__ROOM::titles::NVRAM::max_lights, _settings.max_lights());
	return true;
}

bool ROOM_CLI::set_button_mode(const uint8_t button, const std::string& value)
{
	const auto mode = ROBO_std::stoi_optional(value, ROOM_settings::__button_modes::LOW, ROOM_settings::__button_modes::CHANGE);
	if (!mode)
	{
		return false;
	}
	_settings.set_button_mode(button, static_cast<uint8_t>(*mode));
	print_parameter((std::string() + __ROOM::titles::NVRAM::button_mode_button + char(__char_1 + button) + __ROOM::titles::NVRAM::button_mode_mode).c_str(), _settings.button_mode(button));
	message_need_to_restart();
	return true;
}

bool ROOM_CLI::set_light_state(const uint8_t light, const std::string& value)
{
	const auto state = ROBO_std::stoi_optional(value, 0, 2);
	if (!state)
	{
		return false;
	}
	_settings.set_light_state(light, static_cast<uint8_t>(*state));
	print_parameter((std::string() + __ROOM::titles::NVRAM::light_state_light + char(__char_1 + light) + __ROOM::titles::NVRAM::light_state_state).c_str(), _settings.light_state(light));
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
	print_parameter(__ROOM::titles::power::overriden, _room.S_connection_overriden());
	return true;
}

bool ROOM_CLI::set_S_connection_change_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, ROOM_settings::__minimal_S_connection_change_delay, ROOM_settings::__maximal_S_connection_change_delay);
	if (!delay)
	{
		return false;
	}
	_settings.set_S_connection_change_delay(static_cast<uint8_t>(*delay));
	print_parameter(__ROOM::titles::NVRAM::S_connection_change_delay, _settings.S_connection_change_delay());
	return true;
}

void ROOM_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(__device_name);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(__firmware_version);
}
