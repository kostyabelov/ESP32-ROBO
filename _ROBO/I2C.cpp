#include "I2C.h"

#include <mutex>

namespace
{
	constexpr i2c_port_t __master_port = I2C_NUM_0;
	constexpr auto __master_timeout_ms = 50;
	i2c_master_bus_handle_t _i2c_master_bus_handle{};
	std::mutex _mutex;
}

esp_err_t ROBO_I2C::device(const __type_address address, __type_device& device, const uint32_t frequency)
{
	i2c_device_config_t i2c_device_config{
		.dev_addr_length = {I2C_ADDR_BIT_LEN_7},
		.device_address = {address},
		.scl_speed_hz = {frequency},
		.scl_wait_us = {0},
		.flags = {0}
	};
	return i2c_master_bus_add_device(_i2c_master_bus_handle, &i2c_device_config, &device);
}

esp_err_t ROBO_I2C::initialize(const gpio_num_t SDA_gpio_num, const gpio_num_t SCL_gpio_num)
{
	if (_i2c_master_bus_handle != nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	i2c_master_bus_config_t i2c_master_bus_config{};
	i2c_master_bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
	i2c_master_bus_config.i2c_port = __master_port;
	i2c_master_bus_config.scl_io_num = SCL_gpio_num;
	i2c_master_bus_config.sda_io_num = SDA_gpio_num;
	i2c_master_bus_config.glitch_ignore_cnt = 7;
	i2c_master_bus_config.flags.enable_internal_pullup = true;
	if (const esp_err_t err = i2c_new_master_bus(&i2c_master_bus_config, &_i2c_master_bus_handle); err != ESP_OK)
	{
		return err;
	}
	return i2c_master_bus_reset(_i2c_master_bus_handle);
}

esp_err_t ROBO_I2C::reset()
{
	std::lock_guard lock(_mutex);
	return i2c_master_bus_reset(_i2c_master_bus_handle);
}

esp_err_t ROBO_I2C::probe(const __type_address address)
{
	std::lock_guard lock(_mutex);
	return i2c_master_probe(_i2c_master_bus_handle, address, __master_timeout_ms);
}

bool ROBO_I2C::detect(const __type_address address)
{
	return probe(address) == ESP_OK;
}

esp_err_t ROBO_I2C::address_read_data(__type_device device, const uint16_t address, uint8_t* data, const size_t size)
{
	if (data == nullptr || size == 0)
	{
		return ESP_ERR_INVALID_ARG;
	}
	const uint8_t buffer[]{uint8_t(address >> 8), uint8_t(address & 0xff)};
	std::lock_guard lock(_mutex);
	return i2c_master_transmit_receive(device, buffer, sizeof(buffer), data, size, __master_timeout_ms);
}

esp_err_t ROBO_I2C::address_write_data(__type_device device, const uint16_t address, const uint8_t* data, const size_t size)
{
	if (data == nullptr || size == 0)
	{
		return ESP_ERR_INVALID_ARG;
	}
	const uint8_t buffer[]{uint8_t(address >> 8), uint8_t(address & 0xff)};
	i2c_master_transmit_multi_buffer_info_t buffers[]
	{
		{buffer, sizeof(buffer)}, {data, size}
	};
	std::lock_guard lock(_mutex);
	return i2c_master_multi_buffer_transmit(device, buffers, 2, __master_timeout_ms);
}

esp_err_t ROBO_I2C::register_read_byte(__type_device device, const uint8_t request, uint8_t& byte)
{
	return register_read_data(device, request, &byte, 1);
}

esp_err_t ROBO_I2C::register_read_data(__type_device device, const uint8_t request, uint8_t* data, const size_t size)
{
	std::lock_guard lock(_mutex);
	return i2c_master_transmit_receive(device, &request, 1, data, size, __master_timeout_ms);
}

esp_err_t ROBO_I2C::register_write_byte(__type_device device, const uint8_t request, const uint8_t byte)
{
	const uint8_t buffer[]{request, byte};
	std::lock_guard lock(_mutex);
	return i2c_master_transmit(device, buffer, sizeof(buffer), __master_timeout_ms);
}

esp_err_t ROBO_I2C::register_write_data(__type_device device, const uint8_t request, const uint8_t* data, const size_t size)
{
	if (data == nullptr || size == 0)
	{
		return ESP_ERR_INVALID_ARG;
	}
	i2c_master_transmit_multi_buffer_info_t buffers[]
	{
		{&request, sizeof(request)}, {data, size}
	};
	std::lock_guard lock(_mutex);
	return i2c_master_multi_buffer_transmit(device, buffers, 2, __master_timeout_ms);
}

esp_err_t ROBO_I2C::register_read_LSB_MSB(__type_device device, const uint8_t request, uint16_t& word)
{
	uint8_t bytes[2];
	if (const esp_err_t err = register_read_data(device, request, bytes, sizeof(bytes)); err != ESP_OK)
	{
		return err;
	}
	word = static_cast<uint16_t>(
		static_cast<unsigned>(bytes[0]) | (static_cast<unsigned>(bytes[1]) << 8));
	return ESP_OK;
}

esp_err_t ROBO_I2C::register_read_LSB_MSB(__type_device device, const uint8_t request, int16_t& word)
{
	uint16_t raw;
	const esp_err_t err = register_read_LSB_MSB(device, request, raw);
	if (err != ESP_OK)
	{
		return err;
	}
	word = static_cast<int16_t>(raw);
	return ESP_OK;
}

esp_err_t ROBO_I2C::read_data(__type_device device, uint8_t* data, const size_t size)
{
	std::lock_guard lock(_mutex);
	return i2c_master_receive(device, data, size, __master_timeout_ms);
}

esp_err_t ROBO_I2C::write_data(__type_device device, const uint8_t* data, const size_t size)
{
	std::lock_guard lock(_mutex);
	return i2c_master_transmit(device, data, size, __master_timeout_ms);
}

esp_err_t ROBO_I2C::write_read_data(__type_device device, const uint8_t* write_data, const size_t write_size, uint8_t* read_data, const size_t read_size)
{
	std::lock_guard lock(_mutex);
	return i2c_master_transmit_receive(device, write_data, write_size, read_data, read_size, __master_timeout_ms);
}
