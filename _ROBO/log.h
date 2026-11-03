#pragma once

#include <string>
#include <mutex>
#include "timer.h"

namespace ROBO_log
{
	static constexpr auto __lines_quantity = 10;
	static constexpr auto __line_max_length = 80;
	static constexpr auto __CRLF = "\r\n";
	std::string get();
	void write(const std::string& line);
}
