#include "_ROBO/debug.h"
#include "processor.h"

ROBO_flag HOME_MQTT_processor::__publish::display_mode;
ROBO_flag HOME_MQTT_processor::__publish::temperature;
ROBO_flag HOME_MQTT_processor::__publish::humidity;
ROBO_flag HOME_MQTT_processor::__publish::pressure;
ROBO_flag HOME_MQTT_processor::__received::WST_temperature;
ROBO_flag HOME_MQTT_processor::__received::WST_humidity;

void HOME_MQTT_processor::subscribe()
{
	subscribe_topic(_HOME_topics.SITE_UNIT_DSM_CTL());
	subscribe_topic(_WST_topics.SITE_UNIT_HMD());
	subscribe_topic(_WST_topics.SITE_UNIT_TMP());
}

void HOME_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	publish_topic(on_connected, __publish::display_mode.is_set_reset(), _HOME_topics.SITE_UNIT_DSM(), _settings.display_mode(), false);
	publish_topic(on_connected, __publish::temperature.is_set_reset(), _HOME_topics.SITE_UNIT_CLM_TMP(), _home.AHT21().temperature(), false);
	publish_topic(on_connected, __publish::humidity.is_set_reset(), _HOME_topics.SITE_UNIT_CLM_HMD(), _home.AHT21().humidity(), false);
	publish_topic(on_connected, __publish::pressure.is_set_reset(), _HOME_topics.SITE_UNIT_CLM_PRS(), _home.BMP280().pressure_mmHg(), false);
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
		_WST_temperature = ROBO_std::stof_optional(payload, __WST_temperature_min, __WST_temperature_max);
		_WST_temperature_timestamp = ROBO_timer::seconds();
		__received::WST_temperature.set();
	}
	if (_WST_topics.SITE_UNIT_HMD() == topic)
	{
		_WST_humidity = ROBO_std::stof_optional(payload, 0.0f, 100.0f)
		if (_WST_humidity && (*_WST_humidity < 0.0f || *_WST_humidity > 100.0f))
		{
			_WST_humidity.reset();
		}
		_WST_humidity_timestamp = ROBO_timer::seconds();
		__received::WST_humidity.set();
	}
}
