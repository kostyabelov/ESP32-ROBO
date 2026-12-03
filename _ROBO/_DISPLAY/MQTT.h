#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_MQTT: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_MQTT";
		static constexpr auto INTERVAL_MILLIS = 100;
		static constexpr ROBO_DISPLAY_parameter::configuration_t CONFIGURATION{
			._header
			{
				._position_X = 180,
				._position_Y = 0,
				._length = 4,
				._text = "MQTT"
			},
			._value
			{
				._font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
				._length = 1
			}
		};
		struct status_t
		{
			struct colors
			{
				static constexpr auto CONNECTED = ROBO_IPS_240x240::COLOR_GREEN;
				static constexpr auto NOT_CONNECTED = ROBO_IPS_240x240::COLOR_RED;
			};
			struct characters
			{
				static constexpr auto CONNECTED = special_characters_t::CONNECTED;
				static constexpr auto NOT_CONNECTED = special_characters_t::NOT_CONNECTED;
			};
		};
		ROBO_MQTT_processor& _MQTT_processor;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_MQTT(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_MQTT_processor& MQTT_processor):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			_MQTT_processor(MQTT_processor)
		{}
};
