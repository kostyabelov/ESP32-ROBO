#include "log.h"
#include <algorithm>
#include <cstring>
#include <cstdio>
#include "timer.h"

namespace ROBO_log
{
	static std::mutex mutex{};
	struct s_entry
	{
		ROBO_timer::tick_t timestamp;
		e_level level;
		char text[LINE_MAX_LENGTH + 1];
	};
	static s_entry log_lines[LINES_QUANTITY]{};
	static std::size_t write_index{};
	static std::size_t lines_count{};
	static char level_char(const e_level level)
	{
		switch (level)
		{
			case e_level::INFO:		return 'I';
			case e_level::WARNING:	return 'W';
			case e_level::ERROR:	return 'E';
		}
		return '?';
	}
	std::string get()
	{
		std::lock_guard lock(mutex);
		std::string lines;
		lines.reserve(lines_count * (LINE_MAX_LENGTH + 33));
		const auto first = (write_index + LINES_QUANTITY - lines_count) % LINES_QUANTITY;
		for (std::size_t i = 0; i < lines_count; ++i)
		{
			const auto& entry = log_lines[(first + i) % LINES_QUANTITY];
			char prefix[32];
			std::snprintf(prefix, sizeof(prefix), "[%010lld] %c: ", static_cast<long long>(entry.timestamp), level_char(entry.level));
			lines += prefix;
			lines += entry.text;
			lines += CRLF;
		}
		return lines;
	}
	void write(const std::string_view line, const e_level level)
	{
		std::lock_guard lock(mutex);
		auto& entry = log_lines[write_index];
		entry.timestamp = ROBO_timer::millis();
		entry.level = level;
		const auto length = std::min(line.size(), static_cast<std::size_t>(LINE_MAX_LENGTH));
		if (length)
		{
			std::memcpy(entry.text, line.data(), length);
		}
		entry.text[length] = '\0';
		write_index = (write_index + 1) % LINES_QUANTITY;
		if (lines_count < LINES_QUANTITY)
		{
			++lines_count;
		}
	}
}
