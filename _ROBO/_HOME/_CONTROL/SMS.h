#pragma once

#include "thread.h"
#include "control.h"

class CONTROL_SMS: public CONTROL_thread
{
	private:
		static constexpr auto __TAG = "CONTROL_SMS";
		enum class __states
		{
			NORMAL,
			WAITING,
			FAILURE
		};
		CONTROL& _control;
		__states _state{__states::NORMAL};
		ROBO_timer::__type _failure_millis{};
		void notify(const CONTROL::__L_states L_state);
	public:
		void process_raw() override;
		CONTROL_SMS(CONTROL_settings& settings, CONTROL& control):
			CONTROL_thread(settings),
			_control(control)
	{}
};
