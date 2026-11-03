#include "RTC.h"

void ROOM_RTC::initialize()
{
	HOME_RTC::initialize();
	update_RS_state();
}

void ROOM_RTC::changed(const bool date_changed, const bool hour_changed, const bool minutes_changed, const bool seconds_changed)
{
	if (hour_changed)
	{
		update_RS_state();
	}
}

void ROOM_RTC::process_events()
{
	if (_events._RS_timer.get())
	{
		update_RS_state();
	}
}

void ROOM_RTC::update_RS_state()
{
	if (_settings.get_RS_timer_active())
	{
		uint8_t current_hour = _DS3231.get_hour();
		uint8_t RS_timer_hour_on = _settings.get_RS_timer_hour_on();
		uint8_t RS_timer_hour_off = _settings.get_RS_timer_hour_off();
		if (RS_timer_hour_off >= RS_timer_hour_on)
		{
			_settings.set_RS_state(current_hour >= RS_timer_hour_on && current_hour <= RS_timer_hour_off);
		}
		else
		{
			_settings.set_RS_state(!(current_hour > RS_timer_hour_off && current_hour < RS_timer_hour_on));
		}
	}
}
