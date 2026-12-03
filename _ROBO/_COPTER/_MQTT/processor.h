#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_COPTER/_MQTT/topics.h"
#include "_ROBO/_COPTER/copter.h"
#include "_ROBO/_COPTER/settings.h"

class COPTER_MQTT_processor final: public ROBO_MQTT_processor
{
	private:
		static constexpr auto __TAG = "COPTER_MQTT_processor";
		COPTER_settings& _settings;
		COPTER& _copter;
		COPTER_MQTT_topics& _MQTT_topics;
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
			_settings(settings),
			_copter(copter),
			_MQTT_topics(MQTT_topics)
		{}
};
