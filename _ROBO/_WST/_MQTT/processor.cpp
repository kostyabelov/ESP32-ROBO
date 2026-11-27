#include "processor.h"

ROBO_flag WST_MQTT_processor::_publish;

void WST_MQTT_processor::publish(const bool on_connected)
{
	ROBO_MQTT_processor::publish(on_connected);
	const bool publish = _publish.is_set_reset();
	if (on_connected || publish)
	{
		publish_topic(on_connected, true, _WST_topics.SITE_UNIT_TMP(), _WST.SHT30().temperature(), false);
		publish_topic(on_connected, true, _WST_topics.SITE_UNIT_HMD(), _WST.SHT30().humidity(), false);
	}
}

void WST_MQTT_processor::subscribe()
{
	ROBO_MQTT_processor::subscribe();
	subscribe_topic(_WST_topics.SITE_REQ());
}

void WST_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	ROBO_MQTT_processor::on_DATA(topic, payload);
	if (_WST_topics.SITE_REQ() == topic)
	{
		_publish.set();
	}
}
