#pragma once

#include "_ROBO/_HOME/thread.h"
#include "settings.h"

class CONTROL_thread: public HOME_thread
{
	protected:
		CONTROL_settings& settings_;
	public:
		CONTROL_thread(CONTROL_settings& settings):
			HOME_thread(settings),
			settings_(settings)
		{}
};
