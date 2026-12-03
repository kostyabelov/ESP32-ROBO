#pragma once

#include "_ROBO/_MQTT/topics.h"

class WST_MQTT_topics final: public ROBO_MQTT_topics
{
	private:
		std::string _SITE_UNIT_TMP;
		std::string _SITE_UNIT_HMD;
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
			_SITE_UNIT_TMP = concatenate({SITE_UNIT(), __TMP});
			_SITE_UNIT_HMD = concatenate({SITE_UNIT(), __HMD});
		}
	public:
		static WST_MQTT_topics& instance()
		{
			static WST_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_UNIT_TMP() const
		{
			return _SITE_UNIT_TMP;
		}
		const std::string& SITE_UNIT_HMD() const
		{
			return _SITE_UNIT_HMD;
		}
	private:
		WST_MQTT_topics() = default;
};
