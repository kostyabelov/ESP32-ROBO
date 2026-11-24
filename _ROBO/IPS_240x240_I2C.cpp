#include "IPS_240x240_I2C.h"
#include <esp_log.h>

bool ROBO_IPS_240x240_I2C::detected()
{
	if (_detected)
	{
		_detected = ROBO_I2C::detect(ROBO_I2C::__address::IPS_240x240);
	}
	return _detected;
}

void ROBO_IPS_240x240_I2C::write_command(const uint8_t command, const uint8_t data_1, const uint8_t data_2)
{
	if (detected())
	{
		static constexpr auto __request_size = 3;
		static constexpr auto __response_size = 3;
		uint8_t request[__request_size] = {command, data_1, data_2};
		uint8_t response[__response_size] = {0xFF, 0, 0};
		while (true)
		{
			ROBO_I2C::write_read_data(_device, request, __request_size, response, __response_size);
			if (0 == response[0])
			{
				break;
			}
		}
		uint16_t range = response[1] + (response[2] << 8);
		_range_changed |= _range != range;
		_range = range;
	}
}

void ROBO_IPS_240x240_I2C::clear()
{
	write_command(__command_CLEAR, 0, 0);
}

void ROBO_IPS_240x240_I2C::NOP()
{
	write_command(__command_NOP, 0, 0);
}

bool ROBO_IPS_240x240_I2C::range_changed()
{
	bool result = _range_changed;
	_range_changed = {false};
	return result;
}

uint16_t ROBO_IPS_240x240_I2C::range() const
{
	return _range;
}

esp_err_t ROBO_IPS_240x240_I2C::initialize() 
{
	const esp_err_t err = ROBO_I2C::device(ROBO_I2C::__address::IPS_240x240, _device);
	if (err != ESP_OK)
	{
		return err;
	}
	write_command(__command_RESET, 0, 0);
	set_rotation(1);
	set_font(_font_6x8);
	set_font_scale(2);
	return ESP_OK;
}

void ROBO_IPS_240x240_I2C::process_raw() 
{
	NOP();
}

void ROBO_IPS_240x240_I2C::draw_character(const char character)
{
	write_command(__command_SET_PIXEL, position_X(), position_Y());
	uint8_t style = striked_out() ? __font_style_STRIKED_OUT : 0;
	write_command(__command_DRAW_CHARACTER, character, style);
}

void ROBO_IPS_240x240_I2C::automatic()
{
	write_command(__command_AUTOMATIC, 0, 0);
}

void ROBO_IPS_240x240_I2C::off()
{
	write_command(__command_OFF, 0, 0);
}

void ROBO_IPS_240x240_I2C::on()
{
	write_command(__command_ON, 0, 0);
}

void ROBO_IPS_240x240_I2C::set_color(const __type_color color)
{
	write_command(__command_SET_COLOR, (color & 0xFF00) >> 8, color & 0xFF);
}

void ROBO_IPS_240x240_I2C::set_font(__type_font font, const bool striked_out)
{
	bool changed = ROBO_IPS_240x240_I2C::font() != font;
	ROBO_IPS_240x240::set_font(font, striked_out);
	if (changed)
	{
		if (_font_12x16 == ROBO_IPS_240x240::font())
		{
			write_command(__command_SET_FONT, 1, 0);
		}
		else if (_font_3x8_RSSI == ROBO_IPS_240x240::font())
		{
			write_command(__command_SET_FONT, 2, 0);
		}
		else if (_font_6x8_special == ROBO_IPS_240x240::font())
		{
			write_command(__command_SET_FONT, 3, 0);
		}
		else
		{
			write_command(__command_SET_FONT, 0, 0);
		}
	}
}

void ROBO_IPS_240x240_I2C::set_font_scale(const uint8_t font_scale)
{
	bool changed = ROBO_IPS_240x240_I2C::font_scale() != font_scale;
	ROBO_IPS_240x240::set_font_scale(font_scale);
	if (changed)
	{
		write_command(__command_SET_SCALE, font_scale, 0);
	}
}

void ROBO_IPS_240x240_I2C::set_striked_out_color(const __type_color striked_out_color)
{
	ROBO_IPS_240x240::set_striked_out_color(striked_out_color);
	write_command(__command_SET_STRIKED_OUT_COLOR, (striked_out_color & 0xFF00) >> 8, striked_out_color & 0xFF);
}

void ROBO_IPS_240x240_I2C::set_rotation(const uint8_t rotation)
{
	write_command(__command_SET_ROTATION, rotation, 0);
}

void ROBO_IPS_240x240_I2C::set_mode(const uint8_t mode)
{
	switch (mode)
	{
		case __mode_OFF:
			{
				off();
				break;
			}
		case __mode_ON:
			{
				on();
				break;
			}
		case __mode_AUTOMATIC:
			{
				automatic();
				break;
			}
	}
}

void ROBO_IPS_240x240_I2C::set_detect_range(const uint16_t detect_range)
{
	write_command(__command_SET_DETECT_RANGE, detect_range & 0x00FF, (detect_range & 0xFF00) >> 8);
}

void ROBO_IPS_240x240_I2C::set_delay(const uint8_t delay)
{
	write_command(__command_SET_DELAY, delay, 0);
}
