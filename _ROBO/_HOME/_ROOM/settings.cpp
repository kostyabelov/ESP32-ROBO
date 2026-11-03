#include "settings.h"
#include <cmath>
#include <algorithm>
#include <esp_log.h>
#include "_ROBO/std.h"

ROBO_flag ROOM_settings::__fields::automatic_temperature;
ROBO_flag ROOM_settings::__fields::power_relay_mode;
ROBO_flag ROOM_settings::__fields::heating_mode;
ROBO_flag ROOM_settings::__fields::RS_state;
ROBO_flag ROOM_settings::__fields::RS_timer_enabled;
ROBO_flag ROOM_settings::__fields::RS_timer_hour_on;
ROBO_flag ROOM_settings::__fields::RS_timer_hour_off;
ROBO_flag ROOM_settings::__fields::light_state[__max_lights];

void ROOM_settings::correct_automatic_temperature()
{
	float& t = _data_3._automatic_temperature;
	if (!std::isfinite(t))
	{
		t = __automatic_temperature::minimal;
		return;
	}
	t = std::clamp(t, float(__automatic_temperature::minimal), float(__automatic_temperature::maximal));
	t = std::round(t * 2.0f) / 2.0f;
}

void ROOM_settings::correct_power_relay_mode()
{
	if (_data_3._power_relay_mode > __power_relay::max_mode)
	{
		_data_3._power_relay_mode = 0;
	}
	correct_max_heaters();
}

void ROOM_settings::correct_max_heaters()
{
	if (_data_3._max_heaters > __max_heaters)
	{
		_data_3._max_heaters = __max_heaters;
	}
	if (__power_relay::modes::heating == _data_3._power_relay_mode && 0 == _data_3._max_heaters)
	{
		_data_3._max_heaters = __max_heaters;
	}
	correct_heating_mode();
}

void ROOM_settings::correct_heating_mode()
{
	if (_data_3._max_heaters)
	{
		if (_data_3._heating_mode != __heating_modes::off && _data_3._heating_mode != __heating_modes::automatic && _data_3._heating_mode != __heating_modes::manual)
		{
			_data_3._heating_mode = __heating_modes::off;
		}
		if (__heating_modes::off == _data_3._heating_mode && _data_3._power_relay_mode != __power_relay::modes::heating)
		{
			_data_3._heating_mode = __heating_modes::manual;
		}
	}
	else
	{
		_data_3._heating_mode = __heating_modes::off;
	}
}

void ROOM_settings::correct_RS_name()
{
	if ('\0' == _data_3._RS_name[0])
	{
		zero_strncpy(__data_3::defaults::RS_name, _data_3._RS_name, __data_3::sizes::RS_name);
	}
}

void ROOM_settings::correct_RS_state()
{
	_data_3._RS_state = _data_3._RS_state && (__power_relay::modes::RS == _data_3._power_relay_mode);
}

void ROOM_settings::correct_RS_timer_hour_on()
{
	if (_data_3._RS_timer_hour_on > __RS_timer_max_hour)
	{
		_data_3._RS_timer_hour_on = __RS_timer_max_hour;
	}
}

void ROOM_settings::correct_RS_timer_hour_off()
{
	if (_data_3._RS_timer_hour_off > __RS_timer_max_hour)
	{
		_data_3._RS_timer_hour_off = __RS_timer_max_hour;
	}
}

void ROOM_settings::correct_lights_mode(uint8_t& mode)
{
	uint8_t pairs[4];
	pairs[0] = mode & (__bit_0 | __bit_1);
	pairs[1] = (mode >> 2) & (__bit_0 | __bit_1);
	pairs[2] = (mode >> 4) & (__bit_0 | __bit_1);
	pairs[3] = (mode >> 6) & (__bit_0 | __bit_1);
	if (pairs[3] != 0 || 0 == pairs[0] || (0 == pairs[1] && pairs[2] != 0) || (pairs[0] == pairs[1] && pairs[1] != 0) || (pairs[0] == pairs[2] && pairs[2] != 0) || (pairs[1] == pairs[2] && pairs[2] != 0))
	{
		mode = 0;
	}
}

void ROOM_settings::correct_lights_12_mode()
{
	correct_lights_mode(_data_3._lights_12_mode);
}

void ROOM_settings::correct_lights_23_mode()
{
	correct_lights_mode(_data_3._lights_23_mode);
}

void ROOM_settings::correct_lights_34_mode()
{
	correct_lights_mode(_data_3._lights_34_mode);
}

void ROOM_settings::correct_lights_timeout()
{
	if (_data_3._lights_timeout < __min_lights_timeout)
	{
		_data_3._lights_timeout = __min_lights_timeout;
	}
	if (_data_3._lights_timeout > __max_lights_timeout)
	{
		_data_3._lights_timeout = __max_lights_timeout;
	}
}

void ROOM_settings::correct_button_mode(const uint8_t button)
{
	if (button < __max_lights)
	{
		if (_data_3._button_mode[button] > __max_button_mode)
		{
			_data_3._button_mode[button] = __button_modes::_LOW;
		}
	}
	else
	{
		_data_3._button_mode[button] = __button_modes::_LOW;
	}
}

void ROOM_settings::correct_max_lights()
{
	if (_data_3._max_lights > __max_lights)
	{
		_data_3._max_lights = __max_lights;
	}
}

void ROOM_settings::correct_light_state(const uint8_t light)
{
	if (light < __max_lights)
	{
		_data_3._light_state[light] = _data_3._light_state[light] && (light < _data_3._max_lights);
	}
}

void ROOM_settings::correct_S_connection_change_delay()
{
	if (_data_3._S_connection_change_delay < __minimal_S_connection_change_delay)
	{
		_data_3._S_connection_change_delay = __minimal_S_connection_change_delay;
	}
	if (_data_3._S_connection_change_delay > __maximal_S_connection_change_delay)
	{
		_data_3._S_connection_change_delay = __maximal_S_connection_change_delay;
	}
}

const std::string ROOM_settings::MQTT_control_unit()
{
	return _data_3._MQTT_control_unit;
}

void ROOM_settings::set_MQTT_control_unit(const std::string& MQTT_control_unit)
{
	std::string last = _data_3._MQTT_control_unit;
	zero_strncpy(MQTT_control_unit, _data_3._MQTT_control_unit, __data_3::sizes::MQTT_control_unit);
	set_changed(last != _data_3._MQTT_control_unit);
}

float ROOM_settings::automatic_temperature()
{
	return _data_3._automatic_temperature;
}

void ROOM_settings::set_automatic_temperature(const float automatic_temperature)
{
	float last = _data_3._automatic_temperature;
	_data_3._automatic_temperature = automatic_temperature;
	correct_automatic_temperature();
	bool changed = last != _data_3._automatic_temperature;
	set_changed(changed, __fields::automatic_temperature);
}

void ROOM_settings::step_down_automatic_temperature()
{
	set_automatic_temperature(automatic_temperature() - __automatic_temperature::step);
}

void ROOM_settings::step_up_automatic_temperature()
{
	set_automatic_temperature(automatic_temperature() + __automatic_temperature::step);
}

uint8_t ROOM_settings::power_relay_mode()
{
	return _data_3._power_relay_mode;
}

void ROOM_settings::set_power_relay_mode(const uint8_t power_relay_mode)
{
	uint8_t last = _data_3._power_relay_mode;
	bool last_RS_state = _data_3._RS_state;
	_data_3._power_relay_mode = power_relay_mode;
	correct_power_relay_mode();
	correct_RS_state();
	bool changed = last != _data_3._power_relay_mode;
	bool RS_state_changed = last_RS_state != _data_3._RS_state;
	set_changed(changed, __fields::power_relay_mode);
	set_changed(RS_state_changed, __fields::RS_state);
	if (changed && __power_relay::modes::heating == _data_3._power_relay_mode)
	{
		_data_3._heating_mode = __heating_modes::off;
		correct_heating_mode();
	}
}

uint8_t ROOM_settings::max_heaters()
{
	return _data_3._max_heaters;
}

bool ROOM_settings::heating_enabled()
{
	return _data_3._max_heaters != 0;
}

void ROOM_settings::set_max_heaters(const uint8_t max_heaters)
{
	uint8_t last = _data_3._max_heaters;
	uint8_t last_heating_mode = _data_3._heating_mode;
	_data_3._max_heaters = max_heaters;
	correct_max_heaters();
	bool changed = last != _data_3._max_heaters;
	bool heating_mode_changed = last_heating_mode != _data_3._heating_mode;
	set_changed(changed);
	set_changed(heating_mode_changed, __fields::heating_mode);
}

uint8_t ROOM_settings::lights_12_mode()
{
	return _data_3._lights_12_mode;
}

void ROOM_settings::set_lights_12_mode(const uint8_t lights_mode)
{
	uint8_t last = _data_3._lights_12_mode;
	_data_3._lights_12_mode = lights_mode;
	correct_lights_12_mode();
	set_changed(last != _data_3._lights_12_mode);
}

uint8_t ROOM_settings::lights_23_mode()
{
	return _data_3._lights_23_mode;
}

void ROOM_settings::set_lights_23_mode(const uint8_t lights_mode)
{
	uint8_t last = _data_3._lights_23_mode;
	_data_3._lights_23_mode = lights_mode;
	correct_lights_23_mode();
	set_changed(last != _data_3._lights_23_mode);
}

uint8_t ROOM_settings::lights_34_mode()
{
	return _data_3._lights_34_mode;
}

void ROOM_settings::set_lights_34_mode(const uint8_t lights_mode)
{
	uint8_t last = _data_3._lights_34_mode;
	_data_3._lights_34_mode = lights_mode;
	correct_lights_34_mode();
	set_changed(last != _data_3._lights_34_mode);
}

ROBO_timer::__type ROOM_settings::lights_timeout()
{
	return _data_3._lights_timeout;
}

void ROOM_settings::set_lights_timeout(const ROBO_timer::__type lights_timeout)
{
	ROBO_timer::__type last = _data_3._lights_timeout;
	_data_3._lights_timeout = lights_timeout;
	correct_lights_timeout();
	set_changed(last != _data_3._lights_timeout);
}

uint8_t ROOM_settings::max_lights()
{
	return _data_3._max_lights;
}

bool ROOM_settings::light_exists(const uint8_t light)
{
	return light < _data_3._max_lights;
}

void ROOM_settings::set_max_lights(const uint8_t max_lights)
{
	uint8_t last = _data_3._max_lights;
	_data_3._max_lights = max_lights;
	correct_max_lights();
	bool changed = last != _data_3._max_lights;
	set_changed(changed);
	if (changed)
	{
		for (uint8_t light = 0; light < __max_lights; ++light)
		{
			set_light_state(light, light_state(light));
		}
	}
}

uint8_t ROOM_settings::heating_mode()
{
	return _data_3._heating_mode;
}

void ROOM_settings::set_heating_mode(const uint8_t heating_mode)
{
	uint8_t last = _data_3._heating_mode;
	_data_3._heating_mode = heating_mode;
	correct_heating_mode();
	bool changed = last != _data_3._heating_mode;
	set_changed(changed, __fields::heating_mode);
}

const std::string ROOM_settings::RS_name()
{
	return _data_3._RS_name;
}

void ROOM_settings::set_RS_name(const std::string& RS_name)
{
	std::string last = _data_3._RS_name;
	zero_strncpy(RS_name, _data_3._RS_name, __data_3::sizes::RS_name);
	correct_RS_name();
	bool changed = last != _data_3._RS_name;
	set_changed(changed);
}

bool ROOM_settings::RS_enabled()
{
	return __power_relay::modes::RS == _data_3._power_relay_mode;
}

bool ROOM_settings::RS_state()
{
	return _data_3._RS_state;
}

void ROOM_settings::set_RS_state(const bool RS_state, const bool timer)
{
	if (!RS_timer_enabled() || (RS_timer_enabled() && timer))
	{
		bool last = _data_3._RS_state;
		_data_3._RS_state = RS_state;
		correct_RS_state();
		bool changed = last != _data_3._RS_state;
		set_changed(changed, __fields::RS_state);
	}
}

void ROOM_settings::set_RS_state(const int RS_state)
{
	set_RS_state(toggle(RS_state, ROOM_settings::RS_state()));
}

bool ROOM_settings::RS_timer_enabled()
{
	return _data_3._RS_timer_enabled;
}

void ROOM_settings::set_RS_timer_enabled(const bool timer_enabled)
{
	bool last = _data_3._RS_timer_enabled;
	_data_3._RS_timer_enabled = timer_enabled;
	bool changed = last != _data_3._RS_timer_enabled;
	set_changed(changed, __fields::RS_timer_enabled);
}

void ROOM_settings::set_RS_timer_enabled(const int RS_timer_enabled)
{
	set_RS_timer_enabled(toggle(RS_timer_enabled, ROOM_settings::RS_timer_enabled()));
}

uint8_t ROOM_settings::RS_timer_hour_on()
{
	return _data_3._RS_timer_hour_on;
}

void ROOM_settings::set_RS_timer_hour_on(const uint8_t timer_hour_on)
{
	uint8_t last = _data_3._RS_timer_hour_on;
	_data_3._RS_timer_hour_on = timer_hour_on;
	correct_RS_timer_hour_on();
	bool changed = last != _data_3._RS_timer_hour_on;
	set_changed(changed, __fields::RS_timer_hour_on);
}

uint8_t ROOM_settings::RS_timer_hour_off()
{
	return _data_3._RS_timer_hour_off;
}

void ROOM_settings::set_RS_timer_hour_off(const uint8_t timer_hour_off)
{
	uint8_t last = _data_3._RS_timer_hour_off;
	_data_3._RS_timer_hour_off = timer_hour_off;
	correct_RS_timer_hour_off();
	bool changed = last != _data_3._RS_timer_hour_off;
	set_changed(changed, __fields::RS_timer_hour_off);
}

void ROOM_settings::step_RS_timer_hour_on_up()
{
	uint8_t hour = RS_timer_hour_on() + 1;
	if (hour > __RS_timer_max_hour)
	{
		hour = 0;
	}
	set_RS_timer_hour_on(hour);
}

void ROOM_settings::step_RS_timer_hour_on_down()
{
	uint8_t hour = RS_timer_hour_on();
	if (0 == hour)
	{
		hour = __RS_timer_max_hour;
	}
	else
	{
		--hour;
	}
	set_RS_timer_hour_on(hour);
}

void ROOM_settings::step_RS_timer_hour_off_up()
{
	uint8_t hour = RS_timer_hour_off() + 1;
	if (hour > __RS_timer_max_hour)
	{
		hour = 0;
	}
	set_RS_timer_hour_off(hour);
}

void ROOM_settings::step_RS_timer_hour_off_down()
{
	uint8_t hour = RS_timer_hour_off();
	if (0 == hour)
	{
		hour = __RS_timer_max_hour;
	}
	else
	{
		--hour;
	}
	set_RS_timer_hour_off(hour);
}

uint8_t ROOM_settings::button_mode(const uint8_t button)
{
	if (!(button < __max_lights))
	{
		return __button_modes::_LOW;
	}
	return _data_3._button_mode[button];
}

void ROOM_settings::set_button_mode(const uint8_t button, uint8_t button_mode)
{
	if (!(button < __max_lights))
	{
		return;
	}
	uint8_t last = _data_3._button_mode[button];
	_data_3._button_mode[button] = button_mode;
	correct_button_mode(button);
	set_changed(last != _data_3._button_mode[button]);
}

bool ROOM_settings::light_state(const uint8_t light)
{
	if (!(light < __max_lights))
	{
		return false;
	}
	return _data_3._light_state[light];
}

void ROOM_settings::set_light_state(const uint8_t light, bool light_state)
{
	if (!(light < __max_lights))
	{
		return;
	}
	bool last = _data_3._light_state[light];
	_data_3._light_state[light] = light_state;
	correct_light_state(light);
	bool changed = last != _data_3._light_state[light];
	set_changed(changed, __fields::light_state[light]);
}

void ROOM_settings::set_light_state(const uint8_t light, const int light_state)
{
	set_light_state(light, toggle(light_state, ROOM_settings::light_state(light)));
}

uint8_t ROOM_settings::S_connection_change_delay()
{
	return _data_3._S_connection_change_delay;
}

void ROOM_settings::set_S_connection_change_delay(const uint8_t S_connection_change_delay)
{
	uint8_t last = _data_3._S_connection_change_delay;
	_data_3._S_connection_change_delay = S_connection_change_delay;
	correct_S_connection_change_delay();
	bool changed = last != _data_3._S_connection_change_delay;
	set_changed(changed);
}

void ROOM_settings::correct_data()
{
	HOME_settings::correct_data();
	correct_automatic_temperature();
	correct_power_relay_mode();
	correct_RS_name();
	correct_RS_state();
	correct_RS_timer_hour_on();
	correct_RS_timer_hour_off();
	correct_lights_12_mode();
	correct_lights_23_mode();
	correct_lights_34_mode();
	for (uint8_t i = 0; i < __max_lights; ++i)
	{
		correct_button_mode(i);
	}
	correct_lights_timeout();
	correct_max_lights();
	for (uint8_t i = 0; i < __max_lights; ++i)
	{
		correct_light_state(i);
	}
	correct_S_connection_change_delay();
}

void ROOM_settings::process_raw()
{
	HOME_settings::process_raw();
}
