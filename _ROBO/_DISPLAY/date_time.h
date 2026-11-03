#pragma once

#include "_ROBO/date_time.h"
#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_DISPLAY/thread.h"

class ROBO_DISPLAY_date_time: public ROBO_DISPLAY_thread
{
	private:
		static constexpr auto __TAG = "ROBO_DISPLAY_date_time";
		static constexpr auto __interval_millis = 50;
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration_hour =
		{
			._header
			{
				._position_X = 0,
				._position_Y = 32
			},
			._value
			{
				._font = ROBO_IPS_240x240::_font_12x16,
				._color = ROBO_IPS_240x240::__color_WHITE,
				._length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration_colon =
		{
			._header
			{
				._position_X = 48,
				._position_Y = 32
			},
			._value
			{
				._font = ROBO_IPS_240x240::_font_12x16,
				._color = ROBO_IPS_240x240::__color_WHITE,
				._length = 1
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration_minutes =
		{
			._header
			{
				._position_X = 72,
				._position_Y = 32
			},
			._value
			{
				._font = ROBO_IPS_240x240::_font_12x16,
				._color = ROBO_IPS_240x240::__color_WHITE,
				._length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration_seconds =
		{
			._header
			{
				._position_X = 120,
				._position_Y = 32
			},
			._value
			{
				._color = ROBO_IPS_240x240::__color_WHITE,
				._length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration_date =
		{
			._header
			{
				._position_X = 0,
				._position_Y = 80
			},
			._value
			{
				._color = ROBO_IPS_240x240::__color_WHITE,
				._length = 12
			}
		};
		struct __characters
		{
			static constexpr auto space = ' ';
			static constexpr auto colon = ':';
		};
		ROBO_DISPLAY_parameter _hour;
		ROBO_DISPLAY_parameter _colon;
		ROBO_DISPLAY_parameter _minutes;
		ROBO_DISPLAY_parameter _seconds;
		ROBO_DISPLAY_parameter _date;
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_DISPLAY_date_time(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			_hour(settings, IPS_240x240, __configuration_hour),
			_colon(settings, IPS_240x240, __configuration_colon),
			_minutes(settings, IPS_240x240, __configuration_minutes),
			_seconds(settings, IPS_240x240, __configuration_seconds),
			_date(settings, IPS_240x240, __configuration_date)
		{}
};
