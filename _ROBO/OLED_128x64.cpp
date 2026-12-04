#include "OLED_128x64.h"

void ROBO_OLED_128x64::clear_area(const uint8_t start_column, const uint8_t start_page, const uint8_t end_column, const uint8_t end_page, const uint8_t mask)
{
	if (m_driver == DRIVER::SH1106)
	{
		uint8_t column = start_column;
		for (uint8_t page = start_page; page <= end_page; ++page)
		{
			write_command(COMMANDS::SH1106::PAGE_0 + page);
			write_command(COMMANDS::SH1106::LOWER_COLUMN + (column & 0x0f));
			write_command(COMMANDS::SH1106::HIGHER_COLUMN + ((column & 0xf0) >> 4));
			for (uint16_t i = 0; i < (end_column - start_column + 1); ++i)
			{
				write_data(mask);
			}
			write_command(COMMANDS::SH1106::END);
		}
	}
	else
	{
		write_command(COMMANDS::ADDRESSING::COLUMN_ADDRESS, start_column, end_column);
		write_command(COMMANDS::ADDRESSING::PAGE_ADDRESS, start_page, end_page);
		for (uint16_t i = 0; i < (end_column - start_column + 1) * (end_page - start_page + 1); ++i)
		{
			write_data(mask);
		}
	}
}

void ROBO_OLED_128x64::set_next_position_X()
{
	m_position_X += font_width();
}

void ROBO_OLED_128x64::write_command(const uint8_t command)
{
	if (m_detected)
	{
		static constexpr const ROBO_I2C::__type_size BUFFER_SIZE = 2;
		ROBO_I2C::__type_data buffer[BUFFER_SIZE]{
			COMMAND,
			command
		};
		_I2C.write_data(m_device, buffer, BUFFER_SIZE);
	}
}

void ROBO_OLED_128x64::write_command(const uint8_t command, const uint8_t data)
{
	if (m_detected)
	{
		static constexpr const ROBO_I2C::__type_size BUFFER_SIZE = 3;
		ROBO_I2C::__type_data buffer[BUFFER_SIZE]{
			COMMAND,
			command,
			data
		};
		_I2C.write_data(m_device, buffer, BUFFER_SIZE);
	}
}

void ROBO_OLED_128x64::write_command(const uint8_t command, const uint8_t data_1, const uint8_t data_2)
{
	if (m_detected)
	{
		static constexpr const ROBO_I2C::__type_size BUFFER_SIZE = 4;
		ROBO_I2C::__type_data buffer[BUFFER_SIZE]{
			COMMAND,
			command,
			data_1,
			data_2
		};
		_I2C.write_data(m_device, buffer, BUFFER_SIZE);
	}
}

void ROBO_OLED_128x64::write_data(const uint8_t data)
{
	if (m_detected)
	{
		static constexpr const ROBO_I2C::__type_size BUFFER_SIZE = 2;
		ROBO_I2C::__type_data buffer[BUFFER_SIZE]{
			DATA,
			data
		};
		_I2C.write_data(m_device, buffer, BUFFER_SIZE);
	}
}

void ROBO_OLED_128x64::write_data(const uint8_t* data, const uint8_t size)
{
	if (m_detected)
	{
		_I2C.write_1_data(m_device, DATA, data, size);
	}
}

void ROBO_OLED_128x64::initialize(const ROBO_I2C::address_t address, const uint8_t driver)
{
	m_address = address;
	m_driver = driver;
	_I2C.device(m_address, m_device);
	m_detected = _I2C.detect(m_address);
	write_command(COMMANDS::DISPLAY_OFF);
	write_command(COMMANDS::DC_DC_MODE, 0x8B);
	write_command(COMMANDS::SET_DISPLAY_CLOCK_DIV, 0x80);
	write_command(COMMANDS::SET_MULTIPLEX, 0x3F);
	write_command(COMMANDS::SET_DISPLAY_OFFSET, 0x00);
	write_command(COMMANDS::SET_START_LINE | 0x00);
	write_command(COMMANDS::MEMORY_MODE, 0x00);
	write_command(COMMANDS::SEG_REMAP | 0x01);
	write_command(COMMANDS::COM_SCAN_DEC);
	write_command(COMMANDS::SET_CONTRAST, 0xFF);
	write_command(COMMANDS::SET_PRECHARGE, 0xFF);
	write_command(COMMANDS::SET_VCOM_DESELECT, 0x40);
	write_command(COMMANDS::DISPLAY_ALL_ON_RESUME);
	write_command(COMMANDS::NORMAL_DISPLAY);
	clear();
}

uint16_t ROBO_OLED_128x64::width() const
{
	return WIDTH;
}

uint16_t ROBO_OLED_128x64::height() const
{
	return HEIGHT;
}

void ROBO_OLED_128x64::off()
{
	write_command(COMMANDS::DISPLAY_OFF);
}

void ROBO_OLED_128x64::on()
{
	write_command(COMMANDS::DISPLAY_ON);
}

void ROBO_OLED_128x64::clear()
{
	clear_area(0, 0, m_driver == DRIVER::SH1106 ? SH1106_MAX_COLUMN: m_max_column, m_max_page);
}

void ROBO_OLED_128x64::set_position(const uint16_t position_X, const uint16_t position_Y)
{
	ROBO_display::set_position(position_X * font_width(), position_Y * font_height_bytes());
}

void ROBO_OLED_128x64::draw_character(const char character)
{
	const uint8_t* offset = font_character_offset(character);
	if (offset == nullptr)
	{
		return;
	}
	if (DRIVER::SH1106 == m_driver)
	{
		uint8_t column = position_X() + 2;
		for (uint8_t page = 0; page < font_height_bytes(); ++page)
		{
			write_command(COMMANDS::SH1106::PAGE_0 + position_Y() + page);
			write_command(COMMANDS::SH1106::LOWER_COLUMN + (column & 0x0f));
			write_command(COMMANDS::SH1106::HIGHER_COLUMN + ((column & 0xf0) >> 4));
			uint8_t data[font_width()];
			for (uint8_t i = 0; i < font_width(); ++i)
			{
				data[i] = *(offset + font_width() * page + i);
				if (font_striked_out())
				{
					data[i] |= STRIKED_MASK;
				}
			}
			write_data(data, font_width());
			write_command(COMMANDS::SH1106::END, false);
		}
	}
	else
	{
		write_command(COMMANDS::ADDRESSING::COLUMN_ADDRESS, position_X() * font_width(), position_X() * font_width() + font_width() - 1);
		write_command(COMMANDS::ADDRESSING::PAGE_ADDRESS, position_Y(), position_Y() + font_height_bytes() - 1);
		uint8_t data[font_width() * font_height_bytes()];
		for (int i = 0; i < font_width() * font_height_bytes(); ++i)
		{
			data[i] = *(font_character_offset(character) + i);
			if (_font_striked_out)
			{
				data[i] |= STRIKED_MASK;
			}
		}
		write_data(data, font_width() * font_height_bytes());
	}
}
