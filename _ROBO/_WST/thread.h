#pragma once

#include "_ROBO/thread.h"
#include "settings.h"

class WST_thread: public ROBO_thread
{
	protected:
		WST_settings& settings_;
	public:
		WST_thread(WST_settings& settings):
			ROBO_thread(settings),
			settings_(settings)
		{}
};
