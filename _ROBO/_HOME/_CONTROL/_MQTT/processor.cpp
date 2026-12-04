#include "processor.h"

ROBO_flag CONTROL_MQTT_processor::__publish::request;
ROBO_flag CONTROL_MQTT_processor::__publish::voltage;
ROBO_flag CONTROL_MQTT_processor::__publish::S_connection;

void CONTROL_MQTT_processor::subscribe()
{
	HOME_MQTT_processor::subscribe();
	subscribe_topic(CONTROL_topics_.SITE_REQ());
}

void CONTROL_MQTT_processor::publish(const bool on_connected)
{
	const bool on_connected_request = __publish::request.is_set_reset() || on_connected;
	HOME_MQTT_processor::publish(on_connected_request);
	publish_topic(on_connected_request, __publish::S_connection.is_set_reset(), CONTROL_topics_.SITE_PWR_SRC(), static_cast<int>(control_.S_connection()));
	const bool voltage = __publish::voltage.is_set_reset();
	if (on_connected_request || voltage)
	{
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VL1(), control_.voltage(CONTROL::ADC_CHANNELS::L1));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VL2(), control_.voltage(CONTROL::ADC_CHANNELS::L2));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VL3(), control_.voltage(CONTROL::ADC_CHANNELS::L3));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VGE(), control_.voltage(CONTROL::ADC_CHANNELS::G));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VS1(), control_.voltage(CONTROL::ADC_CHANNELS::S1));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VS2(), control_.voltage(CONTROL::ADC_CHANNELS::S2));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VS3(), control_.voltage(CONTROL::ADC_CHANNELS::S3));
		publish_topic(on_connected_request, voltage, CONTROL_topics_.SITE_UNIT_VAU(), control_.voltage(CONTROL::ADC_CHANNELS::A));
	}
}

void CONTROL_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	HOME_MQTT_processor::on_DATA(topic, payload);
	if (CONTROL_topics_.SITE_REQ() == topic)
	{
		__publish::request.set();
	}
}
