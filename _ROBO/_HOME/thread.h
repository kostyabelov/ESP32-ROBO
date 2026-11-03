#pragma once

#include "../thread.h"
#include "settings.h"

class HOME_thread: public ROBO_thread
{
	protected:
		HOME_settings& _settings;
	public:
		HOME_thread(HOME_settings& settings):
			ROBO_thread(settings),
			_settings(settings)
		{}
};
