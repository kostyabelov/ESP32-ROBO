#pragma once

#include "_ROBO/_HOME/thread.h"
#include "settings.h"

class CONTROL_thread: public HOME_thread
{
	protected:
		CONTROL_settings& _settings;
	public:
		CONTROL_thread(CONTROL_settings& settings):
			HOME_thread(settings),
			_settings(settings)
		{}
};
