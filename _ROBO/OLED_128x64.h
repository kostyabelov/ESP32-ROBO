#pragma once

#include "_ROBO/common.h"
#include "_ROBO/display.h"
#include "_ROBO/I2C.h"

class ROBO_OLED_128x64: public ROBO_display
{
	private:
		static constexpr const auto TAG = "ROBO_OLED_128x64";
	public:
		struct driver_t
		{
			static constexpr const __type_enum OLED_128X64 = 0;
			static constexpr const __type_enum SH1106 = 1;
		};
	private:
		static constexpr const auto START_DELAY_MS = 100;
		static constexpr const auto BIT_CO = 7;
		static constexpr const auto BIT_DC = 6;
		static constexpr const auto COMMAND = 0 << BIT_CO | 0 << BIT_DC;
		static constexpr const auto DATA = 0 << BIT_CO | 1 << BIT_DC;
		static constexpr const auto MAX_PAGE = 8;
		static constexpr const auto MAX_COLUMN = 127;
		static constexpr const auto SH1106_MAX_COLUMN = 131;
		static constexpr const auto WIDTH = 128;
		static constexpr const auto HEIGHT = 64;
		static constexpr const auto DISPLAY_BITS_PER_PAGE = 8;
		static constexpr const auto STRIKED_MASK = 0x08;
		struct _commands
		{
			static constexpr const auto DISPLAY_ON = 0xAF;
			static constexpr const auto DISPLAY_OFF = 0xAE;
			static constexpr const auto DC_DC_MODE = 0xAD;
			static constexpr const auto SET_DISPLAY_CLOCK_DIV = 0xD5;
			static constexpr const auto SET_MULTIPLEX = 0xA8;
			static constexpr const auto SET_DISPLAY_OFFSET = 0xD3;
			static constexpr const auto SET_START_LINE = 0x40;
			// OLED_128x64
			static constexpr const auto CHARGE_PUMP = 0x8D;
			static constexpr const auto MEMORY_MODE = 0x20;
			static constexpr const auto SEG_REMAP = 0xA0;
			static constexpr const auto COM_SCAN_INC = 0xC0;
			static constexpr const auto COM_SCAN_DEC = 0xC8;
			static constexpr const auto SET_CONTRAST = 0x81;
			static constexpr const auto SET_PRECHARGE = 0xD9;
			static constexpr const auto SET_VCOM_DESELECT = 0xDB;
			static constexpr const auto DISPLAY_ALL_ON_RESUME = 0xA4;
			static constexpr const auto NORMAL_DISPLAY = 0xA6;
			static constexpr const auto INVERSE_DISPLAY = 0xA7;
			struct SH1106
			{
				static constexpr const auto LOWER_COLUMN = 0x00;
				static constexpr const auto HIGHER_COLUMN = 0x10;
				static constexpr const auto PAGE_0 = 0xb0;
				static constexpr const auto END = 0xee;
			};
			struct fundamental
			{
				static constexpr const auto ENTIRE_DISPLAY_ON = 0xa5;
			};
			struct addressing
			{
				static constexpr const auto COLUMN_ADDRESS = 0x21;
				static constexpr const auto PAGE_ADDRESS = 0x22;
			};
			struct hardware_configuration
			{
				static constexpr const auto SEGMENT_REMAP_RL = 0xa1;
				static constexpr const auto COM_PINS_HARDWARE_CONFIGURATION = 0xa1;
			};
		};
		ROBO_I2C::device_t _device{};
		ROBO_I2C::address_t _address{ROBO_I2C::addresses_t::OLED_128X64};
		uint8_t _max_column{MAX_COLUMN};
		uint8_t _max_page{MAX_PAGE};
		uint8_t _driver{driver_t::OLED_128X64};
		bool _detected{false};
		void clear_area(const uint8_t start_column, const uint8_t start_page, const uint8_t end_column, const uint8_t end_page, const uint8_t mask = 0b00000000);
		void set_next_position_X() override;
		void write_command(const uint8_t command);
		void write_command(const uint8_t command, const uint8_t data);
		void write_command(const uint8_t command, const uint8_t data_1, const uint8_t data_2);
		void write_data(const uint8_t data);
		void write_data(const uint8_t* data, const uint8_t size);
	public:
		void initialize(const ROBO_I2C::address_t address = ROBO_I2C::addresses_t::OLED_128X64, const uint8_t driver = driver_t::OLED_128X64);
		uint16_t width() const override;
		uint16_t height() const override;
		void on() override;
		void off() override;
		void clear() override;
		void set_position(const uint16_t position_X = 0, const uint16_t position_Y = 0) override;
		void draw_character(const char character) override;
};
