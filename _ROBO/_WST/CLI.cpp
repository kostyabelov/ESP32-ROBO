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
		struct TITLES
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
	print_parameter(CLI::WST::TITLES::NVRAM::UPDATE_INTERVAL, settings_.update_interval(), true);
}

void WST_CLI::sh_sensors()
{
	print_section(CLI::WST::SECTIONS::SENSORS);
	print_parameter(CLI::WST::TITLES::SENSORS::TEMPERATURE, WST_.SHT30().temperature(), true);
	print_parameter(CLI::WST::TITLES::SENSORS::HUMIDITY, WST_.SHT30().humidity(), true);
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
	settings_.set_update_interval(static_cast<uint16_t>(*seconds));
	print_parameter(CLI::WST::TITLES::NVRAM::UPDATE_INTERVAL, settings_.update_interval());
	WST_.SHT30().set_interval_seconds(settings_.update_interval());
	return true;
}


void WST_CLI::welcome_2()
{
	CLI_device_.print("Device name: ");
	CLI_device_.println(DEVICE_NAME);
	CLI_device_.print("Firmware version: ");
	CLI_device_.println(FIRMWARE_VERSION);
}
