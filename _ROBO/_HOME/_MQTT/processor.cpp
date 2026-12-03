#include "processor.h"
#include "_ROBO/std.h"

ROBO_flag HOME_MQTT_processor::publish_t::display_mode;
ROBO_flag HOME_MQTT_processor::publish_t::temperature;
ROBO_flag HOME_MQTT_processor::publish_t::humidity;
ROBO_flag HOME_MQTT_processor::publish_t::pressure;
ROBO_flag HOME_MQTT_processor::received_t::WST_temperature;
ROBO_flag HOME_MQTT_processor::received_t::WST_humidity;

void HOME_MQTT_processor::subscribe()
{
	subscribe_topic(_HOME_topics.SITE_UNIT_DSM_CTL());
	if (!_settings.MQTT_WST_unit().empty())
	{
		subscribe_topic(_WST_topics.SITE_UNIT_HMD());
		subscribe_topic(_WST_topics.SITE_UNIT_TMP());
	}
}

void HOME_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	publish_topic(on_connected, publish_t::display_mode.is_set_reset(), _HOME_topics.SITE_UNIT_DSM(), _settings.display_mode(), false);
	publish_topic(on_connected, publish_t::temperature.is_set_reset(), _HOME_topics.SITE_UNIT_CLM_TMP(), _home.AHT21().temperature(), false);
	publish_topic(on_connected, publish_t::humidity.is_set_reset(), _HOME_topics.SITE_UNIT_CLM_HMD(), _home.AHT21().humidity(), false);
	publish_topic(on_connected, publish_t::pressure.is_set_reset(), _HOME_topics.SITE_UNIT_CLM_PRS(), _home.BMP280().pressure_mmHg(), false);
}

void HOME_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	ROBO_MQTT_processor::on_DATA(topic, payload);
	if (_HOME_topics.SITE_UNIT_DSM_CTL() == topic)
	{
		_settings.toggle_display_mode();
	}
	if (_WST_topics.SITE_UNIT_TMP() == topic)
	{
		_WST_temperature = ROBO_std::stof_optional(payload, WST_TEMPERATURE_MIN, WST_TEMPERATURE_MAX);
		_WST_temperature_timestamp = ROBO_timer::seconds();
		received_t::WST_temperature.set();
	}
	if (_WST_topics.SITE_UNIT_HMD() == topic)
	{
		_WST_humidity = ROBO_std::stof_optional(payload, 0.0f, 100.0f);
		_WST_humidity_timestamp = ROBO_timer::seconds();
		received_t::WST_humidity.set();
	}
}
