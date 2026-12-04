#include "date_time.h"
#include <format>

void ROBO_DISPLAY_date_time::set_values()
{
	hour_.set_value(std::format("{:02d}", ROBO_date_time::hour()));
	colon_.set_value(std::string(1, ROBO_date_time::seconds() % 2 ? CHARACTERS::SPACE : CHARACTERS::COLON));
	minutes_.set_value(std::format("{:02d}", ROBO_date_time::minutes()));
	seconds_.set_value(std::format("{:02d}", ROBO_date_time::seconds()));
	date_.set_value(std::format("{:02d}.{:02d}.{:02d} {}", ROBO_date_time::mday(), ROBO_date_time::month(), ROBO_date_time::year(), ROBO_date_time::wday_cstr()));
}

esp_err_t ROBO_DISPLAY_date_time::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	last_second_ = ROBO_date_time::seconds();
	set_values();
	hour_.initialize();
	colon_.initialize();
	minutes_.initialize();
	seconds_.initialize();
	date_.initialize();
	return ESP_OK;
}

void ROBO_DISPLAY_date_time::process_event()
{
	const int second = ROBO_date_time::seconds();
	if (last_second_ != second)
	{
		last_second_ = second;
		set_values();
	}
}

void ROBO_DISPLAY_date_time::process_raw()
{
	hour_.process();
	colon_.process();
	minutes_.process();
	seconds_.process();
	date_.process();
}
