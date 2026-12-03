#pragma once

#include <optional>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "thread.h"

class ROBO_IR: public ROBO_thread
{
	private:
		static constexpr auto __TAG = "ROBO_IR";
	public:
		struct __packet
		{
			bool _repeat{};
			uint8_t _address{};
			uint8_t _command{};
		};
		using packet_optional_t = std::optional<__packet>;
	private:
		static constexpr auto __queue_size = 5;
		static QueueHandle_t _QueueHandle;
	protected:
		static void queue_packet(const __packet& packet);
	public:
		esp_err_t initialize() override;
		packet_optional_t next_packet();
		ROBO_IR(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
