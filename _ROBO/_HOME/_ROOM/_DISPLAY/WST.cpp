#include "WST.h"
#include <cmath>
#include <format>

void ROOM_DISPLAY_WST::set_values()
{
	const __type_float_optional T_out = _MQTT_processor.WST_temperature();
	if (T_out && *T_out >= -99.9f && *T_out <= 99.9f)
	{
		_T_out.set_value(std::format("{}{:4.1f}", *T_out < 0 ? '-' : '+', std::abs(*T_out)));
	}
	else
	{
		_T_out.set_value(std::nullopt);
	}
	const __type_float_optional H_out = _MQTT_processor.WST_humidity();
	if (H_out && *H_out >= 0.0f && *H_out <= 100.0f)
	{
		_H_out.set_value(std::format("{:3d}", static_cast<int>(std::round(*H_out))));
	}
	else
	{
		_H_out.set_value(std::nullopt);
	}
	const __type_float_optional T_in = _AHT21.temperature();
	if (T_in)
	{
		_T_in.set_value(std::format("{}{:4.1f}", *T_in < 0 ? '-' : '+', std::abs(*T_in)));
	}
	else
	{
		_T_in.set_value(std::nullopt);
	}
	const __type_float_optional H_in = _AHT21.humidity();
	if (H_in)
	{
		_H_in.set_value(std::format("{:3d}", static_cast<int>(std::round(*H_in))));
	}
	else
	{
		_H_in.set_value(std::nullopt);
	}
	const __type_float_optional P_in = _BMP280.pressure_mmHg();
	if (P_in)
	{
		_P_in.set_value(std::format("{:5.1f}", *P_in));
	}
	else
	{
		_P_in.set_value(std::nullopt);
	}
}

esp_err_t ROOM_DISPLAY_WST::initialize()
{
	set_interval_millis(__interval_millis);
	set_values();
	_T_out.initialize();
	_H_out.initialize();
	_T_in.initialize();
	_H_in.initialize();
	_P_in.initialize();
	return ESP_OK;
}

void ROOM_DISPLAY_WST::process_event()
{
	set_values();
}

void ROOM_DISPLAY_WST::process_raw()
{
	_T_out.process();
	_H_out.process();
	_T_in.process();
	_H_in.process();
	_P_in.process();
}
