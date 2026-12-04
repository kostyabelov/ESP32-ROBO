#pragma once

#include "_ROBO/SNTP.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_SNTP: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_SNTP";
		static constexpr auto INTERVAL_MILLIS = 100;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION{
			.m_header
			{
				.m_position_X = 120,
				.m_position_Y = 48
			},
			.m_value
			{
				.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
				.m_length = 2
			}
		};
		struct STATUS
		{
			struct COLORS
			{
				static constexpr auto PROCESSING = ROBO_IPS_240x240::COLOR_GREEN;
				static constexpr auto FAILED = ROBO_IPS_240x240::COLOR_RED;
				static constexpr auto NONE = ROBO_IPS_240x240::COLOR_MAIN;
			};
			struct CHARACTERS
			{
				static constexpr auto PROCESSING = SPECIAL_CHARACTERS::CONNECTED;
				static constexpr auto FAILED = SPECIAL_CHARACTERS::NOT_CONNECTED;
				static constexpr auto NONE = SPECIAL_CHARACTERS::SPACE;
			};
		};
		ROBO_SNTP& m_SNTP;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_SNTP(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SNTP& SNTP):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			m_SNTP(SNTP)
		{}
};
