#include "CLI.h"

#include <format>
#include "globals.h"

ROBO_flag CONTROL_CLI::__actions::beeper_test;

void CONTROL_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	for (int channel = 0; channel < CONTROL_settings::__V::CHANNELS; ++channel)
	{
		print_parameter(std::format("{} {}", __CONTROL::titles::NVRAM::V_CALIBRATION, channel), _settings.V_calibration(channel), true);
	}
	print_parameter(__CONTROL::titles::NVRAM::BEEPER_FREQUENCY, _settings.beeper_frequency(), true);
	print_parameter(__CONTROL::titles::NVRAM::BEEPER_DISABLED, _settings.beeper_disabled(), true);
	for (int index = 0; index < CONTROL_settings::__SMS::PHONES; ++index)
	{
		print_parameter(std::format("{} {}", __CONTROL::titles::NVRAM::SMS_PHONE, index), _settings.SMS_phone(index), true);
	}
	print_parameter(__CONTROL::titles::NVRAM::SMS_DELAY, _settings.SMS_delay(), true);
}

void CONTROL_CLI::sh_GSM()
{
	print_section(__CONTROL::sections::GSM);
	const bool connected = _control.SIM800L().connected();
	print_parameter(__CONTROL::titles::GSM::STATUS, connected ? __values::CONNECTED : __values::NOT_CONNECTED, true);
	if (connected)
	{
		print_parameter(__CONTROL::titles::GSM::RSSI, _control.SIM800L().get_RSSI_dBm(), true);
		print_parameter(__CONTROL::titles::GSM::OPERATOR_NAME, _control.SIM800L().get_operator().empty() ? __values::NO_DATA : _control.SIM800L().get_operator(), true);
		print_parameter(__CONTROL::titles::GSM::IMEI, _control.SIM800L().get_IMEI().empty() ? __values::NO_DATA : _control.SIM800L().get_IMEI(), true);
	}
}

void CONTROL_CLI::sh_frequency()
{
	using channels = CONTROL::__ADC_channels;
	using titles = __CONTROL::titles::frequency;
	print_section(__CONTROL::sections::FREQUENCY);
	print_parameter(titles::L1, _control.frequency(channels::L1), true);
	print_parameter(titles::L2, _control.frequency(channels::L2), true);
	print_parameter(titles::L3, _control.frequency(channels::L3), true);
	print_parameter(titles::S1, _control.frequency(channels::S1), true);
	print_parameter(titles::S2, _control.frequency(channels::S2), true);
	print_parameter(titles::S3, _control.frequency(channels::S3), true);
	print_parameter(titles::G, _control.frequency(channels::G), true);
	print_parameter(titles::A, _control.frequency(channels::A), true);
}

void CONTROL_CLI::sh_sections_override()
{
	HOME_CLI::sh_sections_override();
	sh_GSM();
	sh_frequency();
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
		return true;
	}
	if (section == __CONTROL::sections::FREQUENCY)
	{
		sh_frequency();
		return true;
	}
	return false;
}

bool CONTROL_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (HOME_CLI::set_parameter(name, value))
	{
		return true;
	}
	for (int channel = 0; channel < CONTROL_settings::__V::CHANNELS; ++channel)
	{
		if (std::format("{}{}", __CONTROL::variables::V_CALIBRATION, channel) == name)
		{
			return set_V_calibration(channel, value);
		}
	}
	if (__CONTROL::variables::BEEPER_FREQUENCY == name)
	{
		return set_beeper_frequency(value);
	}
	if (__CONTROL::variables::BEEPER_DISABLED == name)
	{
		return set_beeper_disabled(value);
	}
	for (int index = 0; index < CONTROL_settings::__SMS::PHONES; ++index)
	{
		if (std::format("{}{}", __CONTROL::variables::SMS_PHONE, index) == name)
		{
			return set_SMS_phone(index, value);
		}
	}
	if (__CONTROL::variables::SMS_DELAY == name)
	{
		return set_SMS_delay(value);
	}
	return false;
}

bool CONTROL_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	if (__CONTROL::commands::GSM_RESET == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			_control.SIM800L().reset();
			return true;
		}
	}
	else if (__CONTROL::commands::V_CALIBRATE == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			bool all_valid = true;
			for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
			{
				if (0 == _control.amplitude(channel))
				{
					all_valid = false;
					break;
				}
			}
			if (all_valid)
			{
				for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
				{
					_settings.set_V_calibration(channel, _control.amplitude(channel));
				}
				message(__CONTROL::messages::V_CALIBRATION_SAVED);
			}
			else
			{
				message(__CONTROL::messages::V_CALIBRATION_FAILED);
			}
			return true;
		}
	}
	else if (__CONTROL::commands::BEEPER_TEST == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			__actions::beeper_test.set();
			return true;
		}
	}
	else if (__CONTROL::commands::SMS_TEST == command)
	{
		const auto quantity = _CLI_device._command_line.tokens_quantity();
		if (quantity == 1)
		{
			sh_SMS_test();
			return true;
		}
		if (quantity == 2)
		{
			return SMS_test(token_1);
		}
	}
	return false;
}

bool CONTROL_CLI::set_V_calibration(const int channel, const std::string& value)
{
	const auto calibration = ROBO_std::stoi_optional(value, 0, CONTROL_settings::__V::MAX_VALUE);
	if (!calibration)
	{
		return false;
	}
	_settings.set_V_calibration(channel, static_cast<uint16_t>(*calibration));
	print_parameter(std::format("{} {}", __CONTROL::titles::NVRAM::V_CALIBRATION, channel), _settings.V_calibration(channel));
	return true;
}

bool CONTROL_CLI::set_beeper_frequency(const std::string& value)
{
	const auto frequency = ROBO_std::stoi_optional(value, 0, CONTROL_settings::__beeper_frequency::MAXIMAL);
	if (!frequency || (*frequency != 0 && *frequency < CONTROL_settings::__beeper_frequency::MINIMAL))
	{
		return false;
	}
	_settings.set_beeper_frequency(static_cast<uint32_t>(*frequency));
	print_parameter(__CONTROL::titles::NVRAM::BEEPER_FREQUENCY, _settings.beeper_frequency());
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
	print_parameter(__CONTROL::titles::NVRAM::BEEPER_DISABLED, _settings.beeper_disabled());
	return true;
}

bool CONTROL_CLI::set_SMS_phone(const int index, const std::string& value)
{
	if (!_settings.set_SMS_phone(index, value == "-" ? std::string{} : value))
	{
		return false;
	}
	print_parameter(std::format("{} {}", __CONTROL::titles::NVRAM::SMS_PHONE, index), _settings.SMS_phone(index));
	return true;
}

bool CONTROL_CLI::set_SMS_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, 0, CONTROL_settings::__SMS::DELAY_MAXIMAL);
	if (!delay)
	{
		return false;
	}
	_settings.set_SMS_delay(static_cast<uint16_t>(*delay));
	print_parameter(__CONTROL::titles::NVRAM::SMS_DELAY, _settings.SMS_delay());
	return true;
}

bool CONTROL_CLI::SMS_test(const std::string& value)
{
	const auto index = ROBO_std::stoi_optional(value, 0, CONTROL_settings::__SMS::PHONES - 1);
	if (!index)
	{
		return false;
	}
	if (_command_SMS_test.busy())
	{
		message("SMS test busy");
		return true;
	}
	const std::string phone = _settings.SMS_phone(*index);
	if (phone.empty())
	{
		message("SMS phone not set");
		return true;
	}
	if (_control.SIM800L().push_SMS(_command_SMS_test, phone, "TEST"))
	{
		message("SMS queued");
	}
	else
	{
		message("SMS rejected");
	}
	return true;
}

void CONTROL_CLI::sh_SMS_test()
{
	using states = ROBO_SIM800L::__command::__states;
	switch (_command_SMS_test.get_state())
	{
		case states::NONE:
			message("SMS: NONE");
			break;
		case states::QUEUED:
			message("SMS: QUEUED");
			break;
		case states::EXECUTING:
			message("SMS: EXECUTING");
			break;
		case states::PROMPT:
			message("SMS: PROMPT");
			break;
		case states::OK:
			message("SMS: OK");
			break;
		case states::ERROR:
			message("SMS: ERROR");
			break;
		case states::TIMEOUT:
			message("SMS: TIMEOUT");
			break;
	}
	if (!_command_SMS_test.busy())
	{
		while (auto response = _command_SMS_test.get_response())
		{
			message(*response);
		}
	}
}

void CONTROL_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(DEVICE_NAME);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(FIRMWARE_VERSION);
}
