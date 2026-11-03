#pragma once

#include "_ROBO/_HOME/thread.h"
#include "settings.h"

class ROOM_thread: public HOME_thread
{
	protected:
		ROOM_settings& _settings;
	public:
		ROOM_thread(ROOM_settings& settings):
			HOME_thread(settings),
			_settings(settings)
		{}
};
