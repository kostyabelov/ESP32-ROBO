#include "log.h"
#include <algorithm>
#include <cstring>

namespace ROBO_log
{
	static std::mutex mutex{};
	static char log_lines[LINES_QUANTITY][LINE_MAX_LENGTH + 1]{};
	static std::size_t write_index{};
	static std::size_t lines_count{};
	std::string get()
	{
		std::lock_guard lock(mutex);
		std::string lines;
		lines.reserve(lines_count * (LINE_MAX_LENGTH + 2));
		const auto first = (write_index + LINES_QUANTITY -
				lines_count) % LINES_QUANTITY;
		for (std::size_t i = 0; i < lines_count; ++i)
		{
			lines += log_lines[(first + i) % LINES_QUANTITY];
			lines += CRLF;
		}
		return lines;
	}
	void write(const std::string_view line)
	{
		std::lock_guard lock(mutex);
		const auto length = std::min(line.size(), static_cast<std::size_t>(LINE_MAX_LENGTH));
		if (length)
		{
			std::memcpy(log_lines[write_index], line.data(), length);
		}
		log_lines[write_index][length] = '\0';
		write_index = (write_index + 1) % LINES_QUANTITY;
		if (lines_count < LINES_QUANTITY)
		{
			++lines_count;
		}
	}
}
