#include "AHT21.h"

void ROBO_AHT21::reset()
{
	set_temperature(std::nullopt);
	set_humidity(std::nullopt);
	set_ready();
	_initialized = false;
	_task = __tasks::IDLE;
}

esp_err_t ROBO_AHT21::initialize()
{
	if (_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(ADDRESS, _device);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	if (!detect())
	{
		return ESP_FAIL;
	}
	uint8_t status;
	if (ROBO_I2C::register_read_byte(_device, __REGISTERS::STATUS, status) != ESP_OK)
	{
		return ESP_FAIL;
	}
	if (STATUS_READY == (status & STATUS_READY))
	{
		_initialized = true;
		return ESP_OK;
	}
	return ESP_FAIL;
}

void ROBO_AHT21::process_event()
{
	if (!_initialized)
	{
		if (initialize() != ESP_OK)
		{
			reset_event();
			return;
		}
	}
	else if (!detect())
	{
		reset();
		reset_event();
		return;
	}
	if (__tasks::IDLE == _task)
	{
		uint8_t status = 0;
		if (ROBO_I2C::read_data(_device, &status, sizeof(status)) != ESP_OK || (status & BUSY_MASK) != 0)
		{
			reset();
			reset_event();
			return;
		}
		static constexpr auto BUFFER_SIZE = 2;
		uint8_t buffer[BUFFER_SIZE]{__TRIGGER::BYTE_1, __TRIGGER::BYTE_2};
		if (ROBO_I2C::register_write_data(_device, __REGISTERS::TRIGGER, buffer, BUFFER_SIZE) != ESP_OK)
		{
			reset();
			reset_event();
			return;
		}
		_task = __tasks::WAITING_80;
		_last_millis = ROBO_timer::millis();
		reset_event();
	}
}

void ROBO_AHT21::process_raw()
{
	if (__tasks::IDLE == _task)
	{
		return;
	}
	switch (_task)
	{
		case __tasks::IDLE:
			{
				break;
			}
		case __tasks::WAITING_80:
			{
				if (ROBO_timer::millis() - _last_millis >= DELAY_80_MILLIS)
				{
					_task = __tasks::READ;
				}
				break;
			}
		case __tasks::READ:
			{
				if (detect())
				{
					uint8_t data[7];
					if (ROBO_I2C::read_data(_device, data, sizeof(data)) != ESP_OK)
					{
						reset();
						break;
					}
					if (0 == (data[0] & BUSY_MASK) && ROBO_std::CRC8(0xFF, 0x31, data, 6) == data[6])
					{
						const uint32_t raw_humidity = (data[1] << 12) | (data[2] << 4) | (data[3] >> 4);
						const uint32_t raw_temperature = ((data[3] & 0xf) << 16) | (data[4] << 8) | data[5];
						set_temperature(raw_temperature / 1048576.0f * 200.0f - 50.0f);
						set_humidity(raw_humidity / 1048576.0f * 100.0f);
						_task = __tasks::IDLE;
						set_ready();
					}
					else
					{
						reset();
					}
				}
				else
				{
					reset();
				}
				break;
			}
	}
}
