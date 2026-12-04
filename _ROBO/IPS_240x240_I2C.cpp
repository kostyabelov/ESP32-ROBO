#include "IPS_240x240_I2C.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <esp_log.h>

esp_err_t ROBO_IPS_240x240_I2C::write_command(const uint8_t command, const uint8_t data_1, const uint8_t data_2)
{
	if (!m_online)
	{
		return ESP_ERR_INVALID_STATE;
	}
	const bool long_wait = command == COMMAND_RESET || m_last_accepted_command == COMMAND_RESET || m_last_accepted_command == COMMAND_CLEAR;
	const ROBO_timer::tick_t deadline = ROBO_timer::millis() + (long_wait ? LONGWAIT_TIMEOUT_MILLIS : TIMEOUT_MILLIS);
	const uint8_t request[]{command, data_1, data_2};
	uint8_t response[3]{};
	esp_err_t err{};
	for (;;)
	{
		err = ROBO_I2C::write_read_data(m_device, request, sizeof(request), response, sizeof(response));
		if (err != ESP_OK)
		{
			break;
		}
		if (response[0] == STATUS_OK)
		{
			const uint16_t range = response[1] | (uint16_t(response[2]) << 8);
			m_range_changed |= m_range != range;
			m_range = range;
			m_last_accepted_command = command;
			return ESP_OK;
		}
		if (response[0] != STATUS_BUSY)
		{
			err = ESP_ERR_INVALID_RESPONSE;
			break;
		}
		vTaskDelay(DELAY_BUSY);
		if (ROBO_timer::millis() >= deadline)
		{
			err = ESP_ERR_TIMEOUT;
			break;
		}
	}
	m_online = false;
	ESP_LOGW(TAG, "Command 0x%02x failed: %s", static_cast<unsigned>(command), esp_err_to_name(err));
	return err;
}

void ROBO_IPS_240x240_I2C::clear()
{
	write_command(COMMAND_CLEAR, 0, 0);
}

void ROBO_IPS_240x240_I2C::NOP()
{
	write_command(COMMAND_NOP, 0, 0);
}

bool ROBO_IPS_240x240_I2C::range_changed()
{
	const bool result = m_range_changed;
	m_range_changed = false;
	return result;
}

uint16_t ROBO_IPS_240x240_I2C::range() const
{
	return m_range;
}

esp_err_t ROBO_IPS_240x240_I2C::initialize()
{
	ROBO_IPS_240x240::set_font(FONT_6X8);
	ROBO_IPS_240x240::set_font_scale(2);
	m_online = false;
	if (m_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(ROBO_I2C::ADDRESS::IPS_240X240, m_device);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	m_online = true;
	m_last_accepted_command = COMMAND_NOP;
	esp_err_t err = write_command(COMMAND_RESET, 0, 0);
	if (err != ESP_OK)
	{
		return err;
	}
	err = write_command(COMMAND_SET_ROTATION, 1, 0);
	if (err != ESP_OK)
	{
		return err;
	}
	err = write_command(COMMAND_SET_FONT, 0, 0);
	if (err != ESP_OK)
	{
		return err;
	}
	return write_command(COMMAND_SET_SCALE, 2, 0);
}

void ROBO_IPS_240x240_I2C::process_raw() 
{
	NOP();
}

void ROBO_IPS_240x240_I2C::draw_character(const char character)
{
	const auto x = position_X();
	const auto y = position_Y();
	if (x < 0 || y < 0 || x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT || font_width_scaled() > SCREEN_WIDTH - x || font_height_scaled() > SCREEN_HEIGHT - y)
	{
		return;
	}
	write_command(COMMAND_SET_PIXEL, position_X(), position_Y());
	const uint8_t style = striked_out() ? FONT_STYLE_STRIKED_OUT : 0;
	write_command(COMMAND_DRAW_CHARACTER, character, style);
}

void ROBO_IPS_240x240_I2C::automatic()
{
	write_command(COMMAND_AUTOMATIC, 0, 0);
}

void ROBO_IPS_240x240_I2C::off()
{
	write_command(COMMAND_OFF, 0, 0);
}

void ROBO_IPS_240x240_I2C::on()
{
	write_command(COMMAND_ON, 0, 0);
}

void ROBO_IPS_240x240_I2C::set_color(const color_t color)
{
	ROBO_IPS_240x240::set_color(color);
	write_command(COMMAND_SET_COLOR, (color & 0xFF00) >> 8, color & 0xFF);
}

void ROBO_IPS_240x240_I2C::set_font(font_t font, const bool striked_out)
{
	const bool changed = ROBO_IPS_240x240_I2C::font() != font;
	ROBO_IPS_240x240::set_font(font, striked_out);
	if (changed)
	{
		if (FONT_12X16 == ROBO_IPS_240x240::font())
		{
			write_command(COMMAND_SET_FONT, 1, 0);
		}
		else if (FONT_3X8_RSSI == ROBO_IPS_240x240::font())
		{
			write_command(COMMAND_SET_FONT, 2, 0);
		}
		else if (FONT_6X8_SPECIAL == ROBO_IPS_240x240::font())
		{
			write_command(COMMAND_SET_FONT, 3, 0);
		}
		else
		{
			write_command(COMMAND_SET_FONT, 0, 0);
		}
	}
}

void ROBO_IPS_240x240_I2C::set_font_scale(const uint8_t font_scale)
{
	if (font_scale < 1 || font_scale > MAX_FONT_SCALE)
	{
		return;
	}
	const bool changed = ROBO_IPS_240x240_I2C::font_scale() != font_scale;
	ROBO_IPS_240x240::set_font_scale(font_scale);
	if (changed)
	{
		write_command(COMMAND_SET_SCALE, font_scale, 0);
	}
}

void ROBO_IPS_240x240_I2C::set_striked_out_color(const color_t striked_out_color)
{
	ROBO_IPS_240x240::set_striked_out_color(striked_out_color);
	write_command(COMMAND_SET_STRIKED_OUT_COLOR, (striked_out_color & 0xFF00) >> 8, striked_out_color & 0xFF);
}

void ROBO_IPS_240x240_I2C::set_rotation(const uint8_t rotation)
{
	write_command(COMMAND_SET_ROTATION, rotation, 0);
}

void ROBO_IPS_240x240_I2C::set_mode(const uint8_t mode)
{
	switch (mode)
	{
		case MODE_OFF:
			{
				off();
				break;
			}
		case MODE_ON:
			{
				on();
				break;
			}
		case MODE_AUTOMATIC:
			{
				automatic();
				break;
			}
	}
}

void ROBO_IPS_240x240_I2C::set_detect_range(const uint16_t detect_range)
{
	write_command(COMMAND_SET_DETECT_RANGE, detect_range & 0x00FF, (detect_range & 0xFF00) >> 8);
}

void ROBO_IPS_240x240_I2C::set_delay(const uint8_t delay)
{
	write_command(COMMAND_SET_DELAY, delay, 0);
}
