#include "AHT21.h"

esp_err_t ROBO_AHT21::initialize()
{
	ROBO_I2C::device(_address, _device);
	if (!detect())
	{
		return ESP_FAIL;
	}
	uint8_t status;
	ROBO_I2C::register_read_byte(_device, __REGISTERS::STATUS, status);
	if (__STATUS_READY == (status & __STATUS_READY))
	{
		_initialized = true;
		return ESP_OK;
	}
	return ESP_FAIL;
}

void ROBO_AHT21::process_event()
{
	if (!detect())
	{
		set_temperature(std::nullopt);
		set_humidity(std::nullopt);
		reset_event();
		set_ready();
		_initialized = false;
		return;
	}
	else
	{
		if (!_initialized)
		{
			if (initialize() != ESP_OK)
			{
				reset_event();
				return;
			}
		}
	}
	if (__tasks::idle == _task)
	{
		static constexpr auto __buffer_size = 2;
		uint8_t buffer[__buffer_size] = {__TRIGGER::BYTE_1, __TRIGGER::BYTE_2};
		ROBO_I2C::register_write_data(_device, __REGISTERS::TRIGGER, buffer, __buffer_size);
		_task = __tasks::waiting_80;
		_last_millis = ROBO_timer::millis();
		reset_event();
	}
}

void ROBO_AHT21::process_raw()
{
	if (__tasks::idle == _task)
	{
		return;
	}
	ROBO_timer::__type current_millis = ROBO_timer::millis();
	switch (_task)
	{
		case __tasks::idle:
			{
				break;
			}
		case __tasks::waiting_80:
			{
				if (current_millis - _last_millis >= __delay_80_millis)
				{
					_task = __tasks::read;
				}
				break;
			}
		case __tasks::read:
			{
				if (detect())
				{
					uint8_t data[7];
					if (ROBO_I2C::read_data(_device, data, sizeof(data)) != ESP_OK)
					{
						set_temperature(std::nullopt);
						set_humidity(std::nullopt);
						_initialized = false;
						_task = __tasks::idle;
						set_ready();
						break;
					}
					if (0 == (data[0] & 0x80))
					{
						uint64_t raw_humidity = (data[1] << 12) | (data[2] << 4) | (data[3] >> 4);
						uint64_t raw_temperature = ((data[3] & 0xf) << 16) | (data[4] << 8) | data[5];
						set_temperature(raw_temperature / 1048576.0 * 200.0 - 50.0);
						set_humidity(raw_humidity / 1048576.0 * 100.0);
						_task = __tasks::idle;
						set_ready();
					}
					else
					{
						_task = __tasks::waiting_80;
						_last_millis = current_millis;
					}
				}
				else
				{
					set_temperature(std::nullopt);
					set_humidity(std::nullopt);
					_initialized = false;
					_task = __tasks::idle;
					set_ready();
				}
				break;
			}
	}
}
