#include "NVS_24LC.h"

void ROBO_NVS_24LC::reset()
{
	_address = 0;
	_data = nullptr;
	_write_size = 0;
	_offset = 0;
	_page_size = 0;
	_write_deadline = 0;
	set_idle();
}

esp_err_t ROBO_NVS_24LC::initialize()
{
	const esp_err_t err = ROBO_I2C::device(ROBO_I2C::__address::NVS24LC, _device);
	if (err != ESP_OK)
	{
		return err;
	}
	reset();
	return ESP_OK;
}

void ROBO_NVS_24LC::process_raw()
{
	if (idle())
	{
		return;
	}
	if (!detect())
	{
		if (ROBO_timer::millis() >= _write_deadline)
		{
			_write_result = ESP_ERR_TIMEOUT;
			reset();
		}
		return;
	}
	if (_write_size == 0)
	{
		reset();
		return;
	}
	const uint16_t block_size = _write_size > _page_size ? _page_size : _write_size;
	_write_result = ROBO_I2C::address_write_data(_device, _address + _offset, _data + _offset, block_size);
	if (_write_result != ESP_OK)
	{
		reset();
		return;
	}
	_offset += block_size;
	_write_size -= block_size;
	_page_size = __page_size;
	_write_deadline = ROBO_timer::millis() + __timeout;
}

esp_err_t ROBO_NVS_24LC::read(off_t offset, size_t size, uint8_t* data)
{
	if (_device == nullptr || !idle())
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (offset < 0 || offset > UINT16_MAX || size > 65536u - offset)
	{
		return ESP_ERR_INVALID_SIZE;
	}
	if (size == 0)
	{
		return ESP_OK;
	}
	if (data == nullptr)
	{
		return ESP_ERR_INVALID_ARG;
	}
	return ROBO_I2C::address_read_data(_device, offset, data, size);
}

esp_err_t ROBO_NVS_24LC::write(off_t offset, size_t size, const uint8_t* data)
{
	if (_device == nullptr || !idle())
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (offset < 0 || offset > UINT16_MAX || size > UINT16_MAX || size > 65536u - offset)
	{
		return ESP_ERR_INVALID_SIZE;
	}
	_write_result = ESP_OK;
	if (size == 0)
	{
		return ESP_OK;
	}
	if (data == nullptr)
	{
		return ESP_ERR_INVALID_ARG;
	}
	_address = offset;
	_data = data;
	_write_size = size;
	_offset = 0;
	_page_size = __page_size - _address % __page_size;
	_write_deadline = ROBO_timer::millis() + __timeout;
	set_busy();
	return ESP_OK;
}
