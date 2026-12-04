#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_COPTER/_MQTT/topics.h"
#include "_ROBO/_COPTER/copter.h"
#include "_ROBO/_COPTER/settings.h"

class COPTER_MQTT_processor final: public ROBO_MQTT_processor
{
	private:
		static constexpr auto TAG = "COPTER_MQTT_processor";
		COPTER_settings& m_settings;
		COPTER& m_copter;
		COPTER_MQTT_topics& m_MQTT_topics;
	protected:
		void on_DATA(const std::string& topic, const std::string& payload) override;
		void publish(const bool on_connected = false) override;
		void subscribe() override;
	public:
		static COPTER_MQTT_processor& instance(COPTER_settings& settings, COPTER_MQTT_topics& MQTT_topics, COPTER& copter)
		{
			static COPTER_MQTT_processor processor(settings, MQTT_topics, copter);
			return processor;
		}
	private:
		COPTER_MQTT_processor(COPTER_settings& settings, COPTER_MQTT_topics& MQTT_topics, COPTER& copter):
			ROBO_MQTT_processor(settings, MQTT_topics),
			m_settings(settings),
			m_copter(copter),
			m_MQTT_topics(MQTT_topics)
		{}
};
