#include "SHT30.h"

void ROBO_SHT30::reset()
{
	m_humidity = std::nullopt;
	m_temperature = std::nullopt;
	m_state = e_states::IDLE;
	set_ready();
}

esp_err_t ROBO_SHT30::initialize()
{
	if (m_device == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(ADDRESS, m_device);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	return ESP_OK;
}

void ROBO_SHT30::process_event()
{
	if (m_device == nullptr && initialize() != ESP_OK)
	{
		reset();
		reset_event();
		return;
	}
	if (e_states::IDLE == m_state)
	{
		static constexpr auto BUFFER_SIZE = 2;
		static constexpr uint8_t BUFFER[BUFFER_SIZE]{TRIGGER_1, TRIGGER_2};
		if (ROBO_I2C::write_data(m_device, BUFFER, sizeof(BUFFER)) == ESP_OK)
		{
			m_delay_millis = ROBO_timer::millis();
			m_state = e_states::DELAY;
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
	if (m_state == e_states::IDLE)
	{
		return;
	}
	if (!ROBO_timer::exceeded(ROBO_timer::millis(), m_delay_millis, READ_DELAY_MILLIS))
	{
		return;
	}
	uint8_t buffer[6]{};
	if (ROBO_I2C::read_data(m_device, buffer, sizeof(buffer)) != ESP_OK || ROBO_std::CRC8(0xFF, 0x31, buffer, 2) != buffer[2] || ROBO_std::CRC8(0xFF, 0x31, buffer + 3, 2) != buffer[5])
	{
		reset();
		reset_event();
		return;
	}
	const uint16_t raw_temperature = (buffer[0] << 8) | buffer[1];
	const uint16_t raw_humidity = (buffer[3] << 8) | buffer[4];
	m_temperature = raw_temperature / 65535.0f * 175.0f - 45.0f;
	m_humidity = raw_humidity / 65535.0f * 100.0f;
	m_state = e_states::IDLE;
	set_ready();
	reset_event();
}
