#pragma once

#include "_ROBO/date_time.h"
#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_DISPLAY/thread.h"

class ROBO_DISPLAY_date_time: public ROBO_DISPLAY_thread
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_date_time";
		static constexpr auto INTERVAL_MILLIS = 50;
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_HOUR{
			.m_header
			{
				.m_position_X = 0,
				.m_position_Y = 32
			},
			.m_value
			{
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_COLON{
			.m_header
			{
				.m_position_X = 48,
				.m_position_Y = 32
			},
			.m_value
			{
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 1
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_MINUTES{
			.m_header
			{
				.m_position_X = 72,
				.m_position_Y = 32
			},
			.m_value
			{
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_SECONDS{
			.m_header
			{
				.m_position_X = 120,
				.m_position_Y = 32
			},
			.m_value
			{
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 2
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_DATE{
			.m_header
			{
				.m_position_X = 0,
				.m_position_Y = 80
			},
			.m_value
			{
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 12
			}
		};
		struct CHARACTERS
		{
			static constexpr auto SPACE = ' ';
			static constexpr auto COLON = ':';
		};
		ROBO_DISPLAY_parameter m_hour;
		ROBO_DISPLAY_parameter m_colon;
		ROBO_DISPLAY_parameter m_minutes;
		ROBO_DISPLAY_parameter m_seconds;
		ROBO_DISPLAY_parameter m_date;
		int m_last_second{-1};
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_DISPLAY_date_time(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_DISPLAY_thread(settings, IPS_240x240),
			m_hour(settings, IPS_240x240, CONFIGURATION_HOUR),
			m_colon(settings, IPS_240x240, CONFIGURATION_COLON),
			m_minutes(settings, IPS_240x240, CONFIGURATION_MINUTES),
			m_seconds(settings, IPS_240x240, CONFIGURATION_SECONDS),
			m_date(settings, IPS_240x240, CONFIGURATION_DATE)
		{}
};
