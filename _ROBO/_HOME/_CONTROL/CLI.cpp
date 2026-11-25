#include "CLI.h"

#include <format>
#include "globals.h"

ROBO_flag CONTROL_CLI::__actions::beeper_test;

void CONTROL_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	for (int channel = 0; channel < CONTROL_settings::__V::channels; ++channel)
	{
		print_parameter(std::format("{} {}", __CONTROL::titles::NVRAM::V_calibration, channel), _settings.V_calibration(channel), true);
	}
	print_parameter(__CONTROL::titles::NVRAM::beeper_frequency, _settings.beeper_frequency(), true);
	print_parameter(__CONTROL::titles::NVRAM::beeper_disabled, _settings.beeper_disabled(), true);
}

void CONTROL_CLI::sh_GSM()
{
	print_section(__CONTROL::sections::GSM);
	bool connected = _control.SIM800L().connected();
	print_parameter(__CONTROL::titles::GSM::status, connected ? __values::connected : __values::not_connected, true);
	if (connected)
	{
		print_parameter(__CONTROL::titles::GSM::RSSI, _control.SIM800L().get_RSSI_dBm(), true);
		print_parameter(__CONTROL::titles::GSM::operator_, _control.SIM800L().get_operator().length() == 0 ? __values::no_data : _control.SIM800L().get_operator(), true);
		print_parameter(__CONTROL::titles::GSM::IMEI, _control.SIM800L().get_IMEI().length() == 0 ? __values::no_data : _control.SIM800L().get_IMEI(), true);
	}
}

void CONTROL_CLI::sh_sections_override()
{
	HOME_CLI::sh_sections_override();
	sh_GSM();
}

bool CONTROL_CLI::sh_section(const std::string& section)
{
	if (HOME_CLI::sh_section(section))
	{
		return true;
	}
	if (section == __CONTROL::sections::GSM)
	{
		sh_GSM();
	}
	else
	{
		return false;
	}
	return true;
}

bool CONTROL_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (HOME_CLI::set_parameter(name, value))
	{
		return true;
	}
	for (int channel = 0; channel < CONTROL_settings::__V::channels; ++channel)
	{
		if (std::format("{}{}", __CONTROL::variables::V_calibration, channel) == name)
		{
			return set_V_calibration(channel, value);
			return true;
		}
	}
	if (__CONTROL::variables::beeper_frequency == name)
	{
		return set_beeper_frequency(value);
	}
	else if (__CONTROL::variables::beeper_disabled == name)
	{
		return set_beeper_disabled(value);
	}
	else
	{
		return false;
	}
	return true;
}

bool CONTROL_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	if (__CONTROL::commands::GSM_reset == command)
	{
		if (token_1.length() == 0 && token_2.length() == 0)
		{
			_control.SIM800L().reset();
			return true;
		}
	}
	else if (__CONTROL::commands::V_calibrate == command)
	{
		if (token_1.length() == 0 && token_2.length() == 0)
		{
			bool all_valid = true;
			for (int channel = 0; channel < CONTROL_voltage_measure::__channels; ++channel)
			{
				if (0 == _control.amplitude(channel))
				{
					all_valid = false;
					break;
				}
			}
			if (all_valid)
			{
				for (int channel = 0; channel < CONTROL_voltage_measure::__channels; ++channel)
				{
					_settings.set_V_calibration(channel, _control.amplitude(channel));
				}
				message(__CONTROL::messages::V_calibration_saved);
			}
			else
			{
				message(__CONTROL::messages::V_calibration_failed);
			}
			return true;
		}
	}
	else if (__CONTROL::commands::beeper_test == command)
	{
		if (token_1.length() == 0 && token_2.length() == 0)
		{
			__actions::beeper_test.set();
			return true;
		}
	}
	return false;
}

bool CONTROL_CLI::set_V_calibration(int channel, const std::string& value)
{
	const auto calibration = ROBO_std::stoi_optional(value, 0, CONTROL_settings::__V::max_value);
	if (!calibration)
	{
		return false;
	}
	_settings.set_V_calibration(channel, static_cast<uint16_t>(*calibration));
	print_parameter(std::format("{} {}", __CONTROL::titles::NVRAM::V_calibration, channel + 1), _settings.V_calibration(channel));
	return true;
}

bool CONTROL_CLI::set_beeper_frequency(const std::string& value)
{
	const auto frequency = ROBO_std::stoi_optional(value, 0, CONTROL_settings::__beeper_frequency::maximal);
	if (!frequency || (*frequency != 0 && *frequency < CONTROL_settings::__beeper_frequency::minimal))
	{
		return false;
	}
	_settings.set_beeper_frequency(static_cast<uint32_t>(*frequency));
	print_parameter(__CONTROL::titles::NVRAM::beeper_frequency, _settings.beeper_frequency());
	return true;
}

bool CONTROL_CLI::set_beeper_disabled(const std::string& value)
{
	const auto disabled = ROBO_std::stoi_optional(value, 0, 1);
	if (!disabled)
	{
		return false;
	}
	_settings.set_beeper_disabled(*disabled == 1);
	print_parameter(__CONTROL::titles::NVRAM::beeper_disabled, _settings.beeper_disabled());
	return true;
}

void CONTROL_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(__device_name);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(__firmware_version);
}
