#pragma once

#include "_ROBO/IPS_240x240.h"
#include "_ROBO/thread.h"

class ROBO_DISPLAY_thread: public ROBO_thread
{
	public:
		struct special_characters_t
		{
			static constexpr auto SPACE = '\x1';
			static constexpr auto NOT_CONNECTED = '\x2';
			static constexpr auto DISABLED = '\x2';
			static constexpr auto CONNECTED = '\x3';
			static constexpr auto PAUSED = '\x4';
			static constexpr auto STOP = '\x5';
			static constexpr auto ON = '\x6';
			static constexpr auto OFF = '\x7';
			static constexpr auto ON_OFF = '\x8';
			static constexpr auto DASH = '\x9';
		};
	protected:
		static constexpr auto SPACE = ' ';
		ROBO_IPS_240x240& _IPS_240x240;
	public:
		ROBO_DISPLAY_thread(ROBO_settings& settings, ROBO_IPS_240x240& IPS_240x240):
			ROBO_thread(settings),
			_IPS_240x240(IPS_240x240)
		{}
};
