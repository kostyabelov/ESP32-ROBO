#pragma once

#include "_ROBO/_MQTT/topics.h"

class COPTER_MQTT_topics: public ROBO_MQTT_topics
{
	protected:
	private:
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
		}
	public:
};
