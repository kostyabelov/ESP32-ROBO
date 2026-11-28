#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_MQTT: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto __TAG = "ROBO_DISPLAY_MQTT";
		static constexpr auto __interval_millis = 100;
		static constexpr ROBO_DISPLAY_parameter::__configuration __configuration{
			._header
			{
				._position_X = 180,
				._position_Y = 0,
				._length = 4,
				._text = "MQTT"
			},
			._value
			{
				._font = ROBO_IPS_240x240::_font_6x8_special,
				._length = 1
			}
		};
		struct __status
		{
			struct colors
			{
				static constexpr auto connected = ROBO_IPS_240x240::__color_GREEN;
				static constexpr auto not_connected = ROBO_IPS_240x240::__color_RED;
			};
			struct characters
			{
				static constexpr auto connected = __special_characters::connected;
				static constexpr auto not_connected = __special_characters::not_connected;
			};
		};
		ROBO_MQTT_processor& _MQTT_processor;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_MQTT(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_MQTT_processor& MQTT_processor):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, __configuration),
			_MQTT_processor(MQTT_processor)
		{}
};
