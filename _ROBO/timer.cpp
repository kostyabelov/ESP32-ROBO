#include "timer.h"
#include <esp_attr.h>
#include <esp_timer.h>

namespace ROBO_timer
{
	__type IRAM_ATTR micros()
	{
		return esp_timer_get_time();
	}
	__type IRAM_ATTR millis()
	{
		return esp_timer_get_time() / 1000;
	}
	__type IRAM_ATTR seconds()
	{
		return esp_timer_get_time() / 1000000;
	}
	void IRAM_ATTR delay_us(const __type us)
	{
		const __type start_us = ROBO_timer::micros();
		while (ROBO_timer::micros() - start_us < us);
	}
}
