#include "SHT30.h"
#include "std.h"

void ROBO_SHT30::reset()
{
	_humidity = std::nullopt;
	_temperature = std::nullopt;
	_state = __states::idle;
	set_ready();
}

esp_err_t ROBO_SHT30::initialize()
{
	if (_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(__address, _device);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	return ESP_OK;
}

void ROBO_SHT30::process_event()
{
	if (_device == nullptr && initialize() != ESP_OK)
	{
		reset();
		reset_event();
		return;
	}
	if (__states::idle == _state)
	{
		static constexpr auto __buffer_size = 2;
		static constexpr uint8_t buffer[__buffer_size]{__trigger_1, __trigger_2};
		if (ROBO_I2C::write_data(_device, buffer, sizeof(buffer)) == ESP_OK)
		{
			_delay_millis = ROBO_timer::millis();
			_state = __states::delay;
		}
		else
		{
			reset();
			reset_event();
		}
	}
}

void ROBO_SHT30::process_raw()
{
	if (_state == __states::idle)
	{
		return;
	}
	if (!ROBO_timer::exceeded(ROBO_timer::millis(), _delay_millis, __read_delay_millis))
	{
		return;
	}
	uint8_t buffer[6]{};
	if (ROBO_I2C::read_data(_device, buffer, sizeof(buffer)) != ESP_OK || ROBO_std::CRC8(0xFF, 0x31, buffer, 2) != buffer[2] || ROBO_std::CRC8(0xFF, 0x31, buffer + 3, 2) != buffer[5])
	{
		reset();
		reset_event();
		return;
	}
	const uint16_t raw_temperature = (buffer[0] << 8) | buffer[1];
	const uint16_t raw_humidity = (buffer[3] << 8) | buffer[4];
	_temperature = raw_temperature / 65535.0f * 175.0f - 45.0f;
	_humidity = raw_humidity / 65535.0f * 100.0f;
	_state = __states::idle;
	set_ready();
	reset_event();
}
