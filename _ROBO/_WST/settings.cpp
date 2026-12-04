#include "settings.h"
#include <algorithm>

uint16_t WST_settings::update_interval() const
{
	return m_data.m_update_interval;
}

void WST_settings::set_update_interval(const uint16_t update_interval)
{
	const uint16_t last = m_data.m_update_interval;
	m_data.m_update_interval = update_interval;
	correct_update_interval();
	const bool changed = last != m_data.m_update_interval;
	set_changed(changed);
}

void WST_settings::correct_update_interval()
{
	m_data.m_update_interval = std::clamp<uint16_t>(m_data.m_update_interval, UPDATE_INTERVAL::MINIMAL, UPDATE_INTERVAL::MAXIMAL);
}

void WST_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_update_interval();
}
