#pragma once

#include <queue>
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
		static constexpr auto __SMS_queue_max_size = 8;
		struct __notification
		{
			const char* message{};
			std::string phones[CONTROL_settings::__SMS::phones];
			int index{0};
		};
		std::queue<__notification> _SMS_queue;
		ROBO_SIM800L::__command _command_SMS;
		bool _SMS_active{false};
		void process_SMS();
	public:
		void process_raw() override;
		CONTROL_SMS(CONTROL_settings& settings, CONTROL& control):
			CONTROL_thread(settings),
			_control(control)
	{}
};
