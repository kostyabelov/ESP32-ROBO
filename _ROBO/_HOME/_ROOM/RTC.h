#pragma once

#include "_ROBO/_HOME/RTC.h"
#include "_ROBO/_HOME/_ROOM/events.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM_RTC: public HOME_RTC
{
	private:
		void changed(const bool date_changed, const bool hour_changed, const bool minutes_changed, const bool seconds_changed) override;
		void process_events() override;
		void update_RS_state();
		ROOM_events& _events;
		ROOM_settings& _settings;
	public:
		void initialize() override;
		ROOM_RTC(ROOM_events& events, ROOM_settings& settings, ROBO_DS3231& DS3231):
            HOME_RTC(events, settings, DS3231),
			_events(events),
			_settings(settings)
        {}
	
};
