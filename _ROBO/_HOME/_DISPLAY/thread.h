#pragma once

#include "_ROBO/IPS_240x240.h"
#include "_ROBO/_HOME/thread.h"
#include "_ROBO/_HOME/settings.h"

class HOME_DISPLAY_thread: public HOME_thread
{
	protected:
		struct __special_characters
		{
			static constexpr auto space = '\x1';
			static constexpr auto disconnected = '\x2';
			static constexpr auto disabled = '\x2';
			static constexpr auto connected = '\x3';
			static constexpr auto paused = '\x4';
			static constexpr auto stop = '\x5';
			static constexpr auto on = '\x6';
			static constexpr auto off = '\x7';
			static constexpr auto on_off = '\x8';
			static constexpr auto dash = '\x9';
		};
		static constexpr auto __space = ' ';
		static constexpr auto __text_size = 32;
		ROBO_IPS_240x240& _IPS_240x240;
		char _text[__text_size];
	public:
		HOME_DISPLAY_thread(HOME_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			HOME_thread(settings),
			_IPS_240x240(IPS_240x240)
		{}
};
