#include "AHT21.h"

void ROBO_AHT21::reset()
{
	set_temperature(std::nullopt);
	set_humidity(std::nullopt);
	set_ready();
	m_initialized = false;
	m_task = e_tasks::IDLE;
}

esp_err_t ROBO_AHT21::initialize()
{
	if (m_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(ADDRESS, m_device);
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
	if (ROBO_I2C::register_read_byte(m_device, REGISTERS::STATUS, status) != ESP_OK)
	{
		return ESP_FAIL;
	}
	if (STATUS_READY == (status & STATUS_READY))
	{
		m_initialized = true;
		return ESP_OK;
	}
	return ESP_FAIL;
}

void ROBO_AHT21::process_event()
{
	if (!m_initialized)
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
	if (e_tasks::IDLE == m_task)
	{
		uint8_t status = 0;
		if (ROBO_I2C::read_data(m_device, &status, sizeof(status)) != ESP_OK || (status & BUSY_MASK) != 0)
		{
			reset();
			reset_event();
			return;
		}
		static constexpr auto BUFFER_SIZE = 2;
		uint8_t buffer[BUFFER_SIZE]{TRIGGER::BYTE_1, TRIGGER::BYTE_2};
		if (ROBO_I2C::register_write_data(m_device, REGISTERS::TRIGGER, buffer, BUFFER_SIZE) != ESP_OK)
		{
			reset();
			reset_event();
			return;
		}
		m_task = e_tasks::WAITING_80;
		m_last_millis = ROBO_timer::millis();
		reset_event();
	}
}

void ROBO_AHT21::process_raw()
{
	if (e_tasks::IDLE == m_task)
	{
		return;
	}
	switch (m_task)
	{
		case e_tasks::IDLE:
			{
				break;
			}
		case e_tasks::WAITING_80:
			{
				if (ROBO_timer::millis() - m_last_millis >= DELAY_80_MILLIS)
				{
					m_task = e_tasks::READ;
				}
				break;
			}
		case e_tasks::READ:
			{
				if (detect())
				{
					uint8_t data[7];
					if (ROBO_I2C::read_data(m_device, data, sizeof(data)) != ESP_OK)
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
						m_task = e_tasks::IDLE;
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
