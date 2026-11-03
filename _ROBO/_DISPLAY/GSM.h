#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_GSM: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto __TAG = "ROBO_DISPLAY_GSM";
		static constexpr auto __interval_millis = 1000;
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration =
		{
			._header
			{
				._position_X = 96,
				._position_Y = 0,
				._length = 3,
				._text = "GSM"
			},
			._value
			{
				._font = ROBO_IPS_240x240::_font_3x8_RSSI,
				._length = 6
			}
		};
		struct __scale
		{
			static constexpr auto size = 6;
			struct RSSI
			{
				static constexpr auto level_1 = -110;
				static constexpr auto level_2 = -100;
				static constexpr auto level_3 = -90;
				static constexpr auto level_4 = -80;
				static constexpr auto level_5 = -70;
				static constexpr auto level_6 = -60;
			};
			struct colors
			{
				static constexpr auto connected = ROBO_IPS_240x240::__color_GREEN;
				static constexpr auto not_connected = ROBO_IPS_240x240::__color_RED;
			};
			struct characters
			{
				static constexpr auto empty = 1;
				static constexpr auto scale = 2;
				static constexpr auto not_connected = 8;
			};
		};
		ROBO_SIM800L& _SIM800L;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_GSM(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_SIM800L& SIM800L):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, __configuration),
			_SIM800L(SIM800L)
		{}
};
