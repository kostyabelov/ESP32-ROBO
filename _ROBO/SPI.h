#pragma once

#include "driver/gpio.h"
#include "driver/spi_master.h"

namespace ROBO_SPI
{
	void bus(const spi_host_device_t spi_host_device, const gpio_num_t SCLK_gpio_num, const gpio_num_t MOSI_gpio_num, const gpio_num_t MISO_gpio_num = GPIO_NUM_NC);
	void device(const spi_host_device_t spi_host_device, spi_device_handle_t& spi_device_handle, const int clock_speed_hz, const uint8_t mode, const int queue_size, const gpio_num_t CS_gpio_num = GPIO_NUM_NC);
	void send(const spi_device_handle_t spi_device_handle, const uint8_t* data, const int size);
	void send(const spi_device_handle_t spi_device_handle, const uint8_t byte);
}
