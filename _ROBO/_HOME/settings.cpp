#include "settings.h"

ROBO_flag HOME_settings::s_fields::display_mode;
ROBO_flag HOME_settings::s_fields::display_detect_range;
ROBO_flag HOME_settings::s_fields::display_delay;

void HOME_settings::correct_display_mode()
{
	if (m_data.m_display_mode != DISPLAY_MODES::OFF && m_data.m_display_mode != DISPLAY_MODES::ON && m_data.m_display_mode != DISPLAY_MODES::AUTOMATIC)
	{
		m_data.m_display_mode = DISPLAY_MODES::OFF;
	}
}

void HOME_settings::correct_display_detect_range()
{
	if (m_data.m_display_detect_range < MINIMAL_DISPLAY_DETECT_RANGE)
	{
		m_data.m_display_detect_range = MINIMAL_DISPLAY_DETECT_RANGE;
	}
	if (m_data.m_display_detect_range > MAXIMAL_DISPLAY_DETECT_RANGE)
	{
		m_data.m_display_detect_range = MAXIMAL_DISPLAY_DETECT_RANGE;
	}
}

void HOME_settings::correct_display_delay()
{
	if (m_data.m_display_delay < MINIMAL_DISPLAY_DELAY)
	{
		m_data.m_display_delay = MINIMAL_DISPLAY_DELAY;
	}
	if (m_data.m_display_delay > MAXIMAL_DISPLAY_DELAY)
	{
		m_data.m_display_delay = MAXIMAL_DISPLAY_DELAY;
	}
}

std::string HOME_settings::MQTT_WST_unit()
{
	return m_data.m_MQTT_WST_unit;
}

void HOME_settings::set_MQTT_WST_unit(const std::string& MQTT_WST_unit)
{
	const std::string last = m_data.m_MQTT_WST_unit;
	zero_strncpy(MQTT_WST_unit, m_data.m_MQTT_WST_unit, s_data::SIZES::MQTT_WST_UNIT);
	set_changed(last != m_data.m_MQTT_WST_unit);
}

uint8_t HOME_settings::display_mode()
{
	return m_data.m_display_mode;
}

void HOME_settings::set_display_mode(const uint8_t display_mode)
{
	const uint8_t last = m_data.m_display_mode;
	m_data.m_display_mode = display_mode;
	correct_display_mode();
	const bool changed = last != m_data.m_display_mode;
	set_changed(changed, s_fields::display_mode);
}

void HOME_settings::toggle_display_mode()
{
	set_display_mode(display_mode() + 1);
}

uint16_t HOME_settings::display_detect_range()
{
	return m_data.m_display_detect_range;
}

void HOME_settings::set_display_detect_range(const uint16_t display_detect_range)
{
	const uint16_t last = m_data.m_display_detect_range;
	m_data.m_display_detect_range = display_detect_range;
	correct_display_detect_range();
	const bool changed = last != m_data.m_display_detect_range;
	set_changed(changed, s_fields::display_detect_range);
}

uint8_t HOME_settings::display_delay()
{
	return m_data.m_display_delay;
}

void HOME_settings::set_display_delay(const uint8_t display_delay)
{
	const uint8_t last = m_data.m_display_delay;
	m_data.m_display_delay = display_delay;
	correct_display_delay();
	const bool changed = last != m_data.m_display_delay;
	set_changed(changed, s_fields::display_delay);
}

void HOME_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_display_mode();
	correct_display_detect_range();
	correct_display_delay();
}
