#pragma once

#include "driver/gptimer.h"

class ROBO_gptimer
{
	private:
		gptimer_handle_t m_gptimer_handle{};
		bool m_active{false};
		void enable();
		void disable();
	public:
		ROBO_gptimer(const ROBO_gptimer&) = delete;
		ROBO_gptimer& operator=(const ROBO_gptimer&) = delete;
		ROBO_gptimer(const uint32_t resolution_hz, const uint64_t alarm_count, const gptimer_alarm_cb_t gptimer_alarm_cb);
		void start();
		void stop();
		~ROBO_gptimer();
};
