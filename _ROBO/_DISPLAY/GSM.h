#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_GSM: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_GSM";
		static constexpr auto INTERVAL_MILLIS = 1000;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION{
			.header_
			{
				.position_X_ = 96,
				.position_Y_ = 0,
				.length_ = 3,
				.text_ = "GSM"
			},
			.value_
			{
				.font_ = ROBO_IPS_240x240::FONT_3X8_RSSI,
				.length_ = 6
			}
		};
		struct SCALE
		{
			static constexpr auto SIZE = 6;
			struct RSSI
			{
				static constexpr auto LEVEL_1 = -110;
				static constexpr auto LEVEL_2 = -100;
				static constexpr auto LEVEL_3 = -90;
				static constexpr auto LEVEL_4 = -80;
				static constexpr auto LEVEL_5 = -70;
				static constexpr auto LEVEL_6 = -60;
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
		ROBO_SIM800L& SIM800L_;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_GSM(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SIM800L& SIM800L):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			SIM800L_(SIM800L)
		{}
};
