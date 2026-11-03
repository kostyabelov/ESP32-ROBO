#pragma once

#include <cstdint>
#include <limits>

namespace ROBO_timer
{
	typedef int64_t __type;
	static constexpr auto __max = std::numeric_limits<__type>::max();
	inline __type interval(const __type current, const __type last)
	{
		return current < last ? __max - last + current : current - last;
	}
	inline bool exceeded(const __type current, const __type last, const __type interval)
	{
		return (current < last ? __max - last + current : current - last) >= interval;
	}
	__type micros();
	__type millis();
	__type seconds();
	void delay_us(const __type us);
}
