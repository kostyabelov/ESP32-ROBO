#pragma once

#include "base_thread.h"
#include "settings.h"

class ROBO_thread: public ROBO_base_thread
{
	private:
		static constexpr auto __TAG = "ROBO_thread";
	protected:
		ROBO_settings& _settings;
	public:
		ROBO_thread(ROBO_settings& settings):
			_settings(settings)
		{}
};
