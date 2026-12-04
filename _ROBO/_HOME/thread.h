#pragma once

#include "../thread.h"
#include "settings.h"

class HOME_thread: public ROBO_thread
{
	protected:
		HOME_settings& settings_;
	public:
		HOME_thread(HOME_settings& settings):
			ROBO_thread(settings),
			settings_(settings)
		{}
};
