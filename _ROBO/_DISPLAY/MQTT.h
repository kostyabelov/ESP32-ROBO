#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_DISPLAY/parameter.h"

class ROBO_DISPLAY_MQTT: public ROBO_DISPLAY_parameter
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_MQTT";
		static constexpr auto INTERVAL_MILLIS = 100;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION{
			.m_header
			{
				.m_position_X = 180,
				.m_position_Y = 0,
				.m_length = 4,
				.m_text = "MQTT"
			},
			.m_value
			{
				.m_font = ROBO_IPS_240x240::FONT_6X8_SPECIAL,
				.m_length = 1
			}
		};
		struct STATUS
		{
			struct COLORS
			{
				static constexpr auto CONNECTED = ROBO_IPS_240x240::COLOR_GREEN;
				static constexpr auto NOT_CONNECTED = ROBO_IPS_240x240::COLOR_RED;
			};
			struct CHARACTERS
			{
				static constexpr auto CONNECTED = SPECIAL_CHARACTERS::CONNECTED;
				static constexpr auto NOT_CONNECTED = SPECIAL_CHARACTERS::NOT_CONNECTED;
			};
		};
		ROBO_MQTT_processor& m_MQTT_processor;
	public:
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_DISPLAY_MQTT(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROBO_MQTT_processor& MQTT_processor):
			ROBO_DISPLAY_parameter(settings, IPS_240x240, CONFIGURATION),
			m_MQTT_processor(MQTT_processor)
		{}
};
