#include "debug.h"
#include <array>

namespace ROBO_debug
{
	static std::array<s_value, VALUES_QUANTITY> values{};
	static ROBO_timer::tick_t profile_micros{};
	static ROBO_timer::tick_t last_loop_duration_micros{};
	static ROBO_timer::tick_t loop_last_micros{};
	std::mutex s_value::m_mutex;
	std::string s_value::get()
	{
		std::lock_guard lock(m_mutex);
		return m_value;
	}
	void s_value::set(const std::string& value)
	{
		std::lock_guard lock(m_mutex);
		m_value = value;
	}
	std::string get(const int index)
	{
		return index >= 0 && index < VALUES_QUANTITY ? values[index].get() : std::string();
	}
	ROBO_timer::tick_t get_loop_micros()
	{
		return last_loop_duration_micros;
	}
	void set(const int index, const std::string& value)
	{
		if (index >= 0 && index < VALUES_QUANTITY)
		{
			values[index].set(value);
		}
	}
	void profile(const int index)
	{
		const ROBO_timer::tick_t current_micros = ROBO_timer::micros();
		if (index >= 0 && index < VALUES_QUANTITY)
		{
			set(index, std::to_string(current_micros - profile_micros));
		}
		profile_micros = current_micros;
	}
	void set_loop_micros()
	{
		const ROBO_timer::tick_t current_micros = ROBO_timer::micros();
		if (loop_last_micros != 0)
		{
			const ROBO_timer::tick_t loop_micros = current_micros - loop_last_micros;
			if (loop_micros > 0)
			{
				last_loop_duration_micros = loop_micros;
			}
		}
		loop_last_micros = current_micros;
	}
}
