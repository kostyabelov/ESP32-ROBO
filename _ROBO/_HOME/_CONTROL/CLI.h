#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_HOME/CLI.h"
#include "_ROBO/_HOME/_CONTROL/control.h"
#include "_ROBO/_HOME/_CONTROL/power_control.h"
#include "_ROBO/_HOME/_CONTROL/settings.h"

class CONTROL_CLI final: public HOME_CLI
{
	public:
		struct s_actions
		{
			inline static ROBO_flag beeper_test{};
		};
	private:
		static constexpr auto TAG{"CONTROL_CLI"};
		CONTROL_settings& m_settings;
		CONTROL& m_control;
		void sh_NVRAM() override;
		void sh_GSM();
		void sh_frequency();
		void sh_sections_override() override;
		bool sh_section(const std::string& section) override;
		bool set_parameter(const std::string& name, const std::string& value) override;
		bool handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2) override;
		bool calibrate_voltage(const int first_channel, const int end_channel, const std::string& value);
		bool set_V_calibration(const int channel, const std::string& value);
		bool set_beeper_frequency(const std::string& value);
		bool set_beeper_disabled(const std::string& value);
		bool set_SMS_phone(const int index, const std::string& value);
		bool set_SMS_delay(const std::string& value);
		void sh_SMS_test();
		bool SMS_test(const std::string& value);
		void welcome_2() override;
		ROBO_SIM800L::command m_command_SMS_test;
	public:
		static CONTROL_CLI& instance(CONTROL_settings& settings, CONTROL& control)
		{
			static CONTROL_CLI value(settings, control);
			return value;
		}

		CONTROL_CLI(const CONTROL_CLI&) = delete;
		CONTROL_CLI& operator=(const CONTROL_CLI&) = delete;

	private:
		CONTROL_CLI(CONTROL_settings& settings, CONTROL& control):
			HOME_CLI(settings, control),
			m_settings(settings),
			m_control(control)
		{}
};
