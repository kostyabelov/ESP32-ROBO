#pragma once

#include "driver/uart.h"

namespace ROBO_UART
{
	void initialize(const uart_port_t UART_port, const uint8_t TX_pin, const uint8_t RX_pin, const int UART_baud_rate, const uint16_t buffer_size);
	int read(const uart_port_t UART_port, uint8_t* buffer, const uint32_t size);
	int write(const uart_port_t UART_port, const uint8_t* buffer, const uint32_t size);
	int write(const uart_port_t UART_port, const char* buffer, const uint32_t size);
}
