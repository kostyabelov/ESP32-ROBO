#pragma once

#include "_ROBO/date_time.h"
#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_DISPLAY/thread.h"

class ROBO_DISPLAY_date_time: public ROBO_DISPLAY_thread
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_date_time";
		static constexpr auto INTERVAL_MILLIS = 50;
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_HOUR{
			._header
			{
				._position_X = 0,
				._position_Y = 32
			},
			._value
			{
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_COLON{
			._header
			{
				._position_X = 48,
				._position_Y = 32
			},
			._value
			{
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 1
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_MINUTES{
			._header
			{
				._position_X = 72,
				._position_Y = 32
			},
			._value
			{
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_SECONDS{
			._header
			{
				._position_X = 120,
				._position_Y = 32
			},
			._value
			{
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_DATE{
			._header
			{
				._position_X = 0,
				._position_Y = 80
			},
			._value
			{
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 12
			}
		};
		struct characters_t
		{
			static constexpr auto SPACE = ' ';
			static constexpr auto COLON = ':';
		};
		ROBO_DISPLAY_parameter _hour;
		ROBO_DISPLAY_parameter _colon;
		ROBO_DISPLAY_parameter _minutes;
		ROBO_DISPLAY_parameter _seconds;
		ROBO_DISPLAY_parameter _date;
		int _last_second{-1};
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_DISPLAY_date_time(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			_hour(settings, IPS_240x240, CONFIGURATION_HOUR),
			_colon(settings, IPS_240x240, CONFIGURATION_COLON),
			_minutes(settings, IPS_240x240, CONFIGURATION_MINUTES),
			_seconds(settings, IPS_240x240, CONFIGURATION_SECONDS),
			_date(settings, IPS_240x240, CONFIGURATION_DATE)
		{}
};
