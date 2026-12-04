#pragma once

#include "_ROBO/thread.h"
#include "settings.h"

class WST_thread: public ROBO_thread
{
	protected:
		WST_settings& m_settings;
	public:
		WST_thread(WST_settings& settings):
			ROBO_thread(settings),
			m_settings(settings)
		{}
};
