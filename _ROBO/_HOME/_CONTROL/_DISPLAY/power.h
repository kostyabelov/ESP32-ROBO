#pragma once

#include "_ROBO/_HOME/_CONTROL/_DISPLAY/thread.h"
#include "_ROBO/_HOME/_CONTROL/power_control.h"

class CONTROL_DISPLAY_power: public CONTROL_DISPLAY_thread
{
	private:
		static constexpr auto __TAG = "CONTROL_DISPLAY_power";
		static constexpr auto __no_data = "___";
		static constexpr auto __value_offset_X = 36;
		CONTROL_power_control& _power_control;
		uint8_t _cursor_X{};
		uint8_t _cursor_Y{};
		uint8_t _channel{};
		std::string _header;
		void clear();
		void display_header();
		void display_value();
	public:
		esp_err_t initialize() override;
		void process_raw() override;
		CONTROL_DISPLAY_power(CONTROL_settings& settings, ROBO_IPS_240x240& IPS_240x240, CONTROL_power_control& power_control, const uint8_t cursor_X, const uint8_t cursor_Y, const uint8_t channel, const std::string header):
			CONTROL_DISPLAY_thread(settings, IPS_240x240),
			_power_control(power_control),
			_cursor_X(cursor_X),
			_cursor_Y(cursor_Y),
			_channel(channel),
			_header(header)
		{}
};
