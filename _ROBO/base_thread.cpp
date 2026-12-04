#include "base_thread.h"

void ROBO_base_thread::process()
{
	process_raw();
	const ROBO_timer::tick_t current_micros = ROBO_timer::micros();
	if (m_interval_micros != 0 && (0 == m_last_micros || ROBO_timer::exceeded(current_micros, m_last_micros, m_interval_micros)))
	{
		m_last_micros = current_micros;
		m_awake.set();
	}
	if (m_awake.is_set_reset())
	{
		process_event();
	}
}

void ROBO_base_thread::process_event()
{
	if (m_as_timer)
	{
		set_ready();
	}
}
