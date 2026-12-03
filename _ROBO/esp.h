#pragma once

#include <cstdint>
#include <optional>

namespace ROBO_esp
{
#ifndef CONFIG_IDF_TARGET_ESP32C3
	static constexpr auto __backtrace_depth = 32;
	struct __backtrace
	{
		uint32_t _frames[__backtrace_depth];
	};
	using backtrace_optional_t = std::optional<__backtrace>;
	backtrace_optional_t backtrace();
	void reset_backtrace();
	void save_backtrace();
#endif
	size_t PSRAM_size();
	size_t heap_size();
	size_t DRAM_heap_size();
	size_t PSRAM_heap_size();
}
