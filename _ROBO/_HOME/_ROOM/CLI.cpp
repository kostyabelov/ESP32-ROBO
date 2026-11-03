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
		set_automatic_temperature(value);
	}
	else if (name == __ROOM::variables::power_relay_mode)
	{
		set_power_relay_mode(value);
	}
	else if (name == __ROOM::variables::max_heaters)
	{
		set_max_heaters(value);
	}
	else if (name == __ROOM::variables::lights_12_mode)
	{
		set_lights_12_mode(value);
	}
	else if (name == __ROOM::variables::lights_23_mode)
	{
		set_lights_23_mode(value);
	}
	else if (name == __ROOM::variables::lights_34_mode)
	{
		set_lights_34_mode(value);
	}
	else if (name == __ROOM::variables::lights_timeout)
	{
		set_lights_timeout(value);
	}
	else if (name == __ROOM::variables::max_lights)
	{
		set_max_lights(value);
	}
	else if (name == __ROOM::variables::heating_mode)
	{
		set_heating_mode(value);
	}
	else if (name == __ROOM::variables::RS_name)
	{
		set_RS_name(value);
	}
	else if (name == __ROOM::variables::RS_state)
	{
		set_RS_state(value);
	}
	else if (name == __ROOM::variables::RS_timer_enabled)
	{
		set_RS_timer_enabled(value);
	}
	else if (name == __ROOM::variables::RS_timer_hour_on)
	{
		set_RS_timer_hour_on(value);
	}
	else if (name == __ROOM::variables::RS_timer_hour_off)
	{
		set_RS_timer_hour_off(value);
	}
	else if (name == __ROOM::variables::power_overriden)
	{
		set_power_overriden(value);
	}
	else if (name == __ROOM::variables::S_connection_change_delay)
	{
		set_S_connection_change_delay(value);
	}
	else
	{
		for (uint8_t light = 0; light < __max_lights; ++light)
		{
			if (std::string(__ROOM::variables::button_mode_button) + char(__char_1 + light) + __ROOM::variables::button_mode_mode == name)
			{
				set_button_mode(light, value);
				message_need_to_restart();
				return true;
			}
			if (std::string(__ROOM::variables::light_state_light) + char(__char_1 + light) + __ROOM::variables::light_state_state == name)
			{
				set_light_state(light, value);
				return true;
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

void ROOM_CLI::set_automatic_temperature(const std::string& value)
{
	_settings.set_automatic_temperature(std::stod(value));
	print_parameter(__ROOM::titles::NVRAM::automatic_temperature, _settings.automatic_temperature());
}

void ROOM_CLI::set_power_relay_mode(const std::string& value)
{
	_settings.set_power_relay_mode(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::power_relay_mode, _settings.power_relay_mode());
}

void ROOM_CLI::set_max_heaters(const std::string& value)
{
	_settings.set_max_heaters(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::max_heaters, _settings.max_heaters());
}

void ROOM_CLI::set_heating_mode(const std::string& value)
{
	_settings.set_heating_mode(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::heating_mode, _settings.heating_mode());
}

void ROOM_CLI::set_RS_name(const std::string& value)
{
	_settings.set_RS_name(value.c_str());
	print_parameter(__ROOM::titles::NVRAM::RS_name, _settings.RS_name());
}

void ROOM_CLI::set_RS_state(const std::string& value)
{
	_settings.set_RS_state(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::RS_state, _settings.RS_state());
}

void ROOM_CLI::set_RS_timer_enabled(const std::string& value)
{
	_settings.set_RS_timer_enabled(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::RS_timer_enabled, _settings.RS_timer_enabled());
}

void ROOM_CLI::set_RS_timer_hour_on(const std::string& value)
{
	_settings.set_RS_timer_hour_on(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::RS_timer_hour_on, _settings.RS_timer_hour_on());
}

void ROOM_CLI::set_RS_timer_hour_off(const std::string& value)
{
	_settings.set_RS_timer_hour_off(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::RS_timer_hour_off, _settings.RS_timer_hour_off());
}

void ROOM_CLI::set_lights_12_mode(const std::string& value)
{
	_settings.set_lights_12_mode(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::lights_12_mode, _settings.lights_12_mode());
}

void ROOM_CLI::set_lights_23_mode(const std::string& value)
{
	_settings.set_lights_23_mode(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::lights_23_mode, _settings.lights_23_mode());
}

void ROOM_CLI::set_lights_34_mode(const std::string& value)
{
	_settings.set_lights_34_mode(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::lights_34_mode, _settings.lights_34_mode());
}

void ROOM_CLI::set_lights_timeout(const std::string& value)
{
	_settings.set_lights_timeout(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::lights_timeout, _settings.lights_timeout());
}

void ROOM_CLI::set_max_lights(const std::string& value)
{
	_settings.set_max_lights(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::max_lights, _settings.max_lights());
}

void ROOM_CLI::set_button_mode(const uint8_t button, const std::string& value)
{
	_settings.set_button_mode(button, std::stoi(value));
	print_parameter((std::string() + __ROOM::titles::NVRAM::button_mode_button + char(__char_1 + button) + __ROOM::titles::NVRAM::button_mode_mode).c_str(), _settings.button_mode(button));
}

void ROOM_CLI::set_light_state(const uint8_t light, const std::string& value)
{
	_settings.set_light_state(light, std::stoi(value));
	print_parameter((std::string() + __ROOM::titles::NVRAM::light_state_light + char(__char_1 + light) + __ROOM::titles::NVRAM::light_state_state).c_str(), _settings.light_state(light));
}

void ROOM_CLI::set_power_overriden(const std::string& value)
{
	_room.set_S_connection_overriden((bool)std::stoi(value));
	print_parameter(__ROOM::titles::power::overriden, _room.S_connection_overriden());
}

void ROOM_CLI::set_S_connection_change_delay(const std::string& value)
{
	_settings.set_S_connection_change_delay(std::stoi(value));
	print_parameter(__ROOM::titles::NVRAM::S_connection_change_delay, _settings.S_connection_change_delay());
}

void ROOM_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(__device_name);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(__firmware_version);
}
