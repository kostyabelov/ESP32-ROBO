#pragma once

#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_HOME/_ROOM/_MQTT/processor.h"
#include "_ROBO/_HOME/_ROOM/_DISPLAY/thread.h"

class ROOM_DISPLAY_WST: public ROOM_DISPLAY_thread
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_WST";
		static constexpr auto INTERVAL_MILLIS = 1000;
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_T_OUT{
			._header
			{
				._position_X = 120,
				._position_Y = 112,
				._length = 1,
				._text = "C"
			},
			._value
			{
				._position_X = 0,
				._position_Y = 112,
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._color_none = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 5
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_H_OUT{
			._header
			{
				._position_X = 228,
				._position_Y = 112,
				._length = 1,
				._text = "%"
			},
			._value
			{
				._position_X = 156,
				._position_Y = 112,
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_WHITE,
				._color_none = ROBO_IPS_240x240::COLOR_WHITE,
				._length = 3
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_T_IN{
			._header
			{
				._position_X = 120,
				._position_Y = 144,
				._length = 1,
				._text = "C"
			},
			._value
			{
				._position_X = 0,
				._position_Y = 144,
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_MAIN,
				._color_none = ROBO_IPS_240x240::COLOR_MAIN,
				._length = 5
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_H_IN{
			._header
			{
				._position_X = 228,
				._position_Y = 144,
				._length = 1,
				._text = "%"
			},
			._value
			{
				._position_X = 156,
				._position_Y = 144,
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_MAIN,
				._color_none = ROBO_IPS_240x240::COLOR_MAIN,
				._length = 3
			}
		};
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION_P_IN{
			._header
			{
				._position_X = 120,
				._position_Y = 176,
				._length = 4,
				._text = "mmHg"
			},
			._value
			{
				._position_X = 0,
				._position_Y = 176,
				._font = ROBO_IPS_240x240::FONT_12X16,
				._color = ROBO_IPS_240x240::COLOR_MAIN,
				._color_none = ROBO_IPS_240x240::COLOR_MAIN,
				._length = 5
			}
		};
		ROOM_MQTT_processor& _MQTT_processor;
		ROBO_AHT21& _AHT21;
		ROBO_BMP280& _BMP280;
		ROBO_DISPLAY_parameter _T_out;
		ROBO_DISPLAY_parameter _H_out;
		ROBO_DISPLAY_parameter _T_in;
		ROBO_DISPLAY_parameter _H_in;
		ROBO_DISPLAY_parameter _P_in;
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROOM_DISPLAY_WST(ROOM_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROOM_MQTT_processor& MQTT_processor, ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			ROOM_DISPLAY_thread(settings, IPS_240x240),
			_MQTT_processor(MQTT_processor),
			_AHT21(AHT21),
			_BMP280(BMP280),
			_T_out(settings, IPS_240x240, CONFIGURATION_T_OUT),
			_H_out(settings, IPS_240x240, CONFIGURATION_H_OUT),
			_T_in(settings, IPS_240x240, CONFIGURATION_T_IN),
			_H_in(settings, IPS_240x240, CONFIGURATION_H_IN),
			_P_in(settings, IPS_240x240, CONFIGURATION_P_IN)
		{}
};
