#include "CLI.h"
#include "_ROBO/std.h"

void WST_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(__WST::titles::NVRAM::UPDATE_INTERVAL, _settings.update_interval(), true);
}

void WST_CLI::sh_sensors()
{
	print_section(__WST::sections::SENSORS);
	print_parameter(__WST::titles::sensors::TEMPERATURE, _WST.SHT30().temperature(), true);
	print_parameter(__WST::titles::sensors::HUMIDITY, _WST.SHT30().humidity(), true);
}

bool WST_CLI::sh_section(const std::string& name)
{
	if (ROBO_CLI::sh_section(name))
	{
		return true;
	}
	if (__WST::sections::SENSORS == name)
	{
		sh_sensors();
		return true;
	}
	return false;
}

void WST_CLI::sh_sections_override()
{
	sh_sensors();
}

bool WST_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (ROBO_CLI::set_parameter(name, value))
	{
		return true;
	}
	if (__WST::variables::UPDATE_INTERVAL == name)
	{
		return set_update_interval(value);
	}
	return false;
}

bool WST_CLI::set_update_interval(const std::string& value)
{
	const auto seconds = ROBO_std::stoi_optional(value, WST_settings::__update_interval::MINIMAL, WST_settings::__update_interval::MAXIMAL);
	if (!seconds)
	{
		return false;
	}
	_settings.set_update_interval(static_cast<uint16_t>(*seconds));
	print_parameter(__WST::titles::NVRAM::UPDATE_INTERVAL, _settings.update_interval());
	_WST.SHT30().set_interval_seconds(_settings.update_interval());
	return true;
}


void WST_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(DEVICE_NAME);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(FIRMWARE_VERSION);
}
