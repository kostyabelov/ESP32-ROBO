#pragma once

#include "_ROBO/IPS_240x240.h"
#include "_ROBO/thread.h"

class ROBO_DISPLAY_thread: public ROBO_thread
{
	public:
		struct __special_characters
		{
			static constexpr auto space = '\x1';
			static constexpr auto not_connected = '\x2';
			static constexpr auto disabled = '\x2';
			static constexpr auto connected = '\x3';
			static constexpr auto paused = '\x4';
			static constexpr auto stop = '\x5';
			static constexpr auto on = '\x6';
			static constexpr auto off = '\x7';
			static constexpr auto on_off = '\x8';
			static constexpr auto dash = '\x9';
		};
	protected:
		static constexpr auto __space = ' ';
		ROBO_IPS_240x240& _IPS_240x240;
	public:
		ROBO_DISPLAY_thread(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_thread(settings),
			_IPS_240x240(IPS_240x240)
		{}
};
