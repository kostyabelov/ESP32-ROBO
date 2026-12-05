#pragma once

#include <string>
#include <mutex>
#include "timer.h"

namespace ROBO_debug
{
	static constexpr auto VALUES_QUANTITY = 5;
	class s_value
	{
		private:
			inline static std::mutex m_mutex{};
 			std::string m_value;
		public:
			std::string get();
			void set(const std::string& value);
	};
	std::string get(const int index);
	ROBO_timer::tick_t get_loop_micros();
	void set(const int index, const std::string& value);
	void profile(const int index = -1);
	void set_loop_micros();
}
