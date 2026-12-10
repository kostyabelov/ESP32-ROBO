#include "esp.h"
#include <cstring>
#include <soc/soc_memory_layout.h>
#include <esp_system.h>
#include <esp_log.h>
#include <esp_debug_helpers.h>
#include <esp_psram.h>
#include <esp_heap_caps.h>
#include <cstdio>
#include "log.h"

#ifndef CONFIG_IDF_TARGET_ESP32C3
#include <esp_cpu_utils.h>

extern "C"
{
	void __real_esp_panic_handler(void*);
	void __wrap_esp_panic_handler(void* info)
	{
		ROBO_esp::save_backtrace();
		__real_esp_panic_handler(info);
	}
}
#endif

namespace ROBO_esp
{
#ifndef CONFIG_IDF_TARGET_ESP32C3
	__NOINIT_ATTR static s_backtrace saved_backtrace;
	backtrace_optional_t backtrace()
	{
		const esp_reset_reason_t reset_reason = esp_reset_reason();
		return ESP_RST_UNKNOWN == reset_reason || ESP_RST_SW == reset_reason || ESP_RST_POWERON == reset_reason ? std::nullopt : backtrace_optional_t(saved_backtrace);
	}
	void reset_backtrace()
	{
		const esp_reset_reason_t reset_reason = esp_reset_reason();
		if (ESP_RST_UNKNOWN == reset_reason || ESP_RST_SW == reset_reason || ESP_RST_POWERON == reset_reason)
		{
			memset(&saved_backtrace, 0, sizeof(saved_backtrace));
		}
	}
	void IRAM_ATTR save_backtrace()
	{
		memset(&saved_backtrace, 0, sizeof(saved_backtrace));
		esp_backtrace_frame_t esp_backtrace_frame;
		esp_backtrace_get_start(&esp_backtrace_frame.pc, &esp_backtrace_frame.sp, &esp_backtrace_frame.next_pc);
		saved_backtrace.m_frames[0] = esp_cpu_process_stack_pc(esp_backtrace_frame.pc);
		const bool corrupted = !esp_stack_ptr_is_sane(esp_backtrace_frame.sp) || !esp_ptr_executable(reinterpret_cast<void*>(esp_cpu_process_stack_pc(esp_backtrace_frame.pc)));
		for (int i = 1; i < BACKTRACE_DEPTH && esp_backtrace_frame.next_pc != 0 && !corrupted; ++i)
		{
			if (!esp_backtrace_get_next_frame(&esp_backtrace_frame))
			{
				break;
			}
			saved_backtrace.m_frames[i] = esp_cpu_process_stack_pc(esp_backtrace_frame.pc);
		}
	}
#endif
	size_t PSRAM_size()
	{
#ifdef CONFIG_SPIRAM
		return esp_psram_get_size();
#else
		return 0;
#endif
	}
	size_t heap_size()
	{
		return heap_caps_get_free_size(MALLOC_CAP_8BIT);
	}
	size_t DRAM_heap_size()
	{
		return heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
	}
	size_t PSRAM_heap_size()
	{
		return heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
	}
	void log_error(const esp_err_t error, const char* file, const int line, const char* expression)
	{
		const char* filename = std::strrchr(file, '/');
		filename = filename ? filename + 1 : file;

		char message[ROBO_log::LINE_MAX_LENGTH + 1];
		std::snprintf(message, sizeof(message), "%s:%d: %s: %s", filename, line, esp_err_to_name(error), expression);
		ROBO_log::write(message, ROBO_log::e_level::ERROR);
	}
}
