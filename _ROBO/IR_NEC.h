#pragma once

#include <cstdint>
#include <optional>
#include <driver/gpio.h>
#include <esp_err.h>

namespace ROBO_IR_NEC
{
	struct s_packet
	{
		bool m_repeat{};
		uint8_t m_address{};
		uint8_t m_command{};
	};
	using packet_optional_t = std::optional<s_packet>;

	esp_err_t initialize(gpio_num_t gpio_num);
	void process();
	packet_optional_t next_packet();
}
