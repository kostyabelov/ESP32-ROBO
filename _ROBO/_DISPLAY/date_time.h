#pragma once

#include "_ROBO/date_time.h"
#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_DISPLAY/thread.h"

class ROBO_DISPLAY_date_time: public ROBO_DISPLAY_thread
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_date_time";
		static constexpr auto INTERVAL_MILLIS = 50;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_HOUR{
			.header_
			{
				.position_X_ = 0,
				.position_Y_ = 32
			},
			.value_
			{
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_COLON{
			.header_
			{
				.position_X_ = 48,
				.position_Y_ = 32
			},
			.value_
			{
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 1
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_MINUTES{
			.header_
			{
				.position_X_ = 72,
				.position_Y_ = 32
			},
			.value_
			{
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_SECONDS{
			.header_
			{
				.position_X_ = 120,
				.position_Y_ = 32
			},
			.value_
			{
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_DATE{
			.header_
			{
				.position_X_ = 0,
				.position_Y_ = 80
			},
			.value_
			{
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 12
			}
		};
		struct CHARACTERS
		{
			static constexpr auto SPACE = ' ';
			static constexpr auto COLON = ':';
		};
		ROBO_DISPLAY_parameter hour_;
		ROBO_DISPLAY_parameter colon_;
		ROBO_DISPLAY_parameter minutes_;
		ROBO_DISPLAY_parameter seconds_;
		ROBO_DISPLAY_parameter date_;
		int last_second_{-1};
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_DISPLAY_date_time(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			hour_(settings, IPS_240x240, CONFIGURATION_HOUR),
			colon_(settings, IPS_240x240, CONFIGURATION_COLON),
			minutes_(settings, IPS_240x240, CONFIGURATION_MINUTES),
			seconds_(settings, IPS_240x240, CONFIGURATION_SECONDS),
			date_(settings, IPS_240x240, CONFIGURATION_DATE)
		{}
};
