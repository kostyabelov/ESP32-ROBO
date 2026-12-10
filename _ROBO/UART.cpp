#include "UART.h"
#include "esp.h"

namespace ROBO_UART
{
	void initialize(const uart_port_t UART_port, const uint8_t TX_pin, const uint8_t RX_pin, const int UART_baud_rate, const uint16_t buffer_size)
	{
		uart_config_t uart_config{
			.baud_rate = UART_baud_rate,
			.data_bits = UART_DATA_8_BITS,
			.parity    = UART_PARITY_DISABLE,
			.stop_bits = UART_STOP_BITS_1,
			.flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
			.rx_flow_ctrl_thresh = 0,
			.source_clk = UART_SCLK_DEFAULT,
			.flags
			{
				.allow_pd = 0,
				.backup_before_sleep = 0
			}
		};
		ROBO_ERROR_CHECK(uart_driver_install(UART_port, buffer_size, buffer_size, 0, nullptr, 0));
		ROBO_ERROR_CHECK(uart_param_config(UART_port, &uart_config));
		ROBO_ERROR_CHECK(uart_set_pin(UART_port, TX_pin, RX_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
	}
	int read(const uart_port_t UART_port, uint8_t* buffer, const uint32_t size)
	{
		return uart_read_bytes(UART_port, buffer, size, 0);
	}
	int write(const uart_port_t UART_port, const uint8_t* buffer, const uint32_t size)
	{
		return uart_write_bytes(UART_port, buffer, size);
	}
	int write(const uart_port_t UART_port, const char* buffer, const uint32_t size)
	{
		return uart_write_bytes(UART_port, buffer, size);
	}
}
