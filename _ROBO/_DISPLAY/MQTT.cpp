#include "MQTT.h"

esp_err_t ROBO_DISPLAY_MQTT::initialize()
{
	set_interval_millis(__interval_millis);
	return ROBO_DISPLAY_parameter::initialize();
}

void ROBO_DISPLAY_MQTT::process_event()
{
	reset_event();
	std::string text;
	if (_MQTT_processor.connected())
	{
		set_value_color(__status::colors::connected);
		text = __status::characters::connected;
	}
	else
	{
		set_value_color(__status::colors::not_connected);
		text = __status::characters::not_connected;
	}
	set_value(text);
}
