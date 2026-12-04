#pragma once

#include "_ROBO/_HOME/thread.h"
#include "settings.h"

class ROOM_thread: public HOME_thread
{
	protected:
		ROOM_settings& settings_;
	public:
		ROOM_thread(ROOM_settings& settings):
			HOME_thread(settings),
			settings_(settings)
		{}
};
