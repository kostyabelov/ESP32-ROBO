#include "AHT21.h"

void ROBO_AHT21::reset()
{
	set_temperature(std::nullopt);
	set_humidity(std::nullopt);
	set_ready();
	_initialized = false;
	_task = __tasks::idle;
}

esp_err_t ROBO_AHT21::initialize()
{
	if (_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(_address, _device);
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
	if (__STATUS_READY == (status & __STATUS_READY))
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
	if (__tasks::idle == _task)
	{
		uint8_t status = 0;
		if (ROBO_I2C::read_data(_device, &status, sizeof(status)) != ESP_OK || (status & __busy_mask) != 0)
		{
			reset();
			reset_event();
			return;
		}
		static constexpr auto __buffer_size = 2;
		uint8_t buffer[__buffer_size]{__TRIGGER::BYTE_1, __TRIGGER::BYTE_2};
		if (ROBO_I2C::register_write_data(_device, __REGISTERS::TRIGGER, buffer, __buffer_size) != ESP_OK)
		{
			reset();
			reset_event();
			return;
		}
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
	switch (_task)
	{
		case __tasks::idle:
			{
				break;
			}
		case __tasks::waiting_80:
			{
				if (ROBO_timer::millis() - _last_millis >= __delay_80_millis)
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
						reset();
						break;
					}
					const auto valid_crc = [&data]()
					{
						uint8_t crc = 0xFF;

						for (int i = 0; i < 6; ++i)
						{
							crc ^= data[i];

							for (int bit = 0; bit < 8; ++bit)
							{
								const bool high_bit = (crc & 0x80) != 0;
								crc = static_cast<uint8_t>(crc << 1);
								if (high_bit)
								{
									crc ^= 0x31;
								}
							}
						}

						return crc == data[6];
					};
					if (0 == (data[0] & __busy_mask) && valid_crc())
					{
						const uint64_t raw_humidity = (data[1] << 12) | (data[2] << 4) | (data[3] >> 4);
						const uint64_t raw_temperature = ((data[3] & 0xf) << 16) | (data[4] << 8) | data[5];
						set_temperature(raw_temperature / 1048576.0 * 200.0 - 50.0);
						set_humidity(raw_humidity / 1048576.0 * 100.0);
						_task = __tasks::idle;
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
