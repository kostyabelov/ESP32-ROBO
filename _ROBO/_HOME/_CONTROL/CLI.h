#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_HOME/CLI.h"
#include "_ROBO/_HOME/_CONTROL/control.h"
#include "_ROBO/_HOME/_CONTROL/power_control.h"
#include "_ROBO/_HOME/_CONTROL/settings.h"

class CONTROL_CLI: public HOME_CLI
{
	public:
		struct __actions
		{
			static ROBO_flag beeper_test;
		};
	private:
		static constexpr auto TAG = "CONTROL_CLI";
		struct __CONTROL
		{
			struct messages
			{
				static constexpr auto V_CALIBRATION_SAVED = "V calibration saved";
				static constexpr auto V_CALIBRATION_FAILED = "V calibration failed";
			};
			struct sections
			{
				static constexpr auto GSM = "GSM";
				static constexpr auto FREQUENCY = "FREQUENCY";
			};
			struct commands
			{
				static constexpr auto GSM_RESET = "GSMRESET";
				static constexpr auto V_CALIBRATE = "VCALIBRATE";
				static constexpr auto BEEPER_TEST = "BEEPERTEST";
				static constexpr auto SMS_TEST = "SMSTEST";
			};
			struct variables
			{
				static constexpr auto V_CALIBRATION = "VCALIBRATION";
				static constexpr auto BEEPER_FREQUENCY = "BEEPERFREQUENCY";
				static constexpr auto BEEPER_DISABLED = "BEEPERDISABLED";
				static constexpr auto SMS_PHONE = "SMSPHONE";
				static constexpr auto SMS_DELAY = "SMSDELAY";
			};
			struct titles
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
				struct frequency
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
		CONTROL_settings& _settings;
		CONTROL& _control;
		void sh_NVRAM() override;
		void sh_GSM();
		void sh_frequency();
		void sh_sections_override() override;
		bool sh_section(const std::string& section) override;
		bool set_parameter(const std::string& name, const std::string& value) override;
		bool handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2) override;
		bool set_V_calibration(const int channel, const std::string& value);
		bool set_beeper_frequency(const std::string& value);
		bool set_beeper_disabled(const std::string& value);
		bool set_SMS_phone(const int index, const std::string& value);
		bool set_SMS_delay(const std::string& value);
		void sh_SMS_test();
		bool SMS_test(const std::string& value);
		void welcome_2() override;
		ROBO_SIM800L::__command _command_SMS_test;
	public:
		CONTROL_CLI(CONTROL_settings& settings, CONTROL& control):
			HOME_CLI(settings, control),
			_settings(settings),
			_control(control)
		{}
};
