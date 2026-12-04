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
	float& t = m_data_3.m_automatic_temperature;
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
	if (m_data_3.m_power_relay_mode > POWER_RELAY::MAX_MODE)
	{
		m_data_3.m_power_relay_mode = 0;
	}
	correct_max_heaters();
}

void ROOM_settings::correct_max_heaters()
{
	if (m_data_3.m_max_heaters > MAX_HEATERS)
	{
		m_data_3.m_max_heaters = MAX_HEATERS;
	}
	if (POWER_RELAY::MODES::HEATING == m_data_3.m_power_relay_mode && 0 == m_data_3.m_max_heaters)
	{
		m_data_3.m_max_heaters = MAX_HEATERS;
	}
	correct_heating_mode();
}

void ROOM_settings::correct_heating_mode()
{
	if (m_data_3.m_max_heaters)
	{
		if (m_data_3.m_heating_mode != HEATING_MODES::OFF && m_data_3.m_heating_mode != HEATING_MODES::AUTOMATIC && m_data_3.m_heating_mode != HEATING_MODES::MANUAL)
		{
			m_data_3.m_heating_mode = HEATING_MODES::OFF;
		}
		if (HEATING_MODES::OFF == m_data_3.m_heating_mode && m_data_3.m_power_relay_mode != POWER_RELAY::MODES::HEATING)
		{
			m_data_3.m_heating_mode = HEATING_MODES::MANUAL;
		}
	}
	else
	{
		m_data_3.m_heating_mode = HEATING_MODES::OFF;
	}
}

void ROOM_settings::correct_RS_name()
{
	if ('\0' == m_data_3.m_RS_name[0])
	{
		zero_strncpy(__data_3::DEFAULTS::RS_NAME, m_data_3.m_RS_name, __data_3::SIZES::RS_NAME);
	}
}

void ROOM_settings::correct_RS_state()
{
	m_data_3.m_RS_state = m_data_3.m_RS_state && (POWER_RELAY::MODES::RS == m_data_3.m_power_relay_mode);
}

void ROOM_settings::correct_RS_timer_hour_on()
{
	if (m_data_3.m_RS_timer_hour_on > RS_TIMER_MAX_HOUR)
	{
		m_data_3.m_RS_timer_hour_on = RS_TIMER_MAX_HOUR;
	}
}

void ROOM_settings::correct_RS_timer_hour_off()
{
	if (m_data_3.m_RS_timer_hour_off > RS_TIMER_MAX_HOUR)
	{
		m_data_3.m_RS_timer_hour_off = RS_TIMER_MAX_HOUR;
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
	correct_lights_mode(m_data_3.m_lights_12_mode);
}

void ROOM_settings::correct_lights_23_mode()
{
	correct_lights_mode(m_data_3.m_lights_23_mode);
}

void ROOM_settings::correct_lights_34_mode()
{
	correct_lights_mode(m_data_3.m_lights_34_mode);
}

void ROOM_settings::correct_lights_timeout()
{
	if (m_data_3.m_lights_timeout < MIN_LIGHTS_TIMEOUT)
	{
		m_data_3.m_lights_timeout = MIN_LIGHTS_TIMEOUT;
	}
	if (m_data_3.m_lights_timeout > MAX_LIGHTS_TIMEOUT)
	{
		m_data_3.m_lights_timeout = MAX_LIGHTS_TIMEOUT;
	}
}

void ROOM_settings::correct_button_mode(const uint8_t button)
{
	if (button < MAX_LIGHTS)
	{
		if (m_data_3.m_button_mode[button] > MAX_BUTTON_MODE)
		{
			m_data_3.m_button_mode[button] = BUTTON_MODES::LOW;
		}
	}
}

void ROOM_settings::correct_max_lights()
{
	if (m_data_3.m_max_lights > MAX_LIGHTS)
	{
		m_data_3.m_max_lights = MAX_LIGHTS;
	}
}

void ROOM_settings::correct_light_state(const uint8_t light)
{
	if (light < MAX_LIGHTS)
	{
		m_data_3.m_light_state[light] = m_data_3.m_light_state[light] && (light < m_data_3.m_max_lights);
	}
}

void ROOM_settings::correct_S_connection_change_delay()
{
	if (m_data_3.m_S_connection_change_delay < MINIMAL_S_CONNECTION_CHANGE_DELAY)
	{
		m_data_3.m_S_connection_change_delay = MINIMAL_S_CONNECTION_CHANGE_DELAY;
	}
	if (m_data_3.m_S_connection_change_delay > MAXIMAL_S_CONNECTION_CHANGE_DELAY)
	{
		m_data_3.m_S_connection_change_delay = MAXIMAL_S_CONNECTION_CHANGE_DELAY;
	}
}

float ROOM_settings::automatic_temperature()
{
	return m_data_3.m_automatic_temperature;
}

void ROOM_settings::set_automatic_temperature(const float automatic_temperature)
{
	const float last = m_data_3.m_automatic_temperature;
	m_data_3.m_automatic_temperature = automatic_temperature;
	correct_automatic_temperature();
	const bool changed = last != m_data_3.m_automatic_temperature;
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
	return m_data_3.m_power_relay_mode;
}

void ROOM_settings::set_power_relay_mode(const uint8_t power_relay_mode)
{
	const uint8_t last = m_data_3.m_power_relay_mode;
	const bool last_RS_state = m_data_3.m_RS_state;
	m_data_3.m_power_relay_mode = power_relay_mode;
	correct_power_relay_mode();
	correct_RS_state();
	const bool changed = last != m_data_3.m_power_relay_mode;
	const bool RS_state_changed = last_RS_state != m_data_3.m_RS_state;
	set_changed(changed, __fields::power_relay_mode);
	set_changed(RS_state_changed, __fields::RS_state);
	if (changed && POWER_RELAY::MODES::HEATING == m_data_3.m_power_relay_mode)
	{
		m_data_3.m_heating_mode = HEATING_MODES::OFF;
		correct_heating_mode();
	}
}

uint8_t ROOM_settings::max_heaters()
{
	return m_data_3.m_max_heaters;
}

bool ROOM_settings::heating_enabled()
{
	return m_data_3.m_max_heaters != 0;
}

void ROOM_settings::set_max_heaters(const uint8_t max_heaters)
{
	const uint8_t last = m_data_3.m_max_heaters;
	const uint8_t last_heating_mode = m_data_3.m_heating_mode;
	m_data_3.m_max_heaters = max_heaters;
	correct_max_heaters();
	const bool changed = last != m_data_3.m_max_heaters;
	const bool heating_mode_changed = last_heating_mode != m_data_3.m_heating_mode;
	set_changed(changed);
	set_changed(heating_mode_changed, __fields::heating_mode);
}

uint8_t ROOM_settings::lights_12_mode()
{
	return m_data_3.m_lights_12_mode;
}

void ROOM_settings::set_lights_12_mode(const uint8_t lights_mode)
{
	const uint8_t last = m_data_3.m_lights_12_mode;
	m_data_3.m_lights_12_mode = lights_mode;
	correct_lights_12_mode();
	set_changed(last != m_data_3.m_lights_12_mode);
}

uint8_t ROOM_settings::lights_23_mode()
{
	return m_data_3.m_lights_23_mode;
}

void ROOM_settings::set_lights_23_mode(const uint8_t lights_mode)
{
	const uint8_t last = m_data_3.m_lights_23_mode;
	m_data_3.m_lights_23_mode = lights_mode;
	correct_lights_23_mode();
	set_changed(last != m_data_3.m_lights_23_mode);
}

uint8_t ROOM_settings::lights_34_mode()
{
	return m_data_3.m_lights_34_mode;
}

void ROOM_settings::set_lights_34_mode(const uint8_t lights_mode)
{
	const uint8_t last = m_data_3.m_lights_34_mode;
	m_data_3.m_lights_34_mode = lights_mode;
	correct_lights_34_mode();
	set_changed(last != m_data_3.m_lights_34_mode);
}

ROBO_timer::tick_t ROOM_settings::lights_timeout()
{
	return m_data_3.m_lights_timeout;
}

void ROOM_settings::set_lights_timeout(const ROBO_timer::tick_t lights_timeout)
{
	const ROBO_timer::tick_t last = m_data_3.m_lights_timeout;
	m_data_3.m_lights_timeout = lights_timeout;
	correct_lights_timeout();
	set_changed(last != m_data_3.m_lights_timeout);
}

uint8_t ROOM_settings::max_lights()
{
	return m_data_3.m_max_lights;
}

bool ROOM_settings::light_exists(const uint8_t light)
{
	return light < m_data_3.m_max_lights;
}

void ROOM_settings::set_max_lights(const uint8_t max_lights)
{
	const uint8_t last = m_data_3.m_max_lights;
	m_data_3.m_max_lights = max_lights;
	correct_max_lights();
	const bool changed = last != m_data_3.m_max_lights;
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
	return m_data_3.m_heating_mode;
}

void ROOM_settings::set_heating_mode(const uint8_t heating_mode)
{
	const uint8_t last = m_data_3.m_heating_mode;
	m_data_3.m_heating_mode = heating_mode;
	correct_heating_mode();
	const bool changed = last != m_data_3.m_heating_mode;
	set_changed(changed, __fields::heating_mode);
}

std::string ROOM_settings::RS_name()
{
	return m_data_3.m_RS_name;
}

void ROOM_settings::set_RS_name(const std::string& RS_name)
{
	const std::string last = m_data_3.m_RS_name;
	zero_strncpy(RS_name, m_data_3.m_RS_name, __data_3::SIZES::RS_NAME);
	correct_RS_name();
	const bool changed = last != m_data_3.m_RS_name;
	set_changed(changed);
}

bool ROOM_settings::RS_enabled()
{
	return POWER_RELAY::MODES::RS == m_data_3.m_power_relay_mode;
}

bool ROOM_settings::RS_state()
{
	return m_data_3.m_RS_state;
}

void ROOM_settings::set_RS_state(const bool RS_state, const bool timer)
{
	if (!RS_timer_enabled() || timer)
	{
		const bool last = m_data_3.m_RS_state;
		m_data_3.m_RS_state = RS_state;
		correct_RS_state();
		const bool changed = last != m_data_3.m_RS_state;
		set_changed(changed, __fields::RS_state);
	}
}

void ROOM_settings::set_RS_state(const int RS_state)
{
	set_RS_state(toggle(RS_state, ROOM_settings::RS_state()));
}

bool ROOM_settings::RS_timer_enabled()
{
	return m_data_3.m_RS_timer_enabled;
}

void ROOM_settings::set_RS_timer_enabled(const bool timer_enabled)
{
	const bool last = m_data_3.m_RS_timer_enabled;
	m_data_3.m_RS_timer_enabled = timer_enabled;
	const bool changed = last != m_data_3.m_RS_timer_enabled;
	set_changed(changed, __fields::RS_timer_enabled);
}

void ROOM_settings::set_RS_timer_enabled(const int RS_timer_enabled)
{
	set_RS_timer_enabled(toggle(RS_timer_enabled, ROOM_settings::RS_timer_enabled()));
}

uint8_t ROOM_settings::RS_timer_hour_on()
{
	return m_data_3.m_RS_timer_hour_on;
}

void ROOM_settings::set_RS_timer_hour_on(const uint8_t timer_hour_on)
{
	const uint8_t last = m_data_3.m_RS_timer_hour_on;
	m_data_3.m_RS_timer_hour_on = timer_hour_on;
	correct_RS_timer_hour_on();
	const bool changed = last != m_data_3.m_RS_timer_hour_on;
	set_changed(changed, __fields::RS_timer_hour_on);
}

uint8_t ROOM_settings::RS_timer_hour_off()
{
	return m_data_3.m_RS_timer_hour_off;
}

void ROOM_settings::set_RS_timer_hour_off(const uint8_t timer_hour_off)
{
	const uint8_t last = m_data_3.m_RS_timer_hour_off;
	m_data_3.m_RS_timer_hour_off = timer_hour_off;
	correct_RS_timer_hour_off();
	const bool changed = last != m_data_3.m_RS_timer_hour_off;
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
	return m_data_3.m_button_mode[button];
}

void ROOM_settings::set_button_mode(const uint8_t button, uint8_t button_mode)
{
	if (!(button < MAX_LIGHTS))
	{
		return;
	}
	const uint8_t last = m_data_3.m_button_mode[button];
	m_data_3.m_button_mode[button] = button_mode;
	correct_button_mode(button);
	set_changed(last != m_data_3.m_button_mode[button]);
}

bool ROOM_settings::light_state(const uint8_t light)
{
	if (!(light < MAX_LIGHTS))
	{
		return false;
	}
	return m_data_3.m_light_state[light];
}

void ROOM_settings::set_light_state(const uint8_t light, bool light_state)
{
	if (!(light < MAX_LIGHTS))
	{
		return;
	}
	const bool last = m_data_3.m_light_state[light];
	m_data_3.m_light_state[light] = light_state;
	correct_light_state(light);
	const bool changed = last != m_data_3.m_light_state[light];
	set_changed(changed, __fields::light_state[light]);
}

void ROOM_settings::set_light_state(const uint8_t light, const int light_state)
{
	set_light_state(light, toggle(light_state, ROOM_settings::light_state(light)));
}

uint8_t ROOM_settings::S_connection_change_delay()
{
	return m_data_3.m_S_connection_change_delay;
}

void ROOM_settings::set_S_connection_change_delay(const uint8_t S_connection_change_delay)
{
	const uint8_t last = m_data_3.m_S_connection_change_delay;
	m_data_3.m_S_connection_change_delay = S_connection_change_delay;
	correct_S_connection_change_delay();
	const bool changed = last != m_data_3.m_S_connection_change_delay;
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
