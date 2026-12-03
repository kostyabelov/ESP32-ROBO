#include "CLI.h"
#include "_ROBO/std.h"

namespace CLI
{
	struct WST
	{
		struct SECTIONS
		{
			static constexpr auto SENSORS = "SENSORS";
		};
		struct VARIABLES
		{
			static constexpr auto UPDATE_INTERVAL = "UPDATEINTERVAL";
		};
		struct titles
		{
			struct NVRAM
			{
				static constexpr auto UPDATE_INTERVAL = "Update interval (s)";
			};
			struct SENSORS
			{
				static constexpr auto TEMPERATURE = "Temperature (C)";
				static constexpr auto HUMIDITY = "Humidity (%)";
			};
		};
	};
}

void WST_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(CLI::WST::titles::NVRAM::UPDATE_INTERVAL, _settings.update_interval(), true);
}

void WST_CLI::sh_sensors()
{
	print_section(CLI::WST::SECTIONS::SENSORS);
	print_parameter(CLI::WST::titles::SENSORS::TEMPERATURE, _WST.SHT30().temperature(), true);
	print_parameter(CLI::WST::titles::SENSORS::HUMIDITY, _WST.SHT30().humidity(), true);
}

bool WST_CLI::sh_section(const std::string& name)
{
	if (ROBO_CLI::sh_section(name))
	{
		return true;
	}
	if (CLI::WST::SECTIONS::SENSORS == name)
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
	if (CLI::WST::VARIABLES::UPDATE_INTERVAL == name)
	{
		return set_update_interval(value);
	}
	return false;
}

bool WST_CLI::set_update_interval(const std::string& value)
{
	const auto seconds = ROBO_std::stoi_optional(value, WST_settings::UPDATE_INTERVAL::MINIMAL, WST_settings::UPDATE_INTERVAL::MAXIMAL);
	if (!seconds)
	{
		return false;
	}
	_settings.set_update_interval(static_cast<uint16_t>(*seconds));
	print_parameter(CLI::WST::titles::NVRAM::UPDATE_INTERVAL, _settings.update_interval());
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
