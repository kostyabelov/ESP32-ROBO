#include "processor.h"
#include "_ROBO/std.h"

ROBO_flag HOME_MQTT_processor::__publish::display_mode;
ROBO_flag HOME_MQTT_processor::__publish::temperature;
ROBO_flag HOME_MQTT_processor::__publish::humidity;
ROBO_flag HOME_MQTT_processor::__publish::pressure;
ROBO_flag HOME_MQTT_processor::__received::WST_temperature;
ROBO_flag HOME_MQTT_processor::__received::WST_humidity;

void HOME_MQTT_processor::subscribe()
{
	subscribe_topic(HOME_topics_.SITE_UNIT_DSM_CTL());
	if (!settings_.MQTT_WST_unit().empty())
	{
		subscribe_topic(WST_topics_.SITE_UNIT_HMD());
		subscribe_topic(WST_topics_.SITE_UNIT_TMP());
	}
}

void HOME_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	publish_topic(on_connected, __publish::display_mode.is_set_reset(), HOME_topics_.SITE_UNIT_DSM(), settings_.display_mode(), false);
	publish_topic(on_connected, __publish::temperature.is_set_reset(), HOME_topics_.SITE_UNIT_CLM_TMP(), home_.AHT21().temperature(), false);
	publish_topic(on_connected, __publish::humidity.is_set_reset(), HOME_topics_.SITE_UNIT_CLM_HMD(), home_.AHT21().humidity(), false);
	publish_topic(on_connected, __publish::pressure.is_set_reset(), HOME_topics_.SITE_UNIT_CLM_PRS(), home_.BMP280().pressure_mmHg(), false);
}

void HOME_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	ROBO_MQTT_processor::on_DATA(topic, payload);
	if (HOME_topics_.SITE_UNIT_DSM_CTL() == topic)
	{
		settings_.toggle_display_mode();
	}
	if (WST_topics_.SITE_UNIT_TMP() == topic)
	{
		WST_temperature_ = ROBO_std::stof_optional(payload, WST_TEMPERATURE_MIN, WST_TEMPERATURE_MAX);
		WST_temperature_timestamp_ = ROBO_timer::seconds();
		__received::WST_temperature.set();
	}
	if (WST_topics_.SITE_UNIT_HMD() == topic)
	{
		WST_humidity_ = ROBO_std::stof_optional(payload, 0.0f, 100.0f);
		WST_humidity_timestamp_ = ROBO_timer::seconds();
		__received::WST_humidity.set();
	}
}
