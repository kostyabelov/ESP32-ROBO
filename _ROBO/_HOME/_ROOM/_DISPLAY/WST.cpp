#include "WST.h"
#include <cmath>
#include <format>

void ROOM_DISPLAY_WST::set_values()
{
	const float_optional_t T_out = MQTT_processor_.WST_temperature();
	if (T_out && *T_out >= -99.9f && *T_out <= 99.9f)
	{
		T_out_.set_value(std::format("{}{:4.1f}", *T_out < 0 ? '-' : '+', std::abs(*T_out)));
	}
	else
	{
		T_out_.set_value(std::nullopt);
	}
	const float_optional_t H_out = MQTT_processor_.WST_humidity();
	if (H_out && *H_out >= 0.0f && *H_out <= 100.0f)
	{
		H_out_.set_value(std::format("{:3d}", static_cast<int>(std::round(*H_out))));
	}
	else
	{
		H_out_.set_value(std::nullopt);
	}
	const float_optional_t T_in = AHT21_.temperature();
	if (T_in)
	{
		T_in_.set_value(std::format("{}{:4.1f}", *T_in < 0 ? '-' : '+', std::abs(*T_in)));
	}
	else
	{
		T_in_.set_value(std::nullopt);
	}
	const float_optional_t H_in = AHT21_.humidity();
	if (H_in)
	{
		H_in_.set_value(std::format("{:3d}", static_cast<int>(std::round(*H_in))));
	}
	else
	{
		H_in_.set_value(std::nullopt);
	}
	const float_optional_t P_in = BMP280_.pressure_mmHg();
	if (P_in)
	{
		P_in_.set_value(std::format("{:5.1f}", *P_in));
	}
	else
	{
		P_in_.set_value(std::nullopt);
	}
}

esp_err_t ROOM_DISPLAY_WST::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	set_values();
	T_out_.initialize();
	H_out_.initialize();
	T_in_.initialize();
	H_in_.initialize();
	P_in_.initialize();
	return ESP_OK;
}

void ROOM_DISPLAY_WST::process_event()
{
	set_values();
}

void ROOM_DISPLAY_WST::process_raw()
{
	T_out_.process();
	H_out_.process();
	T_in_.process();
	H_in_.process();
	P_in_.process();
}
