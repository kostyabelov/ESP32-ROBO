#include "settings.h"

ROBO_flag HOME_settings::__fields::display_mode;
ROBO_flag HOME_settings::__fields::display_detect_range;
ROBO_flag HOME_settings::__fields::display_delay;

void HOME_settings::correct_display_mode()
{
	if (_data._display_mode != __display_modes::off && _data._display_mode != __display_modes::on && _data._display_mode != __display_modes::automatic)
	{
		_data._display_mode = __display_modes::off;
	}
}

void HOME_settings::correct_display_detect_range()
{
	if (_data._display_detect_range < __minimal_display_detect_range)
	{
		_data._display_detect_range = __minimal_display_detect_range;
	}
	if (_data._display_detect_range > __maximal_display_detect_range)
	{
		_data._display_detect_range = __maximal_display_detect_range;
	}
}

void HOME_settings::correct_display_delay()
{
	if (_data._display_delay < __minimal_display_delay)
	{
		_data._display_delay = __minimal_display_delay;
	}
	if (_data._display_delay > __maximal_display_delay)
	{
		_data._display_delay = __maximal_display_delay;
	}
}

const std::string HOME_settings::MQTT_WST_unit()
{
	return _data._MQTT_WST_unit;
}

void HOME_settings::set_MQTT_WST_unit(const std::string& MQTT_WST_unit)
{
	const std::string last = _data._MQTT_WST_unit;
	zero_strncpy(MQTT_WST_unit, _data._MQTT_WST_unit, __data::sizes::MQTT_WST_unit);
	set_changed(last != _data._MQTT_WST_unit);
}

uint8_t HOME_settings::display_mode()
{
	return _data._display_mode;
}

void HOME_settings::set_display_mode(const uint8_t display_mode)
{
	const uint8_t last = _data._display_mode;
	_data._display_mode = display_mode;
	correct_display_mode();
	const bool changed = last != _data._display_mode;
	set_changed(changed, __fields::display_mode);
}

void HOME_settings::toggle_display_mode()
{
	set_display_mode(display_mode() + 1);
}

uint16_t HOME_settings::display_detect_range()
{
	return _data._display_detect_range;
}

void HOME_settings::set_display_detect_range(const uint16_t display_detect_range)
{
	const uint16_t last = _data._display_detect_range;
	_data._display_detect_range = display_detect_range;
	correct_display_detect_range();
	const bool changed = last != _data._display_detect_range;
	set_changed(changed, __fields::display_detect_range);
}

uint8_t HOME_settings::display_delay()
{
	return _data._display_delay;
}

void HOME_settings::set_display_delay(const uint8_t display_delay)
{
	const uint8_t last = _data._display_delay;
	_data._display_delay = display_delay;
	correct_display_delay();
	const bool changed = last != _data._display_delay;
	set_changed(changed, __fields::display_delay);
}

void HOME_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_display_mode();
	correct_display_detect_range();
	correct_display_delay();
}
