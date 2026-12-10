#pragma once

#include <string>
#include <mutex>
#include <string_view>
#include <cstddef>
#include <cstdint>

namespace ROBO_log
{
	static constexpr auto LINES_QUANTITY{20};
	static constexpr auto LINE_MAX_LENGTH{80};
	static constexpr auto CRLF{"\r\n"};
	enum class e_level : uint8_t
	{
		INFO,
		WARNING,
		ERROR
	};
	std::string get();
	void write(const std::string_view line, const e_level level = e_level::INFO);
}
