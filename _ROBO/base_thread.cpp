#include "base_thread.h"

void ROBO_base_thread::process()
{
	process_raw();
	const ROBO_timer::tick_t current_micros = ROBO_timer::micros();
	if (interval_micros_ != 0 && (0 == last_micros_ || ROBO_timer::exceeded(current_micros, last_micros_, interval_micros_)))
	{
		last_micros_ = current_micros;
		awake_.set();
	}
	if (awake_.is_set_reset())
	{
		process_event();
	}
}

void ROBO_base_thread::process_event()
{
	if (as_timer_)
	{
		set_ready();
	}
}
