#pragma once

#include "base_thread.h"
#include "settings.h"

class ROBO_thread: public ROBO_base_thread
{
	private:
		static constexpr auto TAG = "ROBO_thread";
	protected:
		ROBO_settings& settings_;
	public:
		ROBO_thread(ROBO_settings& settings):
			settings_(settings)
		{}
};
