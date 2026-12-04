#include "date_time.h"
#include <format>

void ROBO_DISPLAY_date_time::set_values()
{
	m_hour.set_value(std::format("{:02d}", ROBO_date_time::hour()));
	m_colon.set_value(std::string(1, ROBO_date_time::seconds() % 2 ? CHARACTERS::SPACE : CHARACTERS::COLON));
	m_minutes.set_value(std::format("{:02d}", ROBO_date_time::minutes()));
	m_seconds.set_value(std::format("{:02d}", ROBO_date_time::seconds()));
	m_date.set_value(std::format("{:02d}.{:02d}.{:02d} {}", ROBO_date_time::mday(), ROBO_date_time::month(), ROBO_date_time::year(), ROBO_date_time::wday_cstr()));
}

esp_err_t ROBO_DISPLAY_date_time::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	m_last_second = ROBO_date_time::seconds();
	set_values();
	m_hour.initialize();
	m_colon.initialize();
	m_minutes.initialize();
	m_seconds.initialize();
	m_date.initialize();
	return ESP_OK;
}

void ROBO_DISPLAY_date_time::process_event()
{
	const int second = ROBO_date_time::seconds();
	if (m_last_second != second)
	{
		m_last_second = second;
		set_values();
	}
}

void ROBO_DISPLAY_date_time::process_raw()
{
	m_hour.process();
	m_colon.process();
	m_minutes.process();
	m_seconds.process();
	m_date.process();
}
