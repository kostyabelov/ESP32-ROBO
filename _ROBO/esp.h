#pragma once

#include <cstdint>
#include <optional>
#include <esp_err.h>

namespace ROBO_esp
{
#ifndef CONFIG_IDF_TARGET_ESP32C3
	static constexpr auto BACKTRACE_DEPTH{32};
	struct s_backtrace
	{
		uint32_t m_frames[BACKTRACE_DEPTH];
	};
	using backtrace_optional_t = std::optional<s_backtrace>;
	backtrace_optional_t backtrace();
	void reset_backtrace();
	void save_backtrace();
#endif
	size_t PSRAM_size();
	size_t heap_size();
	size_t DRAM_heap_size();
	size_t PSRAM_heap_size();
	void log_error(const esp_err_t error, const char* file, const int line, const char* expression);
}

#define ROBO_ERROR_CHECK(expression) \
	do \
	{ \
		const esp_err_t robo_error_check_result = (expression); \
		if (robo_error_check_result != ESP_OK) \
		{ \
			ROBO_esp::log_error(robo_error_check_result, __FILE__, __LINE__, #expression); \
			ESP_ERROR_CHECK(robo_error_check_result); \
		} \
	} while (false)
