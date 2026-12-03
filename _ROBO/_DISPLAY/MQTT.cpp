#include "MQTT.h"

esp_err_t ROBO_DISPLAY_MQTT::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	return ROBO_DISPLAY_parameter::initialize();
}

void ROBO_DISPLAY_MQTT::process_event()
{
	reset_event();
	std::string text;
	if (_MQTT_processor.connected())
	{
		set_value_color(__status::colors::CONNECTED);
		text = __status::characters::CONNECTED;
	}
	else
	{
		set_value_color(__status::colors::NOT_CONNECTED);
		text = __status::characters::NOT_CONNECTED;
	}
	set_value(text);
}
