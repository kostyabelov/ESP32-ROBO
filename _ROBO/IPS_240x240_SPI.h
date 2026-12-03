#pragma once

#include "GPIO.h"
#include "SPI.h"
#include "IPS_240x240.h"
#include <vector>

class ROBO_IPS_240x240_SPI: public ROBO_IPS_240x240
{
	private:
		static constexpr auto __TAG = "ROBO_IPS_240x240_SPI";
	public:
		static constexpr auto __command_SWRESET = 0x01;
		static constexpr auto __command_SLPIN = 0x10;
		static constexpr auto __command_SLPOUT = 0x11;
		static constexpr auto __command_COLMOD = 0x3A;
		static constexpr auto __command_MADCTL = 0x36;
		static constexpr auto __data_MADCTL_MY = 0x80;
		static constexpr auto __data_MADCTL_MX = 0x40;
		static constexpr auto __data_MADCTL_MV = 0x20;
		static constexpr auto __data_MADCTL_RGB = 0x0;
		static constexpr auto __command_CASET = 0x2A;
		static constexpr auto __command_RASET = 0x2B;
		static constexpr auto __command_RAMWR = 0x2C;
		static constexpr auto __command_INVOFF = 0x20;
		static constexpr auto __command_INVON = 0x21;
		static constexpr auto __command_NORON = 0x13;
		static constexpr auto __command_DISPOFF = 0x28;
		static constexpr auto __command_DISPON = 0x29;
		static constexpr auto __mask_DELAY = 0x80;
		static constexpr auto __240x240_XSTART = 0;
		static constexpr auto __240x240_YSTART = 0;
	private:
		static constexpr auto __reset_delay = 50;
		static const uint8_t _initialization_commands_240x240[]; 
		spi_device_handle_t _spi_device_handle{};
		uint8_t _column_start{};
		uint8_t _row_start{};
		uint8_t _x_start{};
		uint8_t _y_start{};
		gpio_num_t _SCK_GPIO_num{GPIO_NUM_NC};
		gpio_num_t _SDA_GPIO_num{GPIO_NUM_NC};
		gpio_num_t _RES_GPIO_num{GPIO_NUM_NC};
		gpio_num_t _DC_GPIO_num{GPIO_NUM_NC};
		gpio_num_t _BLK_GPIO_num{GPIO_NUM_NC};
		inline __type_color swap_color(const uint16_t color)
		{
			return color >> 8 | color << 8;
		}
		void set_DC_command() const;
		void set_DC_data() const;
		void SPI_transmit_byte(const uint8_t byte) const;
		void SPI_transmit_word(const uint16_t word) const;
		void SPI_transmit(const uint8_t* data, const int size) const;
		void set_BLK(const ROBO_GPIO::__level level);
	protected:
		void draw_character(const char character) override;
		std::vector<__type_color> _buffer;
	public:
		void clear() override;
		void display_initialize(const uint8_t* commands);
		esp_err_t initialize() override;
		void fill_rectangle(const __type_position x, const __type_position y, const __type_position width, const __type_position height, const __type_color color);
		void fill_screen(const __type_color color = __color_BLACK);
		void off() override;
		void on() override;
		void start_window(const __type_position x_start, const __type_position y_start, const __type_position x_end, const __type_position y_end);
		void set_rotation(const uint8_t rotation) override;
		ROBO_IPS_240x240_SPI(ROBO_settings& settings, const gpio_num_t SCK_GPIO_num, const gpio_num_t SDA_GPIO_num, const gpio_num_t RES_GPIO_num, const gpio_num_t DC_GPIO_num, const gpio_num_t BLK_GPIO_num):
			ROBO_IPS_240x240(settings),
			_SCK_GPIO_num(SCK_GPIO_num),
  			_SDA_GPIO_num(SDA_GPIO_num),
			_RES_GPIO_num(RES_GPIO_num),
			_DC_GPIO_num(DC_GPIO_num),
			_BLK_GPIO_num(BLK_GPIO_num)
		{}
};
