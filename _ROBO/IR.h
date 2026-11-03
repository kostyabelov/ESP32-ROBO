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
			bool _repeat = {};
			uint8_t _address = {};
			uint8_t _command = {};
		};
		typedef std::optional<__packet> __type_packet_optional;
	private:
		static constexpr auto __queue_size = 5;
		static QueueHandle_t _QueueHandle;
	protected:
		static void queue_packet(const __packet& packet);
	public:
		esp_err_t initialize() override;
		__type_packet_optional next_packet();
		ROBO_IR(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
