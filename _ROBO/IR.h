#pragma once

#include <optional>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "thread.h"

class ROBO_IR: public ROBO_thread
{
	private:
		static constexpr auto TAG = "ROBO_IR";
	public:
		struct s_packet
		{
			bool m_repeat{};
			uint8_t m_address{};
			uint8_t m_command{};
		};
		using packet_optional_t = std::optional<s_packet>;
	private:
		static constexpr auto QUEUE_SIZE = 5;
		inline static QueueHandle_t m_QueueHandle{};
	protected:
		static void queue_packet(const s_packet& packet);
	public:
		esp_err_t initialize() override;
		packet_optional_t next_packet();
		ROBO_IR(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
