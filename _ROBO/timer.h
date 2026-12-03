#pragma once

#include <cstdint>
#include <limits>

namespace ROBO_timer
{
	using tick_t = int64_t;
	static constexpr auto __max = std::numeric_limits<tick_t>::max();
	inline tick_t interval(const tick_t current, const tick_t last)
	{
		return current < last ? __max - last + current + 1: current - last;
	}
	inline bool exceeded(const tick_t current, const tick_t last, const tick_t duration)
	{
		return interval(current, last) >= duration;
	}
	tick_t micros();
	tick_t millis();
	tick_t seconds();
	void delay_us(const tick_t us);
}
