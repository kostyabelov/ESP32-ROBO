#pragma once

#include <string>
#include <mutex>

namespace ROBO_log
{
	static constexpr auto LINES_QUANTITY = 10;
	static constexpr auto LINE_MAX_LENGTH = 80;
	static constexpr auto CRLF = "\r\n";
	std::string get();
	void write(const std::string& line);
}
