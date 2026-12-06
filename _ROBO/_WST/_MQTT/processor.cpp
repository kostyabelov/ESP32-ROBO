#include "processor.h"


void WST_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	const bool publish = m_publish.is_set_reset();
	if (on_connected || publish)
	{
		publish_topic(on_connected, true, m_WST_topics.SITE_UNIT_TMP(), m_WST.SHT30().temperature(), false);
		publish_topic(on_connected, true, m_WST_topics.SITE_UNIT_HMD(), m_WST.SHT30().humidity(), false);
	}
}

void WST_MQTT_processor::subscribe()
{
	ROBO_MQTT_processor::subscribe();
	subscribe_topic(m_WST_topics.SITE_REQ());
	subscribe_topic(m_WST_topics.SITE_UNIT_REQ());
}

void WST_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	ROBO_MQTT_processor::on_DATA(topic, payload);
	if (m_WST_topics.SITE_REQ() == topic || m_WST_topics.SITE_UNIT_REQ() == topic)
	{
		m_publish.set();
	}
}
