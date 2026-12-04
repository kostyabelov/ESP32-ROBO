#pragma once

#include "_ROBO/WIFI.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_WIFI: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_WIFI";
		static constexpr auto INTERVAL_MILLIS = 1000;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION{
			.m_header
			{
				.m_position_X = 0,
				.m_position_Y = 0,
				.m_length = 4,
				.m_text = "WiFi"
			},
			.m_value
			{
				.m_font = ROBO_IPS_240x240::FONT_3X8_RSSI,
				.m_length = 6
			}
		};
		struct SCALE
		{
			static constexpr auto SIZE = 6;
			struct RSSI
			{
				static constexpr auto LEVEL_1 = -85;
				static constexpr auto LEVEL_2 = -80;
				static constexpr auto LEVEL_3 = -75;
				static constexpr auto LEVEL_4 = -70;
				static constexpr auto LEVEL_5 = -60;
				static constexpr auto LEVEL_6 = -50;
			};
			struct COLORS
			{
				static constexpr auto CONNECTED = ROBO_IPS_240x240::COLOR_GREEN;
				static constexpr auto NOT_CONNECTED = ROBO_IPS_240x240::COLOR_RED;
			};
			struct CHARACTERS
			{
				static constexpr auto EMPTY = 1;
				static constexpr auto SCALE = 2;
				static constexpr auto NOT_CONNECTED = 8;
			};
		};
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_WIFI(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION)
		{}
};
