#include "date_time.h"
#include <format>

void ROBO_DISPLAY_date_time::set_values()
{
	_hour.set_value(std::format("{:02d}", ROBO_date_time::hour()));
	_colon.set_value(std::string(1, ROBO_date_time::seconds() % 2 ? __characters::space : __characters::colon));
	_minutes.set_value(std::format("{:02d}", ROBO_date_time::minutes()));
	_seconds.set_value(std::format("{:02d}", ROBO_date_time::seconds()));
	_date.set_value(std::format("{:02d}.{:02d}.{:02d} {}", ROBO_date_time::mday(), ROBO_date_time::month(), ROBO_date_time::year(), ROBO_date_time::wday_cstr()));
}

esp_err_t ROBO_DISPLAY_date_time::initialize()
{
	set_interval_millis(__interval_millis);
	_last_second = ROBO_date_time::seconds();
	set_values();
	_hour.initialize();
	_colon.initialize();
	_minutes.initialize();
	_seconds.initialize();
	_date.initialize();
	return ESP_OK;
}

void ROBO_DISPLAY_date_time::process_event()
{
	const int second = ROBO_date_time::seconds();
	if (_last_second != second)
	{
		_last_second = second;
		set_values();
	}
}

void ROBO_DISPLAY_date_time::process_raw()
{
	_hour.process();
	_colon.process();
	_minutes.process();
	_seconds.process();
	_date.process();
}
