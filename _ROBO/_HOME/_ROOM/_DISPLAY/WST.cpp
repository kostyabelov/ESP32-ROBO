#include "WST.h"
#include <cmath>
#include <format>

void ROOM_DISPLAY_WST::set_values()
{
	const float_optional_t T_out = m_MQTT_processor.WST_temperature();
	if (T_out && *T_out >= -99.9f && *T_out <= 99.9f)
	{
		m_T_out.set_value(std::format("{}{:4.1f}", *T_out < 0 ? '-' : '+', std::abs(*T_out)));
	}
	else
	{
		m_T_out.set_value(std::nullopt);
	}
	const float_optional_t H_out = m_MQTT_processor.WST_humidity();
	if (H_out && *H_out >= 0.0f && *H_out <= 100.0f)
	{
		m_H_out.set_value(std::format("{:3d}", static_cast<int>(std::round(*H_out))));
	}
	else
	{
		m_H_out.set_value(std::nullopt);
	}
	const float_optional_t T_in = m_AHT21.temperature();
	if (T_in)
	{
		m_T_in.set_value(std::format("{}{:4.1f}", *T_in < 0 ? '-' : '+', std::abs(*T_in)));
	}
	else
	{
		m_T_in.set_value(std::nullopt);
	}
	const float_optional_t H_in = m_AHT21.humidity();
	if (H_in)
	{
		m_H_in.set_value(std::format("{:3d}", static_cast<int>(std::round(*H_in))));
	}
	else
	{
		m_H_in.set_value(std::nullopt);
	}
	const float_optional_t P_in = m_BMP280.pressure_mmHg();
	if (P_in)
	{
		m_P_in.set_value(std::format("{:5.1f}", *P_in));
	}
	else
	{
		m_P_in.set_value(std::nullopt);
	}
}

esp_err_t ROOM_DISPLAY_WST::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	set_values();
	m_T_out.initialize();
	m_H_out.initialize();
	m_T_in.initialize();
	m_H_in.initialize();
	m_P_in.initialize();
	return ESP_OK;
}

void ROOM_DISPLAY_WST::process_event()
{
	set_values();
}

void ROOM_DISPLAY_WST::process_raw()
{
	m_T_out.process();
	m_H_out.process();
	m_T_in.process();
	m_H_in.process();
	m_P_in.process();
}
