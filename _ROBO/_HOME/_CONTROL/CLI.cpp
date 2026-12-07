#include "CLI.h"

#include <cmath>
#include <format>
#include <string_view>
#include "globals.h"

namespace CLI
{
	struct CONTROL
	{
		struct MESSAGES
		{
			static constexpr auto V_CALIBRATION_SAVED{"V calibration saved"};
			static constexpr auto V_CALIBRATION_FAILED{"V calibration failed"};
		};
		struct SECTIONS
		{
			static constexpr auto GSM{"GSM"};
			static constexpr auto FREQUENCY{"FREQUENCY"};
		};
		struct COMMANDS
		{
			static constexpr auto GSM_RESET{"GSMRESET"};
			static constexpr auto V_CALIBRATE{"VCALIBRATE"};
			static constexpr auto BEEPER_TEST{"BEEPERTEST"};
			static constexpr auto SMS_TEST{"SMSTEST"};
		};
		struct VARIABLES
		{
			static constexpr auto V_CALIBRATION{"VCALIBRATION"};
			static constexpr auto BEEPER_FREQUENCY{"BEEPERFREQUENCY"};
			static constexpr auto BEEPER_DISABLED{"BEEPERDISABLED"};
			static constexpr auto SMS_PHONE{"SMSPHONE"};
			static constexpr auto SMS_DELAY{"SMSDELAY"};
		};
		struct TITLES
		{
			struct NVRAM
			{
				static constexpr auto V_CALIBRATION{"V calibration"};
				static constexpr auto BEEPER_FREQUENCY{"Beeper frequency"};
				static constexpr auto BEEPER_DISABLED{"Beeper disabled"};
				static constexpr auto SMS_PHONE{"SMS phone"};
				static constexpr auto SMS_DELAY{"SMS delay (sec)"};
			};
			struct GSM
			{
				static constexpr auto STATUS{"Status"};
				static constexpr auto RSSI{"RSSI (dBm)"};
				static constexpr auto OPERATOR_NAME{"Operator"};
				static constexpr auto IMEI{"IMEI"};
			};
			struct FREQUENCY
			{
				static constexpr auto L1{"L1 (Hz)"};
				static constexpr auto L2{"L2 (Hz)"};
				static constexpr auto L3{"L3 (Hz)"};
				static constexpr auto S1{"S1 (Hz)"};
				static constexpr auto S2{"S2 (Hz)"};
				static constexpr auto S3{"S3 (Hz)"};
				static constexpr auto G{"G (Hz)"};
				static constexpr auto A{"A (Hz)"};
			};
		};
	};
}


void CONTROL_CLI::sh_NVRAM()
{
	HOME_CLI::sh_NVRAM();
	for (int channel = 0; channel < CONTROL_settings::V::CHANNELS; ++channel)
	{
		print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::V_CALIBRATION, channel), m_settings.V_calibration(channel), true);
	}
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_FREQUENCY, m_settings.beeper_frequency(), true);
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_DISABLED, m_settings.beeper_disabled(), true);
	for (int index = 0; index < CONTROL_settings::SMS::PHONES; ++index)
	{
		print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::SMS_PHONE, index), m_settings.SMS_phone(index), true);
	}
	print_parameter(CLI::CONTROL::TITLES::NVRAM::SMS_DELAY, m_settings.SMS_delay(), true);
}

void CONTROL_CLI::sh_GSM()
{
	print_section(CLI::CONTROL::SECTIONS::GSM);
	const bool connected = m_control.SIM800L().connected();
	print_parameter(CLI::CONTROL::TITLES::GSM::STATUS, connected ? VALUES::CONNECTED : VALUES::NOT_CONNECTED, true);
	if (connected)
	{
		print_parameter(CLI::CONTROL::TITLES::GSM::RSSI, m_control.SIM800L().get_RSSI_dBm(), true);
		print_parameter(CLI::CONTROL::TITLES::GSM::OPERATOR_NAME, m_control.SIM800L().get_operator().empty() ? VALUES::NO_DATA : m_control.SIM800L().get_operator(), true);
		print_parameter(CLI::CONTROL::TITLES::GSM::IMEI, m_control.SIM800L().get_IMEI().empty() ? VALUES::NO_DATA : m_control.SIM800L().get_IMEI(), true);
	}
}

void CONTROL_CLI::sh_frequency()
{
	using channels = CONTROL::ADC_CHANNELS;
	using titles = CLI::CONTROL::TITLES::FREQUENCY;
	print_section(CLI::CONTROL::SECTIONS::FREQUENCY);
	print_parameter(titles::L1, m_control.frequency(channels::L1), true);
	print_parameter(titles::L2, m_control.frequency(channels::L2), true);
	print_parameter(titles::L3, m_control.frequency(channels::L3), true);
	print_parameter(titles::S1, m_control.frequency(channels::S1), true);
	print_parameter(titles::S2, m_control.frequency(channels::S2), true);
	print_parameter(titles::S3, m_control.frequency(channels::S3), true);
	print_parameter(titles::G, m_control.frequency(channels::G), true);
	print_parameter(titles::A, m_control.frequency(channels::A), true);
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
			m_control.SIM800L().reset();
			return true;
		}
	}
	else if (CLI::CONTROL::COMMANDS::V_CALIBRATE == command)
	{
		const auto quantity = m_CLI_device.m_command_line.tokens_quantity();
		if (quantity == 1)
		{
			bool all_valid = true;
			for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
			{
				if (0 == m_control.amplitude(channel))
				{
					all_valid = false;
					break;
				}
			}
			if (all_valid)
			{
				for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
				{
					m_settings.set_V_calibration(channel, m_control.amplitude(channel));
				}
				message(CLI::CONTROL::MESSAGES::V_CALIBRATION_SAVED);
			}
			else
			{
				message(CLI::CONTROL::MESSAGES::V_CALIBRATION_FAILED);
			}
			return true;
		}
		if (quantity == 3)
		{
			struct s_channel
			{
				std::string_view m_name;
				int m_channel;
			};
			using channels = CONTROL::ADC_CHANNELS;
			static constexpr s_channel CHANNELS[]{
				{"L1", channels::L1},
				{"L2", channels::L2},
				{"L3", channels::L3},
				{"G", channels::G},
				{"S1", channels::S1},
				{"S2", channels::S2},
				{"S3", channels::S3},
				{"A", channels::A}
			};
			std::string channel_name{token_1};
			ROBO_std::to_upper(channel_name);
			for (const auto& channel : CHANNELS)
			{
				if (channel_name == channel.m_name)
				{
					return calibrate_voltage(channel.m_channel, token_2);
				}
			}
			return false;
		}
		return false;
	}
	else if (CLI::CONTROL::COMMANDS::BEEPER_TEST == command)
	{
		if (token_1.empty() && token_2.empty())
		{
			s_actions::beeper_test.set();
			return true;
		}
	}
	else if (CLI::CONTROL::COMMANDS::SMS_TEST == command)
	{
		const auto quantity = m_CLI_device.m_command_line.tokens_quantity();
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

bool CONTROL_CLI::calibrate_voltage(const int channel, const std::string& value)
{
	const auto voltage = ROBO_std::stof_optional(value);
	if (!voltage || *voltage <= 0.0f)
	{
		return false;
	}
	const int amplitude = m_control.amplitude(channel);
	const double calibration = std::round(static_cast<double>(amplitude) * CONTROL_voltage_measure::CALIBRATION_VOLTAGE / *voltage);
	if (calibration < 1 || calibration > CONTROL_settings::V::MAX_VALUE)
	{
		message(CLI::CONTROL::MESSAGES::V_CALIBRATION_FAILED);
		return true;
	}
	m_settings.set_V_calibration(channel, static_cast<uint16_t>(calibration));
	message(CLI::CONTROL::MESSAGES::V_CALIBRATION_SAVED);
	return true;
}

bool CONTROL_CLI::set_V_calibration(const int channel, const std::string& value)
{
	const auto calibration = ROBO_std::stoi_optional(value, 0, CONTROL_settings::V::MAX_VALUE);
	if (!calibration)
	{
		return false;
	}
	m_settings.set_V_calibration(channel, static_cast<uint16_t>(*calibration));
	print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::V_CALIBRATION, channel), m_settings.V_calibration(channel));
	return true;
}

bool CONTROL_CLI::set_beeper_frequency(const std::string& value)
{
	const auto frequency = ROBO_std::stoi_optional(value, 0, CONTROL_settings::BEEPER_FREQUENCY::MAXIMAL);
	if (!frequency || (*frequency != 0 && *frequency < CONTROL_settings::BEEPER_FREQUENCY::MINIMAL))
	{
		return false;
	}
	m_settings.set_beeper_frequency(static_cast<uint32_t>(*frequency));
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_FREQUENCY, m_settings.beeper_frequency());
	return true;
}

bool CONTROL_CLI::set_beeper_disabled(const std::string& value)
{
	const auto disabled = ROBO_std::stoi_optional(value, 0, 1);
	if (!disabled)
	{
		return false;
	}
	m_settings.set_beeper_disabled(*disabled == 1);
	print_parameter(CLI::CONTROL::TITLES::NVRAM::BEEPER_DISABLED, m_settings.beeper_disabled());
	return true;
}

bool CONTROL_CLI::set_SMS_phone(const int index, const std::string& value)
{
	if (!m_settings.set_SMS_phone(index, value == "-" ? std::string{} : value))
	{
		return false;
	}
	print_parameter(std::format("{} {}", CLI::CONTROL::TITLES::NVRAM::SMS_PHONE, index), m_settings.SMS_phone(index));
	return true;
}

bool CONTROL_CLI::set_SMS_delay(const std::string& value)
{
	const auto delay = ROBO_std::stoi_optional(value, 0, CONTROL_settings::SMS::DELAY_MAXIMAL);
	if (!delay)
	{
		return false;
	}
	m_settings.set_SMS_delay(static_cast<uint16_t>(*delay));
	print_parameter(CLI::CONTROL::TITLES::NVRAM::SMS_DELAY, m_settings.SMS_delay());
	return true;
}

bool CONTROL_CLI::SMS_test(const std::string& value)
{
	const auto index = ROBO_std::stoi_optional(value, 0, CONTROL_settings::SMS::PHONES - 1);
	if (!index)
	{
		return false;
	}
	if (m_command_SMS_test.busy())
	{
		message("SMS test busy");
		return true;
	}
	const std::string phone = m_settings.SMS_phone(*index);
	if (phone.empty())
	{
		message("SMS phone not set");
		return true;
	}
	if (m_control.SIM800L().push_SMS(m_command_SMS_test, phone, "TEST"))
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
	using states = ROBO_SIM800L::command::e_states;
	switch (m_command_SMS_test.get_state())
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
	if (!m_command_SMS_test.busy())
	{
		while (auto response = m_command_SMS_test.get_response())
		{
			message(*response);
		}
	}
}

void CONTROL_CLI::welcome_2()
{
	m_CLI_device.print("Device name: ");
	m_CLI_device.println(DEVICE_NAME);
	m_CLI_device.print("Firmware version: ");
	m_CLI_device.println(FIRMWARE_VERSION);
}
