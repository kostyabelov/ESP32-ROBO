#include "IPS_240x240_SPI.h"

void ROBO_IPS_240x240_SPI::set_DC_command() const
{
	if (_DC_GPIO_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_level(_DC_GPIO_num, ROBO_GPIO::__level::LOW);
	}
}

void ROBO_IPS_240x240_SPI::set_DC_data() const
{
	if (_DC_GPIO_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_level(_DC_GPIO_num, ROBO_GPIO::__level::HIGH);
	}
}

void ROBO_IPS_240x240_SPI::SPI_transmit_byte(const uint8_t byte) const
{
	ROBO_SPI::send(_spi_device_handle, byte);
}

void ROBO_IPS_240x240_SPI::SPI_transmit_word(const uint16_t word) const
{
	ROBO_SPI::send(_spi_device_handle, uint8_t(word >> 8));
	ROBO_SPI::send(_spi_device_handle, uint8_t(word & 0xFF));
}

void ROBO_IPS_240x240_SPI::SPI_transmit(const uint8_t* data, const int size) const
{
	ROBO_SPI::send(_spi_device_handle, data, size);
}

void ROBO_IPS_240x240_SPI::set_BLK(const ROBO_GPIO::__level level)
{
	if (_BLK_GPIO_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_level(_BLK_GPIO_num, level);
	}
}

void ROBO_IPS_240x240_SPI::clear()
{
	fill_screen();
}

void ROBO_IPS_240x240_SPI::display_initialize(const uint8_t* commands) 
{
	uint8_t num_commands = *commands++;
	while (num_commands--)
	{
		set_DC_command();
		SPI_transmit_byte(*commands++);
		uint8_t num_args = *commands++;
		uint16_t ms = num_args & __mask_DELAY;
		num_args &= ~__mask_DELAY;
		while (num_args--)
		{
			set_DC_data();
			SPI_transmit_byte(*commands++);
		}
		if (ms)
		{
			ms = *commands++;
			if (255 == ms)
			{
				ms = 500;
			}
			vTaskDelay(ms / portTICK_PERIOD_MS );
		}
	}
}

esp_err_t ROBO_IPS_240x240_SPI::initialize() 
{
	ROBO_SPI::bus(SPI2_HOST, _SCK_GPIO_num, _SDA_GPIO_num);
	ROBO_SPI::device(SPI2_HOST, _spi_device_handle, 10000000, 3, 1);
	ROBO_GPIO::set_output(_DC_GPIO_num);
	if (_BLK_GPIO_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_output(_BLK_GPIO_num);
	}
	set_BLK(ROBO_GPIO::__level::LOW);
	if (_RES_GPIO_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_output(_RES_GPIO_num);
		ROBO_GPIO::set_level(_RES_GPIO_num, ROBO_GPIO::__level::HIGH);
		vTaskDelay(__reset_delay / portTICK_PERIOD_MS );
		ROBO_GPIO::set_level(_RES_GPIO_num, ROBO_GPIO::__level::LOW);
		vTaskDelay(__reset_delay / portTICK_PERIOD_MS );
		ROBO_GPIO::set_level(_RES_GPIO_num, ROBO_GPIO::__level::HIGH);
		vTaskDelay(__reset_delay / portTICK_PERIOD_MS );
	}
	_row_start = 80;
	display_initialize(_initialization_commands_240x240);
	set_rotation(2);
	return ESP_OK;
}

void ROBO_IPS_240x240_SPI::draw_character(const char character)
{
	const __type_position x = position_X();
	const __type_position y = position_Y();
	const __type_position width = font_width_scaled();
	const __type_position height = font_height_scaled();
	if (x < 0 || y < 0 || width <= 0 || height <= 0 || x >= __screen_width || y >= __screen_height || width > __screen_width - x || height > __screen_height - y)
	{
		return;
	}
	if (character == '\0')
	{
		fill_rectangle(position_X(), position_Y(), font_width_scaled(), font_height_scaled(), __color_BLACK);
		return;
	}
	const uint8_t* character_offset = font_character_offset(character);
	if (nullptr == character_offset)
	{
		return;
	}
	start_window(position_X(), position_Y(), position_X() + font_width_scaled() - 1, position_Y() + font_height_scaled() - 1);
	const __type_position disabled_y = 4 * font_height_bytes() - 1;
	const int pixels = width * height;
	__type_color buffer[pixels];
	int buffer_offset = 0;
	for (int byte_y = 0; byte_y < font_height_bytes(); ++byte_y)
	{
		for (int bit_y = 0; bit_y < 8; ++bit_y)
		{
			const __type_position y = byte_y * 8 + bit_y;
			for (int scale_y = 0; scale_y < font_scale(); ++scale_y)
			{
				for (int x = 0; x < font_width(); ++x)
				{
					__type_color pixel_color = *(character_offset + byte_y * font_width() + x) & (0x1 << bit_y) ? color() : __color_BLACK;
					if (striked_out() && (y >= disabled_y && y < disabled_y + font_height_bytes()))
					{
						pixel_color = striked_out_color();
					}
					for (int scale_x = 0; scale_x < font_scale(); ++scale_x)
					{
						buffer[buffer_offset++] = swap_color(pixel_color);
					}
				}
			}
		}
	}
	set_DC_data();
	SPI_transmit(reinterpret_cast<const uint8_t*>(buffer), sizeof(buffer));
}

void ROBO_IPS_240x240_SPI::fill_rectangle(const __type_position x, const __type_position y, const __type_position width, const __type_position height, const __type_color color) 
{
	if (x < 0 || y < 0 || width <= 0 || height <= 0 || x >= __screen_width || y >= __screen_height || width > __screen_width - x || height > __screen_height - y)
	{
		return;
	}
	const int buffer_size = width * height;
	__type_color* buffer = new __type_color[buffer_size];
	const __type_color swapped_color = swap_color(color);
	for (int i = 0; i < buffer_size; ++i)
	{
		buffer[i] = swapped_color;
	}
	start_window(x, y, x + width - 1, y + height - 1);
	set_DC_data();
	SPI_transmit(reinterpret_cast<const uint8_t*>(buffer), buffer_size * sizeof(__type_color));
	delete[] buffer;
}

void ROBO_IPS_240x240_SPI::fill_screen(const __type_color color) 
{
	static constexpr auto __segments_x = 6;
	static constexpr auto __segments_y = 6;
	static constexpr auto __segment_width = __screen_width / __segments_x;
	static constexpr auto __segment_height = __screen_height / __segments_y;
	for (int x = 0; x < __segments_x; ++x)
	{
		for (int y = 0; y < __segments_y; ++y)
		{
			fill_rectangle(x * __segment_width, y * __segment_height, __segment_width, __segment_height, color);
		}
	}
}

void ROBO_IPS_240x240_SPI::off()
{
	set_DC_command();
	SPI_transmit_byte(__command_DISPOFF);
	set_BLK(ROBO_GPIO::__level::LOW);
}

void ROBO_IPS_240x240_SPI::on()
{
	set_DC_command();
	SPI_transmit_byte(__command_DISPON);
	set_BLK(ROBO_GPIO::__level::HIGH);
}

void ROBO_IPS_240x240_SPI::start_window(const __type_position x_start, const __type_position y_start, const __type_position x_end, const __type_position y_end)
{
	set_DC_command();
	SPI_transmit_byte(__command_CASET);
	set_DC_data();
	SPI_transmit_word(x_start + _x_start);
	SPI_transmit_word(x_end + _x_start);
	set_DC_command();
	SPI_transmit_byte(__command_RASET);
	set_DC_data();
	SPI_transmit_word(y_start + _y_start);
	SPI_transmit_word(y_end + _y_start);
	set_DC_command();
	SPI_transmit_byte(__command_RAMWR);
}

void ROBO_IPS_240x240_SPI::set_rotation(const uint8_t rotation)
{
	set_DC_command();
	SPI_transmit_byte(__command_MADCTL);
	set_DC_data();
	switch (rotation & 3)
	{
		case 1:
			{
				SPI_transmit_byte(__data_MADCTL_MY | __data_MADCTL_MV | __data_MADCTL_RGB);
				_y_start = _column_start;
				_x_start = _row_start;
				break;
			}
		case 2:
			{
				SPI_transmit_byte(__data_MADCTL_RGB);
				_x_start = 0;
				_y_start = 0;
				break;
			}
		case 3:
			{
				SPI_transmit_byte(__data_MADCTL_MX | __data_MADCTL_MV | __data_MADCTL_RGB);
				_x_start = 0;
				_y_start = 0;
				break;
			}
		default:
			{
				SPI_transmit_byte(__data_MADCTL_MX | __data_MADCTL_MY | __data_MADCTL_RGB);
				_x_start = _column_start;
				_y_start = _row_start;
				break;
			}
	}
}

const uint8_t ROBO_IPS_240x240_SPI::_initialization_commands_240x240[]{
	// 9 commands in list:
	9,
	// 1: Software reset, no args, w/delay
	ROBO_IPS_240x240_SPI::__command_SWRESET,
	ROBO_IPS_240x240_SPI::__mask_DELAY,
	150,
	// 2: Out of sleep mode, no args, w/delay
	ROBO_IPS_240x240_SPI::__command_SLPOUT,
	ROBO_IPS_240x240_SPI::__mask_DELAY,
	255,
	// 3: Set color mode, 1 arg + delay:
	ROBO_IPS_240x240_SPI::__command_COLMOD,
	1 + ROBO_IPS_240x240_SPI::__mask_DELAY,
	0x55,
	10,
	// 4: Memory access ctrl (directions), 1 arg:
	ROBO_IPS_240x240_SPI::__command_MADCTL,
	1,
	0x00,
	// 5: Column addr set, 4 args, no delay:
	ROBO_IPS_240x240_SPI::__command_CASET,
	4,
	0x00,
	ROBO_IPS_240x240_SPI::__240x240_XSTART,
	(ROBO_IPS_240x240_SPI::__screen_width + ROBO_IPS_240x240_SPI::__240x240_XSTART - 1) >> 8,
	(ROBO_IPS_240x240_SPI::__screen_width + ROBO_IPS_240x240_SPI::__240x240_XSTART - 1) & 0xFF,
	// 6: Row addr set, 4 args, no delay:
	ROBO_IPS_240x240_SPI::__command_RASET,
	4,  					
	0x00,
	ROBO_IPS_240x240_SPI::__240x240_YSTART,
	(ROBO_IPS_240x240_SPI::__screen_height + ROBO_IPS_240x240_SPI::__240x240_YSTART - 1) >> 8,
	(ROBO_IPS_240x240_SPI::__screen_height + ROBO_IPS_240x240_SPI::__240x240_YSTART - 1) & 0xFF,
	// 7: Inversion ON
	ROBO_IPS_240x240_SPI::__command_INVON,
	ROBO_IPS_240x240_SPI::__mask_DELAY, 
	10,
	// 8: Normal display on, no args, w/delay
	ROBO_IPS_240x240_SPI::__command_NORON,
	ROBO_IPS_240x240_SPI::__mask_DELAY,
	10,
	// 9: Main screen turn off, no args, w/delay
	ROBO_IPS_240x240_SPI::__command_DISPOFF,
	ROBO_IPS_240x240_SPI::__mask_DELAY,
	20
};
