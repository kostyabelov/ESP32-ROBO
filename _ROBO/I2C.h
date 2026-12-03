#pragma once

#include "driver/i2c_master.h"

namespace ROBO_I2C
{
	typedef uint8_t __type_address;
	struct __address
	{
		static constexpr __type_address IPS_240x240	= 0x30;
		static constexpr __type_address AHT21		= 0x38;
		static constexpr __type_address SHT30		= 0x44;
		static constexpr __type_address BMP280		= 0x76;
		static constexpr __type_address NVS24LC		= 0x50;
		static constexpr __type_address OLED_128x64	= 0x3c;
		static constexpr __type_address DS3231		= 0x68;
		static constexpr __type_address MPU9250		= 0x68;
		static constexpr __type_address ICM20948_0	= 0x68;
		static constexpr __type_address ICM20948_1	= 0x69;
		static constexpr __type_address AK8963		= 0x0c;
	};
	typedef i2c_master_dev_handle_t __type_device;
	esp_err_t probe(const __type_address address);
	bool detect(const __type_address address);
	esp_err_t device(const __type_address address, __type_device& i2c_master_dev_handle, const uint32_t frequency = 400000);
	esp_err_t initialize(const gpio_num_t SDA_gpio_num, const gpio_num_t SCL_gpio_num);
	esp_err_t reset();

	esp_err_t address_read_data(__type_device device, const uint16_t address, uint8_t* data, const size_t size);
	esp_err_t address_write_data(__type_device device, const uint16_t address, const uint8_t* data, const size_t size);
	esp_err_t register_read_byte(__type_device device, const uint8_t request, uint8_t& byte);
	esp_err_t register_read_data(__type_device device, const uint8_t request, uint8_t* data, const size_t size);
	esp_err_t register_write_byte(__type_device device, const uint8_t request, uint8_t byte);
	esp_err_t register_write_data(__type_device device, const uint8_t request, const uint8_t* data, const size_t size);
	esp_err_t register_read_LSB_MSB(__type_device device, const uint8_t request, uint16_t& word);
	esp_err_t register_read_LSB_MSB(__type_device device, const uint8_t request, int16_t& word);
	esp_err_t read_data(__type_device device, uint8_t* data, const size_t size);
	esp_err_t write_data(__type_device device, const uint8_t* data, const size_t size);
	esp_err_t write_read_data(__type_device device, const uint8_t* write_data, const size_t write_size, uint8_t* read_data, const size_t read_size);
}
