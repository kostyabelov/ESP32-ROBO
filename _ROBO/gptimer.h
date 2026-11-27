#pragma once

// #include <cstddef>
#include "driver/gptimer.h"

class ROBO_gptimer
{
	private:
		gptimer_handle_t _gptimer_handle{};
		bool active{};
		void enable();
		void disable();
	public:
		ROBO_gptimer(const ROBO_gptimer&) = delete;
		ROBO_gptimer& operator=(const ROBO_gptimer&) = delete;
		ROBO_gptimer(const uint32_t resolution_hz, const uint64_t alarm_count, gptimer_alarm_cb_t gptimer_alarm_cb);
		void start();
		void stop();
		~ROBO_gptimer();
};
