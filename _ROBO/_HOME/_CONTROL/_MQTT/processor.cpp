#include "processor.h"


void CONTROL_MQTT_processor::subscribe()
{
	HOME_MQTT_processor::subscribe();
	subscribe_topic(m_CONTROL_topics.SITE_REQ());
	subscribe_topic(m_CONTROL_topics.SITE_UNIT_REQ());
}

void CONTROL_MQTT_processor::publish(const bool on_connected)
{
	const bool on_connected_request = s_publish::request.is_set_reset() || on_connected;
	HOME_MQTT_processor::publish(on_connected_request);
	publish_topic(on_connected_request, s_publish::S_connection.is_set_reset(), m_CONTROL_topics.SITE_PWR_SRC(), static_cast<int>(m_control.S_connection()));
	const bool voltage = s_publish::voltage.is_set_reset();
	if (on_connected_request || voltage)
	{
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VL1(), m_control.voltage(CONTROL::ADC_CHANNELS::L1));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VL2(), m_control.voltage(CONTROL::ADC_CHANNELS::L2));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VL3(), m_control.voltage(CONTROL::ADC_CHANNELS::L3));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VGE(), m_control.voltage(CONTROL::ADC_CHANNELS::G));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VS1(), m_control.voltage(CONTROL::ADC_CHANNELS::S1));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VS2(), m_control.voltage(CONTROL::ADC_CHANNELS::S2));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VS3(), m_control.voltage(CONTROL::ADC_CHANNELS::S3));
		publish_topic(on_connected_request, voltage, m_CONTROL_topics.SITE_UNIT_VAU(), m_control.voltage(CONTROL::ADC_CHANNELS::A));
	}
	const bool gsm = s_publish::gsm.is_set_reset();
	if (on_connected_request || gsm)
	{
		const auto& modem = m_control.SIM800L();
		publish_topic(on_connected_request, gsm, m_CONTROL_topics.SITE_UNIT_GSM_ONL(), modem.connected());
		publish_topic(on_connected_request, gsm, m_CONTROL_topics.SITE_UNIT_GSM_OPR(), modem.get_operator());
		publish_topic(on_connected_request, gsm, m_CONTROL_topics.SITE_UNIT_GSM_RSS(), modem.get_RSSI_dBm().value_or(0));
	}
}

void CONTROL_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	HOME_MQTT_processor::on_DATA(topic, payload);
	if (m_CONTROL_topics.SITE_REQ() == topic || m_CONTROL_topics.SITE_UNIT_REQ() == topic)
	{
		s_publish::request.set();
	}
}
