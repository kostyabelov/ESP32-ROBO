#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_COPTER/_MQTT/topics.h"
#include "_ROBO/_COPTER/copter.h"
#include "_ROBO/_COPTER/settings.h"

class COPTER_MQTT_processor: public ROBO_MQTT_processor
{
	private:
		static constexpr auto __TAG = "COPTER_MQTT_processor";
		COPTER_settings& _settings;
		COPTER& _copter;
		COPTER_MQTT_topics _topics;
	protected:
		void on_DATA(const std::string& topic, const std::string& payload) override;
		void publish(const bool on_connected = false) override;
		void subscribe() override;
	public:
		COPTER_MQTT_processor(COPTER_settings& settings, COPTER& copter):
			ROBO_MQTT_processor(settings),
			_settings(settings),
			_copter(copter)
		{}
};
