#include "settings.h"
#include <cmath>
#include <algorithm>
#include "_ROBO/std.h"

ROBO_flag ROOM_settings::__fields::automatic_temperature;
ROBO_flag ROOM_settings::__fields::power_relay_mode;
ROBO_flag ROOM_settings::__fields::heating_mode;
ROBO_flag ROOM_settings::__fields::RS_state;
ROBO_flag ROOM_settings::__fields::RS_timer_enabled;
ROBO_flag ROOM_settings::__fields::RS_timer_hour_on;
ROBO_flag ROOM_settings::__fields::RS_timer_hour_off;
ROBO_flag ROOM_settings::__fields::light_state[MAX_LIGHTS];

void ROOM_settings::correct_automatic_temperature()
{
	float& t = data_3_.automatic_temperature_;
	if (!std::isfinite(t))
	{
		t = AUTOMATIC_TEMPERATURE::MINIMAL;
		return;
	}
	t = std::clamp(t, float(AUTOMATIC_TEMPERATURE::MINIMAL), float(AUTOMATIC_TEMPERATURE::MAXIMAL));
	t = std::round(t * 2.0f) / 2.0f;
}

void ROOM_settings::correct_power_relay_mode()
{
	if (data_3_.power_relay_mode_ > POWER_RELAY::MAX_MODE)
	{
		data_3_.power_relay_mode_ = 0;
	}
	correct_max_heaters();
}

void ROOM_settings::correct_max_heaters()
{
	if (data_3_.max_heaters_ > MAX_HEATERS)
	{
		data_3_.max_heaters_ = MAX_HEATERS;
	}
	if (POWER_RELAY::MODES::HEATING == data_3_.power_relay_mode_ && 0 == data_3_.max_heaters_)
	{
		data_3_.max_heaters_ = MAX_HEATERS;
	}
	correct_heating_mode();
}

void ROOM_settings::correct_heating_mode()
{
	if (data_3_.max_heaters_)
	{
		if (data_3_.heating_mode_ != HEATING_MODES::OFF && data_3_.heating_mode_ != HEATING_MODES::AUTOMATIC && data_3_.heating_mode_ != HEATING_MODES::MANUAL)
		{
			data_3_.heating_mode_ = HEATING_MODES::OFF;
		}
		if (HEATING_MODES::OFF == data_3_.heating_mode_ && data_3_.power_relay_mode_ != POWER_RELAY::MODES::HEATING)
		{
			data_3_.heating_mode_ = HEATING_MODES::MANUAL;
		}
	}
	else
	{
		data_3_.heating_mode_ = HEATING_MODES::OFF;
	}
}

void ROOM_settings::correct_RS_name()
{
	if ('\0' == data_3_.RS_name_[0])
	{
		zero_strncpy(__data_3::DEFAULTS::RS_NAME, data_3_.RS_name_, __data_3::SIZES::RS_NAME);
	}
}

void ROOM_settings::correct_RS_state()
{
	data_3_.RS_state_ = data_3_.RS_state_ && (POWER_RELAY::MODES::RS == data_3_.power_relay_mode_);
}

void ROOM_settings::correct_RS_timer_hour_on()
{
	if (data_3_.RS_timer_hour_on_ > RS_TIMER_MAX_HOUR)
	{
		data_3_.RS_timer_hour_on_ = RS_TIMER_MAX_HOUR;
	}
}

void ROOM_settings::correct_RS_timer_hour_off()
{
	if (data_3_.RS_timer_hour_off_ > RS_TIMER_MAX_HOUR)
	{
		data_3_.RS_timer_hour_off_ = RS_TIMER_MAX_HOUR;
	}
}

void ROOM_settings::correct_lights_mode(uint8_t& mode)
{
	uint8_t pairs[4];
	pairs[0] = mode & (BIT_0 | BIT_1);
	pairs[1] = (mode >> 2) & (BIT_0 | BIT_1);
	pairs[2] = (mode >> 4) & (BIT_0 | BIT_1);
	pairs[3] = (mode >> 6) & (BIT_0 | BIT_1);
	if (pairs[3] != 0 || 0 == pairs[0] || (0 == pairs[1] && pairs[2] != 0) || (pairs[0] == pairs[1] && pairs[1] != 0) || (pairs[0] == pairs[2] && pairs[2] != 0) || (pairs[1] == pairs[2] && pairs[2] != 0))
	{
		mode = 0;
	}
}

void ROOM_settings::correct_lights_12_mode()
{
	correct_lights_mode(data_3_.lights_12_mode_);
}

void ROOM_settings::correct_lights_23_mode()
{
	correct_lights_mode(data_3_.lights_23_mode_);
}

void ROOM_settings::correct_lights_34_mode()
{
	correct_lights_mode(data_3_.lights_34_mode_);
}

void ROOM_settings::correct_lights_timeout()
{
	if (data_3_.lights_timeout_ < MIN_LIGHTS_TIMEOUT)
	{
		data_3_.lights_timeout_ = MIN_LIGHTS_TIMEOUT;
	}
	if (data_3_.lights_timeout_ > MAX_LIGHTS_TIMEOUT)
	{
		data_3_.lights_timeout_ = MAX_LIGHTS_TIMEOUT;
	}
}

void ROOM_settings::correct_button_mode(const uint8_t button)
{
	if (button < MAX_LIGHTS)
	{
		if (data_3_.button_mode_[button] > MAX_BUTTON_MODE)
		{
			data_3_.button_mode_[button] = BUTTON_MODES::LOW;
		}
	}
}

void ROOM_settings::correct_max_lights()
{
	if (data_3_.max_lights_ > MAX_LIGHTS)
	{
		data_3_.max_lights_ = MAX_LIGHTS;
	}
}

void ROOM_settings::correct_light_state(const uint8_t light)
{
	if (light < MAX_LIGHTS)
	{
		data_3_.light_state_[light] = data_3_.light_state_[light] && (light < data_3_.max_lights_);
	}
}

void ROOM_settings::correct_S_connection_change_delay()
{
	if (data_3_.S_connection_change_delay_ < MINIMAL_S_CONNECTION_CHANGE_DELAY)
	{
		data_3_.S_connection_change_delay_ = MINIMAL_S_CONNECTION_CHANGE_DELAY;
	}
	if (data_3_.S_connection_change_delay_ > MAXIMAL_S_CONNECTION_CHANGE_DELAY)
	{
		data_3_.S_connection_change_delay_ = MAXIMAL_S_CONNECTION_CHANGE_DELAY;
	}
}

float ROOM_settings::automatic_temperature()
{
	return data_3_.automatic_temperature_;
}

void ROOM_settings::set_automatic_temperature(const float automatic_temperature)
{
	const float last = data_3_.automatic_temperature_;
	data_3_.automatic_temperature_ = automatic_temperature;
	correct_automatic_temperature();
	const bool changed = last != data_3_.automatic_temperature_;
	set_changed(changed, __fields::automatic_temperature);
}

void ROOM_settings::step_down_automatic_temperature()
{
	set_automatic_temperature(automatic_temperature() - AUTOMATIC_TEMPERATURE::STEP);
}

void ROOM_settings::step_up_automatic_temperature()
{
	set_automatic_temperature(automatic_temperature() + AUTOMATIC_TEMPERATURE::STEP);
}

uint8_t ROOM_settings::power_relay_mode()
{
	return data_3_.power_relay_mode_;
}

void ROOM_settings::set_power_relay_mode(const uint8_t power_relay_mode)
{
	const uint8_t last = data_3_.power_relay_mode_;
	const bool last_RS_state = data_3_.RS_state_;
	data_3_.power_relay_mode_ = power_relay_mode;
	correct_power_relay_mode();
	correct_RS_state();
	const bool changed = last != data_3_.power_relay_mode_;
	const bool RS_state_changed = last_RS_state != data_3_.RS_state_;
	set_changed(changed, __fields::power_relay_mode);
	set_changed(RS_state_changed, __fields::RS_state);
	if (changed && POWER_RELAY::MODES::HEATING == data_3_.power_relay_mode_)
	{
		data_3_.heating_mode_ = HEATING_MODES::OFF;
		correct_heating_mode();
	}
}

uint8_t ROOM_settings::max_heaters()
{
	return data_3_.max_heaters_;
}

bool ROOM_settings::heating_enabled()
{
	return data_3_.max_heaters_ != 0;
}

void ROOM_settings::set_max_heaters(const uint8_t max_heaters)
{
	const uint8_t last = data_3_.max_heaters_;
	const uint8_t last_heating_mode = data_3_.heating_mode_;
	data_3_.max_heaters_ = max_heaters;
	correct_max_heaters();
	const bool changed = last != data_3_.max_heaters_;
	const bool heating_mode_changed = last_heating_mode != data_3_.heating_mode_;
	set_changed(changed);
	set_changed(heating_mode_changed, __fields::heating_mode);
}

uint8_t ROOM_settings::lights_12_mode()
{
	return data_3_.lights_12_mode_;
}

void ROOM_settings::set_lights_12_mode(const uint8_t lights_mode)
{
	const uint8_t last = data_3_.lights_12_mode_;
	data_3_.lights_12_mode_ = lights_mode;
	correct_lights_12_mode();
	set_changed(last != data_3_.lights_12_mode_);
}

uint8_t ROOM_settings::lights_23_mode()
{
	return data_3_.lights_23_mode_;
}

void ROOM_settings::set_lights_23_mode(const uint8_t lights_mode)
{
	const uint8_t last = data_3_.lights_23_mode_;
	data_3_.lights_23_mode_ = lights_mode;
	correct_lights_23_mode();
	set_changed(last != data_3_.lights_23_mode_);
}

uint8_t ROOM_settings::lights_34_mode()
{
	return data_3_.lights_34_mode_;
}

void ROOM_settings::set_lights_34_mode(const uint8_t lights_mode)
{
	const uint8_t last = data_3_.lights_34_mode_;
	data_3_.lights_34_mode_ = lights_mode;
	correct_lights_34_mode();
	set_changed(last != data_3_.lights_34_mode_);
}

ROBO_timer::tick_t ROOM_settings::lights_timeout()
{
	return data_3_.lights_timeout_;
}

void ROOM_settings::set_lights_timeout(const ROBO_timer::tick_t lights_timeout)
{
	const ROBO_timer::tick_t last = data_3_.lights_timeout_;
	data_3_.lights_timeout_ = lights_timeout;
	correct_lights_timeout();
	set_changed(last != data_3_.lights_timeout_);
}

uint8_t ROOM_settings::max_lights()
{
	return data_3_.max_lights_;
}

bool ROOM_settings::light_exists(const uint8_t light)
{
	return light < data_3_.max_lights_;
}

void ROOM_settings::set_max_lights(const uint8_t max_lights)
{
	const uint8_t last = data_3_.max_lights_;
	data_3_.max_lights_ = max_lights;
	correct_max_lights();
	const bool changed = last != data_3_.max_lights_;
	set_changed(changed);
	if (changed)
	{
		for (uint8_t light = 0; light < MAX_LIGHTS; ++light)
		{
			set_light_state(light, light_state(light));
		}
	}
}

uint8_t ROOM_settings::heating_mode()
{
	return data_3_.heating_mode_;
}

void ROOM_settings::set_heating_mode(const uint8_t heating_mode)
{
	const uint8_t last = data_3_.heating_mode_;
	data_3_.heating_mode_ = heating_mode;
	correct_heating_mode();
	const bool changed = last != data_3_.heating_mode_;
	set_changed(changed, __fields::heating_mode);
}

std::string ROOM_settings::RS_name()
{
	return data_3_.RS_name_;
}

void ROOM_settings::set_RS_name(const std::string& RS_name)
{
	const std::string last = data_3_.RS_name_;
	zero_strncpy(RS_name, data_3_.RS_name_, __data_3::SIZES::RS_NAME);
	correct_RS_name();
	const bool changed = last != data_3_.RS_name_;
	set_changed(changed);
}

bool ROOM_settings::RS_enabled()
{
	return POWER_RELAY::MODES::RS == data_3_.power_relay_mode_;
}

bool ROOM_settings::RS_state()
{
	return data_3_.RS_state_;
}

void ROOM_settings::set_RS_state(const bool RS_state, const bool timer)
{
	if (!RS_timer_enabled() || timer)
	{
		const bool last = data_3_.RS_state_;
		data_3_.RS_state_ = RS_state;
		correct_RS_state();
		const bool changed = last != data_3_.RS_state_;
		set_changed(changed, __fields::RS_state);
	}
}

void ROOM_settings::set_RS_state(const int RS_state)
{
	set_RS_state(toggle(RS_state, ROOM_settings::RS_state()));
}

bool ROOM_settings::RS_timer_enabled()
{
	return data_3_.RS_timer_enabled_;
}

void ROOM_settings::set_RS_timer_enabled(const bool timer_enabled)
{
	const bool last = data_3_.RS_timer_enabled_;
	data_3_.RS_timer_enabled_ = timer_enabled;
	const bool changed = last != data_3_.RS_timer_enabled_;
	set_changed(changed, __fields::RS_timer_enabled);
}

void ROOM_settings::set_RS_timer_enabled(const int RS_timer_enabled)
{
	set_RS_timer_enabled(toggle(RS_timer_enabled, ROOM_settings::RS_timer_enabled()));
}

uint8_t ROOM_settings::RS_timer_hour_on()
{
	return data_3_.RS_timer_hour_on_;
}

void ROOM_settings::set_RS_timer_hour_on(const uint8_t timer_hour_on)
{
	const uint8_t last = data_3_.RS_timer_hour_on_;
	data_3_.RS_timer_hour_on_ = timer_hour_on;
	correct_RS_timer_hour_on();
	const bool changed = last != data_3_.RS_timer_hour_on_;
	set_changed(changed, __fields::RS_timer_hour_on);
}

uint8_t ROOM_settings::RS_timer_hour_off()
{
	return data_3_.RS_timer_hour_off_;
}

void ROOM_settings::set_RS_timer_hour_off(const uint8_t timer_hour_off)
{
	const uint8_t last = data_3_.RS_timer_hour_off_;
	data_3_.RS_timer_hour_off_ = timer_hour_off;
	correct_RS_timer_hour_off();
	const bool changed = last != data_3_.RS_timer_hour_off_;
	set_changed(changed, __fields::RS_timer_hour_off);
}

void ROOM_settings::step_RS_timer_hour_on_up()
{
	uint8_t hour = RS_timer_hour_on() + 1;
	if (hour > RS_TIMER_MAX_HOUR)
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
		hour = RS_TIMER_MAX_HOUR;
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
	if (hour > RS_TIMER_MAX_HOUR)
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
		hour = RS_TIMER_MAX_HOUR;
	}
	else
	{
		--hour;
	}
	set_RS_timer_hour_off(hour);
}

uint8_t ROOM_settings::button_mode(const uint8_t button)
{
	if (!(button < MAX_LIGHTS))
	{
		return BUTTON_MODES::LOW;
	}
	return data_3_.button_mode_[button];
}

void ROOM_settings::set_button_mode(const uint8_t button, uint8_t button_mode)
{
	if (!(button < MAX_LIGHTS))
	{
		return;
	}
	const uint8_t last = data_3_.button_mode_[button];
	data_3_.button_mode_[button] = button_mode;
	correct_button_mode(button);
	set_changed(last != data_3_.button_mode_[button]);
}

bool ROOM_settings::light_state(const uint8_t light)
{
	if (!(light < MAX_LIGHTS))
	{
		return false;
	}
	return data_3_.light_state_[light];
}

void ROOM_settings::set_light_state(const uint8_t light, bool light_state)
{
	if (!(light < MAX_LIGHTS))
	{
		return;
	}
	const bool last = data_3_.light_state_[light];
	data_3_.light_state_[light] = light_state;
	correct_light_state(light);
	const bool changed = last != data_3_.light_state_[light];
	set_changed(changed, __fields::light_state[light]);
}

void ROOM_settings::set_light_state(const uint8_t light, const int light_state)
{
	set_light_state(light, toggle(light_state, ROOM_settings::light_state(light)));
}

uint8_t ROOM_settings::S_connection_change_delay()
{
	return data_3_.S_connection_change_delay_;
}

void ROOM_settings::set_S_connection_change_delay(const uint8_t S_connection_change_delay)
{
	const uint8_t last = data_3_.S_connection_change_delay_;
	data_3_.S_connection_change_delay_ = S_connection_change_delay;
	correct_S_connection_change_delay();
	const bool changed = last != data_3_.S_connection_change_delay_;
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
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		correct_button_mode(i);
	}
	correct_lights_timeout();
	correct_max_lights();
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		correct_light_state(i);
	}
	correct_S_connection_change_delay();
}

void ROOM_settings::process_raw()
{
	HOME_settings::process_raw();
}
