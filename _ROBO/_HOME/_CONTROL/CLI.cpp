#include "CLI.h"

#include <format>
#include "globals.h"

namespace CLI
{
	struct CONTROL
	{
		struct MESSAGES
		{
			static constexpr auto V_CALIBRATION_SAVED = "V calibration saved";
			static constexpr auto V_CALIBRATION_FAILED = "V calibration failed";
		};
		struct SECTIONS
		{
			static constexpr auto GSM = "GSM";
			static constexpr auto FREQUENCY = "FREQUENCY";
		};
		struct COMMANDS
		{
			static constexpr auto GSM_RESET = "GSMRESET";
			static constexpr auto V_CALIBRATE = "VCALIBRATE";
			static constexpr auto BEEPER_TEST = "BEEPERTEST";
			static constexpr auto SMS_TEST = "SMSTEST";
		};
		struct VARIABLES
		{
			static constexpr auto V_CALIBRATION = "VCALIBRATION";
			static constexpr auto BEEPER_FREQUENCY = "BEEPERFREQUENCY";
			static constexpr auto BEEPER_DISABLED = "BEEPERDISABLED";
			static constexpr auto SMS_PHONE = "SMSPHONE";
			static constexpr auto SMS_DELAY = "SMSDELAY";
		};
		struct TITLES
		{
			struct NVRAM
			{
				static constexpr auto V_CALIBRATION = "V calibration";
				static constexpr auto BEEPER_FREQUENCY = "Beeper frequency";
				static constexpr auto BEEPER_DISABLED = "Beeper disabled";
				static constexpr auto SMS_PHONE = "SMS phone";
				static constexpr auto SMS_DELAY = "SMS delay (sec)";
			};
			struct GSM
			{
				static constexpr auto STATUS = "Status";
				static constexpr auto RSSI = "RSSI (dBm)";
				static constexpr auto OPERATOR_NAME = "Operator";
				static constexpr auto IMEI = "IMEI";
			};
			struct FREQUENCY
			{
				static constexpr auto L1 = "L1 (Hz)";
				static constexpr auto L2 = "L2 (Hz)";
				static constexpr auto L3 = "L3 (Hz)";
				static constexpr auto S1 = "S1 (Hz)";
				static constexpr auto S2 = "S2 (Hz)";
				static constexpr auto S3 = "S3 (Hz)";
				static constexpr auto G = "G (Hz)";
				static constexpr auto A = "A (Hz)";
			};
		};
	};
}

ROBO_flag CONTROL_CLI::__actions::beeper_test;

void CONTROL_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	for (int channel = 0; channel < CONTROL_settings::V::CHANNELS; ++channel)
	{
		print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::V_CALIBRATION, channel), settings_.V_calibration(channel), true);
	}
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_FREQUENCY, settings_.beeper_frequency(), true);
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_DISABLED, settings_.beeper_disabled(), true);
	for (int index = 0; index < CONTROL_settings::SMS::PHONES; ++index)
	{
		print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::SMS_PHONE, index), settings_.SMS_phone(index), true);
	}
	print_parameter(CLI::CONTROL::TITLES::NVRAM::SMS_DELAY, settings_.SMS_delay(), true);
}

void CONTROL_CLI::sh_GSM()
{
	print_section(CLI::CONTROL::SECTIONS::GSM);
	const bool connected = control_.SIM800L().connected();
	print_parameter(CLI::CONTROL::TITLES::GSM::STATUS, connected ? VALUES::CONNECTED : VALUES::NOT_CONNECTED, true);
	if (connected)
	{
		print_parameter(CLI::CONTROL::TITLES::GSM::RSSI, control_.SIM800L().get_RSSI_dBm(), true);
		print_parameter(CLI::CONTROL::TITLES::GSM::OPERATOR_NAME, control_.SIM800L().get_operator().empty() ? VALUES::NO_DATA : control_.SIM800L().get_operator(), true);
		print_parameter(CLI::CONTROL::TITLES::GSM::IMEI, control_.SIM800L().get_IMEI().empty() ? VALUES::NO_DATA : control_.SIM800L().get_IMEI(), true);
	}
}

void CONTROL_CLI::sh_frequency()
{
	using channels = CONTROL::ADC_CHANNELS;
	using titles = CLI::CONTROL::TITLES::FREQUENCY;
	print_section(CLI::CONTROL::SECTIONS::FREQUENCY);
	print_parameter(titles::L1, control_.frequency(channels::L1), true);
	print_parameter(titles::L2, control_.frequency(channels::L2), true);
	print_parameter(titles::L3, control_.frequency(channels::L3), true);
	print_parameter(titles::S1, control_.frequency(channels::S1), true);
	print_parameter(titles::S2, control_.frequency(channels::S2), true);
	print_parameter(titles::S3, control_.frequency(channels::S3), true);
	print_parameter(titles::G, control_.frequency(channels::G), true);
	print_parameter(titles::A, control_.frequency(channels::A), true);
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
	if (section == CLI::CONTROL::SECTIONS::GSM)
	{
		sh_GSM();
		return true;
	}
	if (section == CLI::CONTROL::SECTIONS::FREQUENCY)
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
	for (int channel = 0; channel < CONTROL_settings::V::CHANNELS; ++channel)
	{
		if (std::format("{}{}", CLI::CONTROL::VARIABLES::V_CALIBRATION, channel) == name)
		{
			return set_V_calibration(channel, value);
		}
	}
	if (CLI::CONTROL::VARIABLES::BEEPER_FREQUENCY == name)
	{
		return set_beeper_frequency(value);
	}
	if (CLI::CONTROL::VARIABLES::BEEPER_DISABLED == name)
	{
		return set_beeper_disabled(value);
	}
	for (int index = 0; index < CONTROL_settings::SMS::PHONES; ++index)
	{
		if (std::format("{}{}", CLI::CONTROL::VARIABLES::SMS_PHONE, index) == name)
		{
			return set_SMS_phone(index, value);
		}
	}
	if (CLI::CONTROL::VARIABLES::SMS_DELAY == name)
	{
		return set_SMS_delay(value);
	}
	return false;
}

bool CONTROL_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	if (CLI::CONTROL::COMMANDS::GSM_RESET == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			control_.SIM800L().reset();
			return true;
		}
	}
	else if (CLI::CONTROL::COMMANDS::V_CALIBRATE == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			bool all_valid = true;
			for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
			{
				if (0 == control_.amplitude(channel))
				{
					all_valid = false;
					break;
				}
			}
			if (all_valid)
			{
				for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
				{
					settings_.set_V_calibration(channel, control_.amplitude(channel));
				}
				message(CLI::CONTROL::MESSAGES::V_CALIBRATION_SAVED);
			}
			else
			{
				message(CLI::CONTROL::MESSAGES::V_CALIBRATION_FAILED);
			}
			return true;
		}
	}
	else if (CLI::CONTROL::COMMANDS::BEEPER_TEST == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			__actions::beeper_test.set();
			return true;
		}
	}
	else if (CLI::CONTROL::COMMANDS::SMS_TEST == command)
	{
		const auto quantity = CLI_device_.command_line_.tokens_quantity();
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
	const auto calibration = ROBO_std::stoi_optional(value, 0, CONTROL_settings::V::MAX_VALUE);
	if (!calibration)
	{
		return false;
	}
	settings_.set_V_calibration(channel, static_cast<uint16_t>(*calibration));
	print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::V_CALIBRATION, channel), settings_.V_calibration(channel));
	return true;
}

bool CONTROL_CLI::set_beeper_frequency(const std::string& value)
{
	const auto frequency = ROBO_std::stoi_optional(value, 0, CONTROL_settings::BEEPER_FREQUENCY::MAXIMAL);
	if (!frequency || (*frequency != 0 && *frequency < CONTROL_settings::BEEPER_FREQUENCY::MINIMAL))
	{
		return false;
	}
	settings_.set_beeper_frequency(static_cast<uint32_t>(*frequency));
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_FREQUENCY, settings_.beeper_frequency());
	return true;
}

bool CONTROL_CLI::set_beeper_disabled(const std::string& value)
{
	const auto disabled = ROBO_std::stoi_optional(value, 0, 1);
	if (!disabled)
	{
		return false;
	}
	settings_.set_beeper_disabled(*disabled == 1);
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_DISABLED, settings_.beeper_disabled());
	return true;
}

bool CONTROL_CLI::set_SMS_phone(const int index, const std::string& value)
{
	if (!settings_.set_SMS_phone(index, value == "-" ? std::string{} : value))
	{
		return false;
	}
	print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::SMS_PHONE, index), settings_.SMS_phone(index));
	return true;
}

bool CONTROL_CLI::set_SMS_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, 0, CONTROL_settings::SMS::DELAY_MAXIMAL);
	if (!delay)
	{
		return false;
	}
	settings_.set_SMS_delay(static_cast<uint16_t>(*delay));
	print_parameter(CLI::CONTROL::TITLES::NVRAM::SMS_DELAY, settings_.SMS_delay());
	return true;
}

bool CONTROL_CLI::SMS_test(const std::string& value)
{
	const auto index = ROBO_std::stoi_optional(value, 0, CONTROL_settings::SMS::PHONES - 1);
	if (!index)
	{
		return false;
	}
	if (command_SMS_test_.busy())
	{
		message("SMS test busy");
		return true;
	}
	const std::string phone = settings_.SMS_phone(*index);
	if (phone.empty())
	{
		message("SMS phone not set");
		return true;
	}
	if (control_.SIM800L().push_SMS(command_SMS_test_, phone, "TEST"))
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
	switch (command_SMS_test_.get_state())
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
	if (!command_SMS_test_.busy())
	{
		while (auto response = command_SMS_test_.get_response())
		{
			message(*response);
		}
	}
}

void CONTROL_CLI::welcome_2()
{
	CLI_device_.print("Device name: ");
	CLI_device_.println(DEVICE_NAME);
	CLI_device_.print("Firmware version: ");
	CLI_device_.println(FIRMWARE_VERSION);
}
