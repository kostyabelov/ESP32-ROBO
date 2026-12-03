#pragma once

#include <string>
#include <mutex>
#include "timer.h"

namespace ROBO_debug
{
	static constexpr auto __values_quantity = 20;
	class __value
	{
		private:
			std::mutex _mutex;
			std::string _value;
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
