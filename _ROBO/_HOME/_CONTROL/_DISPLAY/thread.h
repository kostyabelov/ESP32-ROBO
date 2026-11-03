#pragma once

#include "_ROBO/IPS_240x240.h"
#include "_ROBO/_HOME/_DISPLAY/thread.h"
#include "_ROBO/_HOME/_CONTROL/settings.h"

class CONTROL_DISPLAY_thread: public HOME_DISPLAY_thread
{
	protected:
		CONTROL_settings& _settings;
	public:
		CONTROL_DISPLAY_thread(CONTROL_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			HOME_DISPLAY_thread(settings, IPS_240x240),
			_settings(settings)
		{}
};
