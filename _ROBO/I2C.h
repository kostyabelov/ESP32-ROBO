#pragma once

#include "driver/i2c_master.h"

namespace ROBO_I2C
{
	using address_t = uint8_t;
	struct addresses_t
	{
		static constexpr address_t IPS_240X240	= 0x30;
		static constexpr address_t AHT21		= 0x38;
		static constexpr address_t SHT30		= 0x44;
		static constexpr address_t BMP280		= 0x76;
		static constexpr address_t NVS24LC		= 0x50;
		static constexpr address_t OLED_128X64	= 0x3c;
		static constexpr address_t DS3231		= 0x68;
		static constexpr address_t MPU9250		= 0x68;
		static constexpr address_t ICM20948_0	= 0x68;
		static constexpr address_t ICM20948_1	= 0x69;
		static constexpr address_t AK8963		= 0x0c;
	};
	using device_t = i2c_master_dev_handle_t;
	esp_err_t probe(const address_t address);
	bool detect(const address_t address);
	esp_err_t device(const address_t address, device_t& i2c_master_dev_handle, const uint32_t frequency = 400000);
	esp_err_t initialize(const gpio_num_t SDA_gpio_num, const gpio_num_t SCL_gpio_num);

	esp_err_t address_read_data(device_t device, const uint16_t address, uint8_t* data, const size_t size);
	esp_err_t address_write_data(device_t device, const uint16_t address, const uint8_t* data, const size_t size);
	esp_err_t register_read_byte(device_t device, const uint8_t request, uint8_t& byte);
	esp_err_t register_read_data(device_t device, const uint8_t request, uint8_t* data, const size_t size);
	esp_err_t register_write_byte(device_t device, const uint8_t request, uint8_t byte);
	esp_err_t register_write_data(device_t device, const uint8_t request, const uint8_t* data, const size_t size);
	esp_err_t register_read_LSB_MSB(device_t device, const uint8_t request, uint16_t& word);
	esp_err_t register_read_LSB_MSB(device_t device, const uint8_t request, int16_t& word);
	esp_err_t read_data(device_t device, uint8_t* data, const size_t size);
	esp_err_t write_data(device_t device, const uint8_t* data, const size_t size);
	esp_err_t write_read_data(device_t device, const uint8_t* write_data, const size_t write_size, uint8_t* read_data, const size_t read_size);
}
