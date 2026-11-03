#pragma once

#include "_ROBO/_HOME/_DISPLAY/thread.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM_DISPLAY_thread: public HOME_DISPLAY_thread
{
	protected:
		ROOM_settings& _settings;
	public:
		ROOM_DISPLAY_thread(ROOM_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			HOME_DISPLAY_thread(settings, IPS_240x240),
			_settings(settings)
		{}
};
