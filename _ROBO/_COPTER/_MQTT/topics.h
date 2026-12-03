#pragma once

#include "_ROBO/_MQTT/topics.h"

class COPTER_MQTT_topics final: public ROBO_MQTT_topics
{
	public:
		static COPTER_MQTT_topics& instance()
		{
			static COPTER_MQTT_topics topics;
			return topics;
		}
	private:
		COPTER_MQTT_topics() = default;
};
