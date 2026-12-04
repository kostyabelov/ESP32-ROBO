#include "processor.h"

ROBO_flag WST_MQTT_processor::publish_;

void WST_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	const bool publish = publish_.is_set_reset();
	if (on_connected || publish)
	{
		publish_topic(on_connected, true, WST_topics_.SITE_UNIT_TMP(), WST_.SHT30().temperature(), false);
		publish_topic(on_connected, true, WST_topics_.SITE_UNIT_HMD(), WST_.SHT30().humidity(), false);
	}
}

void WST_MQTT_processor::subscribe()
{
	ROBO_MQTT_processor::subscribe();
	subscribe_topic(WST_topics_.SITE_REQ());
}

void WST_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	ROBO_MQTT_processor::on_DATA(topic, payload);
	if (WST_topics_.SITE_REQ() == topic)
	{
		publish_.set();
	}
}
