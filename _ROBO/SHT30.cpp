#include "SHT30.h"
#include "std.h"
#include <cstring>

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
		const esp_err_t err = ROBO_I2C::device(_address, _device);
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
		if (detect())
		{
			static constexpr auto __buffer_size = 2;
			uint8_t buffer[__buffer_size] = {__trigger_1, __trigger_2};
			if (ROBO_I2C::write_data(_device, buffer, __buffer_size) == ESP_OK)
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
		else
		{
			reset();
			reset_event();
		}
	}
}

void ROBO_SHT30::process_raw()
{
	switch (_state)
	{
		case __states::idle:
			{
				break;
			}
		case __states::delay:
			{
				if (ROBO_timer::millis() - _delay_millis >= __read_delay_millis)
				{
					_state = __states::read;
				}
				break;
			}
		case __states::read:
			{
				if (detect())
				{
					static constexpr auto __buffer_size = 6;
					uint8_t buffer[__buffer_size];
					memset(buffer, 0, __buffer_size);
					if (ROBO_I2C::read_data(_device, buffer, __buffer_size) == ESP_OK)
					{
						uint16_t raw_temperature = (buffer[0] << 8) | buffer[1];
						uint16_t raw_humidity = (buffer[3] << 8) | buffer[4];
						if (ROBO_std::CRC8(0xFF, 0x31, buffer, 2) == buffer[2] && ROBO_std::CRC8(0xFF, 0x31, buffer + 3, 2) == buffer[5])
						{
							_temperature = (float)raw_temperature / 65535.0 * 175.0 - 45.0;
							_humidity = (float)raw_humidity / 65535.0 * 100.0;
							_state = __states::idle;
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
				}
				else
				{
					reset();
				}
				reset_event();
				break;
			}
	}
}
