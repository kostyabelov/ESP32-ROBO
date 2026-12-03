#include "processor.h"

ROBO_flag CONTROL_MQTT_processor::publish_t::request;
ROBO_flag CONTROL_MQTT_processor::publish_t::voltage;
ROBO_flag CONTROL_MQTT_processor::publish_t::S_connection;

void CONTROL_MQTT_processor::subscribe()
{
	HOME_MQTT_processor::subscribe();
	subscribe_topic(_CONTROL_topics.SITE_REQ());
}

void CONTROL_MQTT_processor::publish(const bool on_connected)
{
	const bool on_connected_request = publish_t::request.is_set_reset() || on_connected;
	HOME_MQTT_processor::publish(on_connected_request);
	publish_topic(on_connected_request, publish_t::S_connection.is_set_reset(), _CONTROL_topics.SITE_PWR_SRC(), static_cast<int>(_control.S_connection()));
	const bool voltage = publish_t::voltage.is_set_reset();
	if (on_connected_request || voltage)
	{
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VL1(), _control.voltage(CONTROL::adc_channels_t::L1));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VL2(), _control.voltage(CONTROL::adc_channels_t::L2));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VL3(), _control.voltage(CONTROL::adc_channels_t::L3));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VGE(), _control.voltage(CONTROL::adc_channels_t::G));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VS1(), _control.voltage(CONTROL::adc_channels_t::S1));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VS2(), _control.voltage(CONTROL::adc_channels_t::S2));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VS3(), _control.voltage(CONTROL::adc_channels_t::S3));
		publish_topic(on_connected_request, voltage, _CONTROL_topics.SITE_UNIT_VAU(), _control.voltage(CONTROL::adc_channels_t::A));
	}
}

void CONTROL_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	HOME_MQTT_processor::on_DATA(topic, payload);
	if (_CONTROL_topics.SITE_REQ() == topic)
	{
		publish_t::request.set();
	}
}
