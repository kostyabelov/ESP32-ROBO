#include "power.h"

void CONTROL_DISPLAY_power::clear()
{
	_IPS_240x240.set_font(ROBO_IPS_240x240::_font_6x8);
	_IPS_240x240.set_color(ROBO_IPS_240x240::__color_WHITE);
	_IPS_240x240.set_position(_cursor_X, _cursor_Y);
	_IPS_240x240.print(__space);
	_IPS_240x240.print(__space);
	_IPS_240x240.print(__space);
	_IPS_240x240.print(__space);
	_IPS_240x240.print(__space);
	_IPS_240x240.print(__space);
}

void CONTROL_DISPLAY_power::display_header()
{
	_IPS_240x240.set_font(ROBO_IPS_240x240::_font_6x8);
	_IPS_240x240.set_color(ROBO_IPS_240x240::__color_WHITE);
	_IPS_240x240.set_position(_cursor_X, _cursor_Y);
	_IPS_240x240.print(_header.c_str());
}

void CONTROL_DISPLAY_power::display_value()
{
	_IPS_240x240.set_font(ROBO_IPS_240x240::_font_6x8);
	_IPS_240x240.set_color(ROBO_IPS_240x240::__color_WHITE);
	_IPS_240x240.set_position(_cursor_X + __value_offset_X, _cursor_Y);
	int16_t voltage = _power_control.voltage(_channel);
	if (-1 == voltage)
	{
		snprintf(_text, __text_size, __no_data);
	}
	else
	{
		snprintf(_text, __text_size, "%03d", voltage);
	}
	_IPS_240x240.print(_text);
}

esp_err_t CONTROL_DISPLAY_power::initialize()
{
	display_header();
	display_value();
	return ESP_OK;
}

void CONTROL_DISPLAY_power::process_raw()
{
	display_value();
}
