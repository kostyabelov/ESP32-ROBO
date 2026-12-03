#include "base_thread.h"

void ROBO_base_thread::process()
{
	process_raw();
	const ROBO_timer::tick_t current_micros = ROBO_timer::micros();
	if (_interval_micros != 0 && (0 == _last_micros || ROBO_timer::exceeded(current_micros, _last_micros, _interval_micros)))
	{
		_last_micros = current_micros;
		_awake.set();
	}
	if (_awake.is_set_reset())
	{
		process_event();
	}
}

void ROBO_base_thread::process_event()
{
	if (_as_timer)
	{
		set_ready();
	}
}
