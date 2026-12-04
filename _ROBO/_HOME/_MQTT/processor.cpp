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
	subscribe_topic(m_HOME_topics.SITE_UNIT_DSM_CTL());
	if (!m_settings.MQTT_WST_unit().empty())
	{
		subscribe_topic(m_WST_topics.SITE_UNIT_HMD());
		subscribe_topic(m_WST_topics.SITE_UNIT_TMP());
	}
}

void HOME_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	publish_topic(on_connected, __publish::display_mode.is_set_reset(), m_HOME_topics.SITE_UNIT_DSM(), m_settings.display_mode(), false);
	publish_topic(on_connected, __publish::temperature.is_set_reset(), m_HOME_topics.SITE_UNIT_CLM_TMP(), m_home.AHT21().temperature(), false);
	publish_topic(on_connected, __publish::humidity.is_set_reset(), m_HOME_topics.SITE_UNIT_CLM_HMD(), m_home.AHT21().humidity(), false);
	publish_topic(on_connected, __publish::pressure.is_set_reset(), m_HOME_topics.SITE_UNIT_CLM_PRS(), m_home.BMP280().pressure_mmHg(), false);
}

void HOME_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	ROBO_MQTT_processor::on_DATA(topic, payload);
	if (m_HOME_topics.SITE_UNIT_DSM_CTL() == topic)
	{
		m_settings.toggle_display_mode();
	}
	if (m_WST_topics.SITE_UNIT_TMP() == topic)
	{
		m_WST_temperature = ROBO_std::stof_optional(payload, WST_TEMPERATURE_MIN, WST_TEMPERATURE_MAX);
		m_WST_temperature_timestamp = ROBO_timer::seconds();
		__received::WST_temperature.set();
	}
	if (m_WST_topics.SITE_UNIT_HMD() == topic)
	{
		m_WST_humidity = ROBO_std::stof_optional(payload, 0.0f, 100.0f);
		m_WST_humidity_timestamp = ROBO_timer::seconds();
		__received::WST_humidity.set();
	}
}
