#pragma once

#include "_ROBO/SNTP.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_SNTP: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr const auto __TAG = "ROBO_DISPLAY_SNTP";
		static constexpr const auto __interval_millis = 100;
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration =
		{
			._header
			{
				._position_X = 120,
				._position_Y = 48
			},
			._value
			{
				._font = ROBO_IPS_240x240::_font_6x8_special,
				._length = 2
			}
		};
		struct __status
		{
			struct colors
			{
				static constexpr const auto processing = ROBO_IPS_240x240::__color_GREEN;
				static constexpr const auto failed = ROBO_IPS_240x240::__color_RED;
				static constexpr const auto none = ROBO_IPS_240x240::__color_MAIN;
			};
			struct characters
			{
				static constexpr const auto processing = __special_characters::connected;
				static constexpr const auto failed = __special_characters::not_connected;
				static constexpr const auto none = __special_characters::space;
			};
		};
		ROBO_SNTP& _SNTP;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_SNTP(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SNTP& SNTP):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, __configuration),
			_SNTP(SNTP)
		{}
};
