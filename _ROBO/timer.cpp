#include "timer.h"
#include <esp_attr.h>
#include <esp_timer.h>

namespace ROBO_timer
{
	tick_t IRAM_ATTR micros()
	{
		return esp_timer_get_time();
	}
	tick_t IRAM_ATTR millis()
	{
		return esp_timer_get_time() / 1000;
	}
	tick_t IRAM_ATTR seconds()
	{
		return esp_timer_get_time() / 1000000;
	}
	void IRAM_ATTR delay_us(const tick_t us)
	{
		const tick_t start_us = ROBO_timer::micros();
		while (ROBO_timer::micros() - start_us < us);
	}
}
