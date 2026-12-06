#include "NVS_24LC.h"
#include <algorithm>

void ROBO_NVS_24LC::reset()
{
	m_address = 0;
	m_data = nullptr;
	m_write_size = 0;
	m_offset = 0;
	m_page_size = 0;
	m_write_deadline = 0;
	set_idle();
}

esp_err_t ROBO_NVS_24LC::initialize()
{
	const esp_err_t err = ROBO_I2C::device(ROBO_I2C::ADDRESS::NVS24LC, m_device);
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
		if (ROBO_timer::millis() >= m_write_deadline)
		{
			m_write_result = ESP_ERR_TIMEOUT;
			reset();
		}
		return;
	}
	if (m_write_size == 0)
	{
		reset();
		return;
	}
	const uint16_t block_size = std::min(m_write_size, m_page_size);
	m_write_result = ROBO_I2C::address_write_data(m_device, m_address + m_offset, m_data + m_offset, block_size);
	if (m_write_result != ESP_OK)
	{
		reset();
		return;
	}
	m_offset += block_size;
	m_write_size -= block_size;
	m_page_size = PAGE_SIZE;
	m_write_deadline = ROBO_timer::millis() + TIMEOUT;
}

esp_err_t ROBO_NVS_24LC::read(off_t offset, size_t size, uint8_t* data)
{
	if (m_device == nullptr || !idle())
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
	return ROBO_I2C::address_read_data(m_device, offset, data, size);
}

esp_err_t ROBO_NVS_24LC::write(off_t offset, size_t size, const uint8_t* data)
{
	if (m_device == nullptr || !idle())
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (offset < 0 || offset > UINT16_MAX || size > UINT16_MAX || size > 65536u - offset)
	{
		return ESP_ERR_INVALID_SIZE;
	}
	m_write_result = ESP_OK;
	if (size == 0)
	{
		return ESP_OK;
	}
	if (data == nullptr)
	{
		return ESP_ERR_INVALID_ARG;
	}
	m_address = offset;
	m_data = data;
	m_write_size = size;
	m_offset = 0;
	m_page_size = PAGE_SIZE - m_address % PAGE_SIZE;
	m_write_deadline = ROBO_timer::millis() + TIMEOUT;
	set_busy();
	return ESP_OK;
}
