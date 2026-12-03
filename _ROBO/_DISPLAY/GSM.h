#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_GSM: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_GSM";
		static constexpr auto INTERVAL_MILLIS = 1000;
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION{
			._header
			{
				._position_X = 96,
				._position_Y = 0,
				._length = 3,
				._text = "GSM"
			},
			._value
			{
				._font = ROBO_IPS_240x240::FONT_3X8_RSSI,
				._length = 6
			}
		};
		struct scale_t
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
			struct colors
			{
				static constexpr auto CONNECTED = ROBO_IPS_240x240::COLOR_GREEN;
				static constexpr auto NOT_CONNECTED = ROBO_IPS_240x240::COLOR_RED;
			};
			struct characters
			{
				static constexpr auto EMPTY = 1;
				static constexpr auto SCALE = 2;
				static constexpr auto NOT_CONNECTED = 8;
			};
		};
		ROBO_SIM800L& _SIM800L;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_GSM(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SIM800L& SIM800L):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			_SIM800L(SIM800L)
		{}
};
