#pragma once

#include "GPIO.h"
#include "SPI.h"
#include "IPS_240x240.h"
#include <vector>

class ROBO_IPS_240x240_SPI: public ROBO_IPS_240x240
{
	private:
		static constexpr auto TAG = "ROBO_IPS_240x240_SPI";
	public:
		static constexpr auto COMMAND_SWRESET = 0x01;
		static constexpr auto COMMAND_SLPIN = 0x10;
		static constexpr auto COMMAND_SLPOUT = 0x11;
		static constexpr auto COMMAND_COLMOD = 0x3A;
		static constexpr auto COMMAND_MADCTL = 0x36;
		static constexpr auto DATA_MADCTL_MY = 0x80;
		static constexpr auto DATA_MADCTL_MX = 0x40;
		static constexpr auto DATA_MADCTL_MV = 0x20;
		static constexpr auto DATA_MADCTL_RGB = 0x0;
		static constexpr auto COMMAND_CASET = 0x2A;
		static constexpr auto COMMAND_RASET = 0x2B;
		static constexpr auto COMMAND_RAMWR = 0x2C;
		static constexpr auto COMMAND_INVOFF = 0x20;
		static constexpr auto COMMAND_INVON = 0x21;
		static constexpr auto COMMAND_NORON = 0x13;
		static constexpr auto COMMAND_DISPOFF = 0x28;
		static constexpr auto COMMAND_DISPON = 0x29;
		static constexpr auto MASK_DELAY = 0x80;
		static constexpr auto DISPLAY_240X240_X_START = 0;
		static constexpr auto DISPLAY_240X240_Y_START = 0;
	private:
		static constexpr auto RESET_DELAY = 50;
		inline static const uint8_t INITIALIZATION_COMMANDS_240X240[]{
			// 9 commands in list:
			9,
			// 1: Software reset, no args, w/delay
			COMMAND_SWRESET,
			MASK_DELAY,
			150,
			// 2: Out of sleep mode, no args, w/delay
			COMMAND_SLPOUT,
			MASK_DELAY,
			255,
			// 3: Set color mode, 1 arg + delay:
			COMMAND_COLMOD,
			1 + MASK_DELAY,
			0x55,
			10,
			// 4: Memory access ctrl (directions), 1 arg:
			COMMAND_MADCTL,
			1,
			0x00,
			// 5: Column addr set, 4 args, no delay:
			COMMAND_CASET,
			4,
			0x00,
			DISPLAY_240X240_X_START,
			(SCREEN_WIDTH + DISPLAY_240X240_X_START - 1) >> 8,
			(SCREEN_WIDTH + DISPLAY_240X240_X_START - 1) & 0xFF,
			// 6: Row addr set, 4 args, no delay:
			COMMAND_RASET,
			4,
			0x00,
			DISPLAY_240X240_Y_START,
			(SCREEN_HEIGHT + DISPLAY_240X240_Y_START - 1) >> 8,
			(SCREEN_HEIGHT + DISPLAY_240X240_Y_START - 1) & 0xFF,
			// 7: Inversion ON
			COMMAND_INVON,
			MASK_DELAY,
			10,
			// 8: Normal display on, no args, w/delay
			COMMAND_NORON,
			MASK_DELAY,
			10,
			// 9: Main screen turn off, no args, w/delay
			COMMAND_DISPOFF,
			MASK_DELAY,
			20
		};
		spi_device_handle_t m_spi_device_handle{};
		uint8_t m_column_start{};
		uint8_t m_row_start{};
		uint8_t m_x_start{};
		uint8_t m_y_start{};
		gpio_num_t m_SCK_GPIO_num{GPIO_NUM_NC};
		gpio_num_t m_SDA_GPIO_num{GPIO_NUM_NC};
		gpio_num_t m_RES_GPIO_num{GPIO_NUM_NC};
		gpio_num_t m_DC_GPIO_num{GPIO_NUM_NC};
		gpio_num_t m_BLK_GPIO_num{GPIO_NUM_NC};
		inline color_t swap_color(const uint16_t color)
		{
			return color >> 8 | color << 8;
		}
		void set_DC_command() const;
		void set_DC_data() const;
		void SPI_transmit_byte(const uint8_t byte) const;
		void SPI_transmit_word(const uint16_t word) const;
		void SPI_transmit(const uint8_t* data, const int size) const;
		void set_BLK(const ROBO_GPIO::e_level level);
	protected:
		void draw_character(const char character) override;
		std::vector<color_t> m_buffer;
	public:
		void clear() override;
		void display_initialize(const uint8_t* commands);
		esp_err_t initialize() override;
		void fill_rectangle(const position_t x, const position_t y, const position_t width, const position_t height, const color_t color);
		void fill_screen(const color_t color = COLOR_BLACK);
		void off() override;
		void on() override;
		void start_window(const position_t x_start, const position_t y_start, const position_t x_end, const position_t y_end);
		void set_rotation(const uint8_t rotation) override;
		ROBO_IPS_240x240_SPI(ROBO_settings& settings, const gpio_num_t SCK_GPIO_num, const gpio_num_t SDA_GPIO_num, const gpio_num_t RES_GPIO_num, const gpio_num_t DC_GPIO_num, const gpio_num_t BLK_GPIO_num):
			ROBO_IPS_240x240(settings),
			m_SCK_GPIO_num(SCK_GPIO_num),
			m_SDA_GPIO_num(SDA_GPIO_num),
			m_RES_GPIO_num(RES_GPIO_num),
			m_DC_GPIO_num(DC_GPIO_num),
			m_BLK_GPIO_num(BLK_GPIO_num)
		{}
};
