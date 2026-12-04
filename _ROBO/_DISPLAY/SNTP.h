#pragma once

#include "_ROBO/SNTP.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_SNTP: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_SNTP";
		static constexpr auto INTERVAL_MILLIS = 100;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION{
			.header_
			{
				.position_X_ = 120,
				.position_Y_ = 48
			},
			.value_
			{
				.font_ = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
				.length_ = 2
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
		ROBO_SNTP& SNTP_;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_SNTP(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SNTP& SNTP):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			SNTP_(SNTP)
		{}
};
