#include "SPI.h"
#include "esp.h"

namespace ROBO_SPI
{
	void bus(const spi_host_device_t spi_host_device, const gpio_num_t SCLK_gpio_num, const gpio_num_t MOSI_gpio_num, const gpio_num_t MISO_gpio_num)
	{
		spi_bus_config_t spi_bus_config{};
		spi_bus_config.miso_io_num = MISO_gpio_num;
		spi_bus_config.mosi_io_num = MOSI_gpio_num;
		spi_bus_config.sclk_io_num = SCLK_gpio_num;
		spi_bus_config.quadwp_io_num = GPIO_NUM_NC;
		spi_bus_config.quadhd_io_num = GPIO_NUM_NC;
		spi_bus_config.max_transfer_sz = 32;
		ROBO_ERROR_CHECK(spi_bus_initialize(spi_host_device, &spi_bus_config, SPI_DMA_CH_AUTO));
	}
	void device(const spi_host_device_t spi_host_device, spi_device_handle_t& spi_device_handle, const int clock_speed_hz, const uint8_t mode, const int queue_size, const gpio_num_t CS_gpio_num)
	{
		spi_device_interface_config_t spi_device_interface_config{};
		spi_device_interface_config.command_bits = 0;
		spi_device_interface_config.address_bits = 0;
		spi_device_interface_config.dummy_bits = 0;
		spi_device_interface_config.clock_speed_hz = clock_speed_hz;
		spi_device_interface_config.duty_cycle_pos = 128;
		spi_device_interface_config.mode = mode;
		spi_device_interface_config.spics_io_num = CS_gpio_num;
		if (CS_gpio_num != GPIO_NUM_NC)
		{
			spi_device_interface_config.cs_ena_posttrans = 3;
		}
		spi_device_interface_config.queue_size = queue_size;
		ROBO_ERROR_CHECK(spi_bus_add_device(spi_host_device, &spi_device_interface_config, &spi_device_handle));
	}
	void send(const spi_device_handle_t spi_device_handle, const uint8_t* data, const int size)
	{
		if (size <= 0)
		{
			return;
		}
		ROBO_ERROR_CHECK(data != nullptr ? ESP_OK : ESP_ERR_INVALID_ARG);
		spi_transaction_t spi_transaction{};
		spi_transaction.length = size * 8;
		spi_transaction.tx_buffer = data;
		ROBO_ERROR_CHECK(spi_device_polling_transmit(spi_device_handle, &spi_transaction));
	}
	void send(const spi_device_handle_t spi_device_handle, const uint8_t byte)
	{
		send(spi_device_handle, &byte, 1);
	}
}
