#include "NVS_24LC.h"

void ROBO_NVS_24LC::reset()
{
	_address = 0;
	_size = 0;
	_data = NULL;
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
	if (detect())
	{
		uint16_t block_size = _write_size > _page_size ? _page_size : _write_size;
		ROBO_I2C::address_write_data(_device, _address + _offset, _data + _offset, block_size);
		_offset += block_size;
		_write_size -= block_size;
		_page_size = __page_size;
	}
	if (0 == _write_size)
	{
		reset();
	}
}

void ROBO_NVS_24LC::read(const off_t offset, const size_t size, uint8_t* data)
{
	if (!detect())
	{
		return;
	}
	ROBO_I2C::address_read_data(_device, offset, data, size);
}

void ROBO_NVS_24LC::write(const off_t offset, const size_t size, const uint8_t* data)
{
	if (!idle())
	{
		return;
	}
	if (0 == size)
	{
		return;
	}
	if (!detect())
	{
		return;
	}
	_address = offset;
	_size = size;
	_data = data;
	_write_size = size;
	_offset = 0;
	_page_size = __page_size - _address % __page_size;
	set_busy();
}
