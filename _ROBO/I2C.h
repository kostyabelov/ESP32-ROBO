#pragma once

#include <mutex>
#include "driver/i2c_master.h"

class ROBO_I2C
{
	private:
		static constexpr auto __TAG = "ROBO_I2C";
	public:
		typedef uint8_t __type_address;
		struct __address
		{
			static constexpr const __type_address IPS_240x240	= 0x30;
			static constexpr const __type_address AHT21			= 0x38;
			static constexpr const __type_address SHT30			= 0x44;
			static constexpr const __type_address BMP280		= 0x76;
			static constexpr const __type_address NVS24LC		= 0x50;
			static constexpr const __type_address OLED_128x64	= 0x3c;
			static constexpr const __type_address DS3231		= 0x68;
			static constexpr const __type_address MPU9250		= 0x68;
			static constexpr const __type_address ICM20948_0	= 0x68;
			static constexpr const __type_address ICM20948_1	= 0x69;
			static constexpr const __type_address AK8963		= 0x0c;
		};
		typedef i2c_master_dev_handle_t __type_device;
	private:
		static constexpr const i2c_port_t __master_port = I2C_NUM_0;
		static constexpr auto __frequency = 400000;
		static constexpr auto __master_timeout_ms = 50;
		static i2c_master_bus_handle_t _i2c_master_bus_handle;
		static std::mutex _mutex;
		static esp_err_t raw_read_data(__type_device& device, uint8_t* data, const size_t size);
		static esp_err_t raw_write_data(__type_device& device, const uint8_t* data, const size_t size);
		static esp_err_t raw_write_read_data(__type_device& device, const uint8_t* write_data, const size_t write_size, uint8_t* read_data, const size_t read_size);
	public:
		static esp_err_t probe(const __type_address address);
		static bool detect(const __type_address address);
		static esp_err_t device(const __type_address address, __type_device& i2c_master_dev_handle, const uint32_t frequency = __frequency);
		static esp_err_t initialize(const gpio_num_t SDA_gpio_num, const gpio_num_t SCL_gpio_num);
		esp_err_t reset();

		static esp_err_t address_read_data(__type_device& device, const uint16_t address, uint8_t* data, const size_t size);
		static esp_err_t address_write_data(__type_device& device, const uint16_t address, const uint8_t* data, const size_t size);
		static esp_err_t register_read_byte(__type_device& device, const uint8_t request, uint8_t& byte);
		static esp_err_t register_read_data(__type_device& device, const uint8_t request, uint8_t* data, const size_t size);
		static esp_err_t register_write_byte(__type_device& device, const uint8_t request, uint8_t byte);
		static esp_err_t register_write_data(__type_device& device, const uint8_t request, const uint8_t* data, const size_t size);
		static esp_err_t register_read_LSB_MSB(__type_device& device, const uint8_t request, uint16_t& word);
		static esp_err_t register_read_LSB_MSB(__type_device& device, const uint8_t request, int16_t& word);
		static esp_err_t read_data(__type_device& device, uint8_t* data, const size_t size);
		static esp_err_t write_data(__type_device& device, const uint8_t* data, const size_t size);
		static esp_err_t write_read_data(__type_device& device, const uint8_t* write_data, const size_t write_size, uint8_t* read_data, const size_t read_size);
};
