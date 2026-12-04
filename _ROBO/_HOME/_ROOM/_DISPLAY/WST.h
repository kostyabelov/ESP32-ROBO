#pragma once

#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_HOME/_ROOM/_MQTT/processor.h"
#include "_ROBO/_HOME/_ROOM/_DISPLAY/thread.h"

class ROOM_DISPLAY_WST: public ROOM_DISPLAY_thread
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_WST";
		static constexpr auto INTERVAL_MILLIS = 1000;
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_T_OUT{
			.m_header
			{
				.m_position_X = 120,
				.m_position_Y = 112,
				.m_length = 1,
				.m_text = "C"
			},
			.m_value
			{
				.m_position_X = 0,
				.m_position_Y = 112,
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_color_none = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 5
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_H_OUT{
			.m_header
			{
				.m_position_X = 228,
				.m_position_Y = 112,
				.m_length = 1,
				.m_text = "%"
			},
			.m_value
			{
				.m_position_X = 156,
				.m_position_Y = 112,
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_WHITE,
				.m_color_none = ROBO_IPS_240x240::COLOR_WHITE,
				.m_length = 3
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_T_IN{
			.m_header
			{
				.m_position_X = 120,
				.m_position_Y = 144,
				.m_length = 1,
				.m_text = "C"
			},
			.m_value
			{
				.m_position_X = 0,
				.m_position_Y = 144,
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_MAIN,
				.m_color_none = ROBO_IPS_240x240::COLOR_MAIN,
				.m_length = 5
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_H_IN{
			.m_header
			{
				.m_position_X = 228,
				.m_position_Y = 144,
				.m_length = 1,
				.m_text = "%"
			},
			.m_value
			{
				.m_position_X = 156,
				.m_position_Y = 144,
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_MAIN,
				.m_color_none = ROBO_IPS_240x240::COLOR_MAIN,
				.m_length = 3
			}
		};
		static constexpr ROBO_DISPLAY_parameter::s_configuration CONFIGURATION_P_IN{
			.m_header
			{
				.m_position_X = 120,
				.m_position_Y = 176,
				.m_length = 4,
				.m_text = "mmHg"
			},
			.m_value
			{
				.m_position_X = 0,
				.m_position_Y = 176,
				.m_font = ROBO_IPS_240x240::FONT_12X16,
				.m_color = ROBO_IPS_240x240::COLOR_MAIN,
				.m_color_none = ROBO_IPS_240x240::COLOR_MAIN,
				.m_length = 5
			}
		};
		ROOM_MQTT_processor& m_MQTT_processor;
		ROBO_AHT21& m_AHT21;
		ROBO_BMP280& m_BMP280;
		ROBO_DISPLAY_parameter m_T_out;
		ROBO_DISPLAY_parameter m_H_out;
		ROBO_DISPLAY_parameter m_T_in;
		ROBO_DISPLAY_parameter m_H_in;
		ROBO_DISPLAY_parameter m_P_in;
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROOM_DISPLAY_WST(ROOM_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROOM_MQTT_processor& MQTT_processor, ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			ROOM_DISPLAY_thread(settings, IPS_240x240),
			m_MQTT_processor(MQTT_processor),
			m_AHT21(AHT21),
			m_BMP280(BMP280),
			m_T_out(settings, IPS_240x240, CONFIGURATION_T_OUT),
			m_H_out(settings, IPS_240x240, CONFIGURATION_H_OUT),
			m_T_in(settings, IPS_240x240, CONFIGURATION_T_IN),
			m_H_in(settings, IPS_240x240, CONFIGURATION_H_IN),
			m_P_in(settings, IPS_240x240, CONFIGURATION_P_IN)
		{}
};
