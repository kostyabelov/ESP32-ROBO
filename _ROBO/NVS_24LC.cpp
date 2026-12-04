#include "NVS_24LC.h"

void ROBO_NVS_24LC::reset()
{
	address_ = 0;
	data_ = nullptr;
	write_size_ = 0;
	offset_ = 0;
	page_size_ = 0;
	write_deadline_ = 0;
	set_idle();
}

esp_err_t ROBO_NVS_24LC::initialize()
{
	const esp_err_t err = ROBO_I2C::device(ROBO_I2C::ADDRESS::NVS24LC, device_);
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
		if (ROBO_timer::millis() >= write_deadline_)
		{
			write_result_ = ESP_ERR_TIMEOUT;
			reset();
		}
		return;
	}
	if (write_size_ == 0)
	{
		reset();
		return;
	}
	const uint16_t block_size = write_size_ > page_size_ ? page_size_ : write_size_;
	write_result_ = ROBO_I2C::address_write_data(device_, address_ + offset_, data_ + offset_, block_size);
	if (write_result_ != ESP_OK)
	{
		reset();
		return;
	}
	offset_ += block_size;
	write_size_ -= block_size;
	page_size_ = PAGE_SIZE;
	write_deadline_ = ROBO_timer::millis() + TIMEOUT;
}

esp_err_t ROBO_NVS_24LC::read(off_t offset, size_t size, uint8_t* data)
{
	if (device_ == nullptr || !idle())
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
	return ROBO_I2C::address_read_data(device_, offset, data, size);
}

esp_err_t ROBO_NVS_24LC::write(off_t offset, size_t size, const uint8_t* data)
{
	if (device_ == nullptr || !idle())
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (offset < 0 || offset > UINT16_MAX || size > UINT16_MAX || size > 65536u - offset)
	{
		return ESP_ERR_INVALID_SIZE;
	}
	write_result_ = ESP_OK;
	if (size == 0)
	{
		return ESP_OK;
	}
	if (data == nullptr)
	{
		return ESP_ERR_INVALID_ARG;
	}
	address_ = offset;
	data_ = data;
	write_size_ = size;
	offset_ = 0;
	page_size_ = PAGE_SIZE - address_ % PAGE_SIZE;
	write_deadline_ = ROBO_timer::millis() + TIMEOUT;
	set_busy();
	return ESP_OK;
}
