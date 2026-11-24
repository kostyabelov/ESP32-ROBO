#pragma once

#include "common.h"
#include "IPS_240x240.h"
#include "I2C.h"

class ROBO_IPS_240x240_I2C: public ROBO_IPS_240x240
{
	private:
		static constexpr auto __TAG = "ROBO_IPS_240x240_I2C";
		static constexpr auto __DELAY_BUSY = 1;
	public:
		static constexpr auto __command_NOP = 0x00;
		static constexpr auto __command_RESET = 0x01;
		static constexpr auto __command_CLEAR = 0x02;
		static constexpr auto __command_OFF = 0x10;
		static constexpr auto __command_ON = 0x11;
		static constexpr auto __command_AUTOMATIC = 0x12;
		static constexpr auto __mode_OFF = 0;
		static constexpr auto __mode_ON = 1;
		static constexpr auto __mode_AUTOMATIC = 2;
		static constexpr auto __command_SET_ROTATION = 0x20;
		static constexpr auto __command_SET_PIXEL = 0x30;
		static constexpr auto __command_SET_COLOR = 0x40;
		static constexpr auto __command_SET_STRIKED_OUT_COLOR = 0x41;
		static constexpr auto __command_SET_SCALE = 0x50;
		static constexpr auto __command_SET_FONT = 0x60;
		static constexpr auto __command_DRAW_CHARACTER = 0x70;
		static constexpr auto __command_SET_DETECT_RANGE = 0x80;
		static constexpr auto __command_SET_DELAY = 0x90;
		static constexpr auto __font_style_STRIKED_OUT = 0x01;
	private:
		static constexpr ROBO_timer::__type __longwait_timeout_millis = 500;
		static constexpr ROBO_timer::__type __timeout_millis = 100;
		static constexpr uint8_t __status_ok = 0;
		static constexpr uint8_t __status_busy = 1;
		ROBO_I2C::__type_device _device = {};
		uint16_t _range = {0};
		uint8_t _last_accepted_command = {__command_NOP};
		bool _range_changed = {true};
		bool _online = {false};
		void draw_character(const char character) override;
		esp_err_t write_command(const uint8_t command, const uint8_t data_1, const uint8_t data_2);
	public:
		void clear() override;
		void NOP();
		bool range_changed();
		uint16_t range() const;
		esp_err_t initialize() override;
		void process_raw() override;
		void automatic();
		void off() override;
		void on() override;
		void set_color(const __type_color color) override;
		void set_font(__type_font font, const bool striked_out = false) override;
		void set_font_scale(const uint8_t font_scale) override;
		void set_striked_out_color(const __type_color _striked_out_color) override;
		void set_rotation(const uint8_t rotation) override;
		void set_mode(const uint8_t mode);
		void set_detect_range(const uint16_t detect_range);
		void set_delay(const uint8_t delay);
		ROBO_IPS_240x240_I2C(ROBO_settings& settings):
			ROBO_IPS_240x240(settings)
		{}
};
