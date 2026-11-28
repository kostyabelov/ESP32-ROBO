#include "parameter.h"

void ROBO_DISPLAY_parameter::clear()
{
	if (_update)
	{
		if (_configuration._header._length > 0)
		{
			_IPS_240x240.set_font(_configuration._header._font);
			_IPS_240x240.set_font_scale(_configuration._header._font_scale);
			_IPS_240x240.set_position(_configuration._header._position_X, _configuration._header._position_Y);
			for (int i = 0; i < _configuration._header._length; ++i)
			{
				_IPS_240x240.print(_configuration._header._character_zero);
			}
		}
		if (_configuration._value._length > 0)
		{
			_IPS_240x240.set_font(_configuration._value._font);
			_IPS_240x240.set_font_scale(_configuration._value._font_scale);
			_IPS_240x240.set_position(_configuration._value._position_X, _configuration._value._position_Y);
			for (int i = 0; i < _configuration._value._length; ++i)
			{
				_IPS_240x240.print(_configuration._value._character_zero);
			}
		}
	}
}

void ROBO_DISPLAY_parameter::display_header()
{
	if (_configuration._header._length == 0)
	{
		_header_changed = false;
		return;
	}
	if (_header_changed || _update)
	{
		_IPS_240x240.set_font(_configuration._header._font, _configuration._disabled);
		_IPS_240x240.set_font_scale(_configuration._header._font_scale);
		_IPS_240x240.set_position(_configuration._header._position_X, _configuration._header._position_Y);
		_IPS_240x240.set_color(_configuration._header._color);
		std::string text = _configuration._header._text.substr(0, _configuration._header._length);
		text.resize(_configuration._header._length, _configuration._header._character_zero);
		_IPS_240x240.print(text);
		_header_changed = false;
	}
}

void ROBO_DISPLAY_parameter::display_value()
{
	if (_configuration._value._length == 0)
	{
		_value_changed = false;
		return;
	}
	if (_value_changed || _update)
	{
		_IPS_240x240.set_font(_configuration._value._font, _configuration._disabled);
		_IPS_240x240.set_font_scale(_configuration._value._font_scale);
		_IPS_240x240.set_position(_configuration._value._position_X, _configuration._value._position_Y);
		if (_configuration._value._text)
		{
			_IPS_240x240.set_color(_configuration._value._color);
			std::string text = _configuration._value._text->substr(0, _configuration._value._length);
			text.resize(_configuration._value._length, _configuration._value._character_zero);
			_IPS_240x240.print(text);
		}
		else
		{
			_IPS_240x240.set_color(_configuration._value._color_none);
			for (int i = 0; i < _configuration._value._length; ++i)
			{
				_IPS_240x240.print(_configuration._value._character_none);
			}
		}
		_value_changed = false;
	}
}

void ROBO_DISPLAY_parameter::set_visible(const bool visible)
{
	if (visible != _configuration._visible)
	{
		_configuration._visible = visible;
		_update = true;
	}
}

void ROBO_DISPLAY_parameter::set_disabled(const bool disabled)
{
	if (disabled != _configuration._disabled)
	{
		_configuration._disabled = disabled;
		_update = true;
	}
}

void ROBO_DISPLAY_parameter::process_raw()
{
	if (_configuration._visible)
	{
		display_header();
		display_value();
	}
	else
	{
		clear();
	}
	_update = false;
}
