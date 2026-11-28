#include "IPS_240x240_I2C.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <esp_log.h>

esp_err_t ROBO_IPS_240x240_I2C::write_command(const uint8_t command, const uint8_t data_1, const uint8_t data_2)
{
	if (!_online)
	{
		return ESP_ERR_INVALID_STATE;
	}
	const bool long_wait = command == __command_RESET || _last_accepted_command == __command_RESET || _last_accepted_command == __command_CLEAR;
	const ROBO_timer::__type deadline = ROBO_timer::millis() + (long_wait ? __longwait_timeout_millis : __timeout_millis);
	const uint8_t request[]{command, data_1, data_2};
	uint8_t response[3]{};
	esp_err_t err{};
	for (;;)
	{
		err = ROBO_I2C::write_read_data(_device, request, sizeof(request), response, sizeof(response));
		if (err != ESP_OK)
		{
			break;
		}
		if (response[0] == __status_ok)
		{
			const uint16_t range = response[1] | (uint16_t(response[2]) << 8);
			_range_changed |= _range != range;
			_range = range;
			_last_accepted_command = command;
			return ESP_OK;
		}
		if (response[0] != __status_busy)
		{
			err = ESP_ERR_INVALID_RESPONSE;
			break;
		}
		vTaskDelay(__DELAY_BUSY);
		if (ROBO_timer::millis() >= deadline)
		{
			err = ESP_ERR_TIMEOUT;
			break;
		}
	}
	_online = false;
	ESP_LOGW(__TAG, "Command 0x%02x failed: %s", static_cast<unsigned>(command), esp_err_to_name(err));
	return err;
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
	const bool result = _range_changed;
	_range_changed = false;
	return result;
}

uint16_t ROBO_IPS_240x240_I2C::range() const
{
	return _range;
}

esp_err_t ROBO_IPS_240x240_I2C::initialize()
{
	ROBO_IPS_240x240::set_font(_font_6x8);
	ROBO_IPS_240x240::set_font_scale(2);
	_online = false;
	if (_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(ROBO_I2C::__address::IPS_240x240, _device);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	_online = true;
	_last_accepted_command = __command_NOP;
	esp_err_t err = write_command(__command_RESET, 0, 0);
	if (err != ESP_OK)
	{
		return err;
	}
	err = write_command(__command_SET_ROTATION, 1, 0);
	if (err != ESP_OK)
	{
		return err;
	}
	err = write_command(__command_SET_FONT, 0, 0);
	if (err != ESP_OK)
	{
		return err;
	}
	return write_command(__command_SET_SCALE, 2, 0);
}

void ROBO_IPS_240x240_I2C::process_raw() 
{
	NOP();
}

void ROBO_IPS_240x240_I2C::draw_character(const char character)
{
	const auto x = position_X();
	const auto y = position_Y();
	if (x < 0 || y < 0 || x >= __screen_width || y >= __screen_height || font_width_scaled() > __screen_width - x || font_height_scaled() > __screen_height - y)
	{
		return;
	}
	write_command(__command_SET_PIXEL, position_X(), position_Y());
	const uint8_t style = striked_out() ? __font_style_STRIKED_OUT : 0;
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
	ROBO_IPS_240x240::set_color(color);
	write_command(__command_SET_COLOR, (color & 0xFF00) >> 8, color & 0xFF);
}

void ROBO_IPS_240x240_I2C::set_font(__type_font font, const bool striked_out)
{
	const bool changed = ROBO_IPS_240x240_I2C::font() != font;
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
	if (font_scale < 1 || font_scale > __max_font_scale)
	{
		return;
	}
	const bool changed = ROBO_IPS_240x240_I2C::font_scale() != font_scale;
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
