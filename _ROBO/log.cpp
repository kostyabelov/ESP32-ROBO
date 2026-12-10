#include "log.h"
#include <algorithm>
#include <cstring>
#include <cstdio>
#include "timer.h"
#include <esp_attr.h>
#include <esp_system.h>

namespace ROBO_log
{
	static std::mutex mutex{};
	struct s_entry
	{
		ROBO_timer::tick_t timestamp;
		e_level level;
		char text[LINE_MAX_LENGTH + 1];
	};
	static constexpr uint32_t MAGIC{0x524C4F47};
	static constexpr uint32_t VERSION{1};
	struct s_storage
	{
		uint32_t magic;
		uint32_t version;
		std::size_t write_index;
		std::size_t lines_count;
		s_entry log_lines[LINES_QUANTITY];
	};
	RTC_NOINIT_ATTR static s_storage storage;
	static bool initialized{false};
	static void append(const std::string_view line, const e_level level)
	{
		auto& entry = storage.log_lines[storage.write_index];
		entry.timestamp = ROBO_timer::millis();
		entry.level = level;
		const auto length = std::min(line.size(), static_cast<std::size_t>(LINE_MAX_LENGTH));
		if (length)
		{
			std::memcpy(entry.text, line.data(), length);
		}
		entry.text[length] = '\0';
		storage.write_index = (storage.write_index + 1) % LINES_QUANTITY;
		if (storage.lines_count < LINES_QUANTITY)
		{
			++storage.lines_count;
		}
	}
	static void initialize()
	{
		if (initialized)
		{
			return;
		}
		const auto reason = esp_reset_reason();
		if (reason == ESP_RST_POWERON || storage.magic != MAGIC || storage.version != VERSION || storage.write_index >= LINES_QUANTITY || storage.lines_count > LINES_QUANTITY)
		{
			std::memset(&storage, 0, sizeof(storage));
			storage.version = VERSION;
			storage.magic = MAGIC;
		}
		else
		{
			for (auto& entry : storage.log_lines)
			{
				entry.text[LINE_MAX_LENGTH] = '\0';
			}
			char message[LINE_MAX_LENGTH + 1];
			std::snprintf(message, sizeof(message), "--- SYSTEM RESTART: %d ---", static_cast<int>(reason));
			append(message, e_level::INFO);
		}
		initialized = true;
	}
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
		initialize();
		std::string lines;
		lines.reserve(storage.lines_count * (LINE_MAX_LENGTH + 33));
		const auto first = (storage.write_index + LINES_QUANTITY - storage.lines_count) % LINES_QUANTITY;
		for (std::size_t i = 0; i < storage.lines_count; ++i)
		{
			const auto& entry = storage.log_lines[(first + i) % LINES_QUANTITY];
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
		initialize();
		append(line, level);
	}
}
