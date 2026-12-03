#pragma once

#include "_ROBO/IPS_240x240.h"
#include "_ROBO/_HOME/thread.h"
#include "_ROBO/_HOME/settings.h"

class HOME_DISPLAY_thread: public HOME_thread
{
	protected:
		struct special_characters_t
		{
			static constexpr auto SPACE = '\x1';
			static constexpr auto DISCONNECTED = '\x2';
			static constexpr auto DISABLED = '\x2';
			static constexpr auto CONNECTED = '\x3';
			static constexpr auto PAUSED = '\x4';
			static constexpr auto STOP = '\x5';
			static constexpr auto ON = '\x6';
			static constexpr auto OFF = '\x7';
			static constexpr auto ON_OFF = '\x8';
			static constexpr auto DASH = '\x9';
		};
		static constexpr auto SPACE = ' ';
		ROBO_IPS_240x240& _IPS_240x240;
	public:
		HOME_DISPLAY_thread(HOME_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			HOME_thread(settings),
			_IPS_240x240(IPS_240x240)
		{}
};
