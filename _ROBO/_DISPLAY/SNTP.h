#pragma once

#include "_ROBO/SNTP.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_SNTP: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_SNTP";
		static constexpr auto INTERVAL_MILLIS = 100;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION{
			._header
			{
				._position_X = 120,
				._position_Y = 48
			},
			._value
			{
				._font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
				._length = 2
			}
		};
		struct __status
		{
			struct colors
			{
				static constexpr auto PROCESSING = ROBO_IPS_240x240::COLOR_GREEN;
				static constexpr auto FAILED = ROBO_IPS_240x240::COLOR_RED;
				static constexpr auto NONE = ROBO_IPS_240x240::COLOR_MAIN;
			};
			struct characters
			{
				static constexpr auto PROCESSING = __special_characters::CONNECTED;
				static constexpr auto FAILED = __special_characters::NOT_CONNECTED;
				static constexpr auto NONE = __special_characters::SPACE;
			};
		};
		ROBO_SNTP& _SNTP;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_SNTP(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SNTP& SNTP):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			_SNTP(SNTP)
		{}
};
