#pragma once

#include <string>
#include <mutex>
#include <string_view>
#include <cstddef>

namespace ROBO_log
{
	static constexpr auto LINES_QUANTITY{20};
	static constexpr auto LINE_MAX_LENGTH{80};
	static constexpr auto CRLF{"\r\n"};
	std::string get();
	void write(const std::string_view line);
}
