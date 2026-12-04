#pragma once

#include "_ROBO/_DISPLAY/parameter.h"
#include "_ROBO/_HOME/_ROOM/_MQTT/processor.h"
#include "_ROBO/_HOME/_ROOM/_DISPLAY/thread.h"

class ROOM_DISPLAY_WST: public ROOM_DISPLAY_thread
{
	private:
		static constexpr auto TAG = "ROBO_DISPLAY_WST";
		static constexpr auto INTERVAL_MILLIS = 1000;
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_T_OUT{
			.header_
			{
				.position_X_ = 120,
				.position_Y_ = 112,
				.length_ = 1,
				.text_ = "C"
			},
			.value_
			{
				.position_X_ = 0,
				.position_Y_ = 112,
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.color_none_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 5
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_H_OUT{
			.header_
			{
				.position_X_ = 228,
				.position_Y_ = 112,
				.length_ = 1,
				.text_ = "%"
			},
			.value_
			{
				.position_X_ = 156,
				.position_Y_ = 112,
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_WHITE,
				.color_none_ = ROBO_IPS_240x240::COLOR_WHITE,
				.length_ = 3
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_T_IN{
			.header_
			{
				.position_X_ = 120,
				.position_Y_ = 144,
				.length_ = 1,
				.text_ = "C"
			},
			.value_
			{
				.position_X_ = 0,
				.position_Y_ = 144,
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_MAIN,
				.color_none_ = ROBO_IPS_240x240::COLOR_MAIN,
				.length_ = 5
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_H_IN{
			.header_
			{
				.position_X_ = 228,
				.position_Y_ = 144,
				.length_ = 1,
				.text_ = "%"
			},
			.value_
			{
				.position_X_ = 156,
				.position_Y_ = 144,
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_MAIN,
				.color_none_ = ROBO_IPS_240x240::COLOR_MAIN,
				.length_ = 3
			}
		};
		static constexpr ROBO_DISPLAY_parameter::__configuration CONFIGURATION_P_IN{
			.header_
			{
				.position_X_ = 120,
				.position_Y_ = 176,
				.length_ = 4,
				.text_ = "mmHg"
			},
			.value_
			{
				.position_X_ = 0,
				.position_Y_ = 176,
				.font_ = ROBO_IPS_240x240::FONT_12X16,
				.color_ = ROBO_IPS_240x240::COLOR_MAIN,
				.color_none_ = ROBO_IPS_240x240::COLOR_MAIN,
				.length_ = 5
			}
		};
		ROOM_MQTT_processor& MQTT_processor_;
		ROBO_AHT21& AHT21_;
		ROBO_BMP280& BMP280_;
		ROBO_DISPLAY_parameter T_out_;
		ROBO_DISPLAY_parameter H_out_;
		ROBO_DISPLAY_parameter T_in_;
		ROBO_DISPLAY_parameter H_in_;
		ROBO_DISPLAY_parameter P_in_;
		void set_values();
	public:
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROOM_DISPLAY_WST(ROOM_settings& settings, ROBO_IPS_240x240& IPS_240x240, ROOM_MQTT_processor& MQTT_processor, ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			ROOM_DISPLAY_thread(settings, IPS_240x240),
			MQTT_processor_(MQTT_processor),
			AHT21_(AHT21),
			BMP280_(BMP280),
			T_out_(settings, IPS_240x240, CONFIGURATION_T_OUT),
			H_out_(settings, IPS_240x240, CONFIGURATION_H_OUT),
			T_in_(settings, IPS_240x240, CONFIGURATION_T_IN),
			H_in_(settings, IPS_240x240, CONFIGURATION_H_IN),
			P_in_(settings, IPS_240x240, CONFIGURATION_P_IN)
		{}
};
