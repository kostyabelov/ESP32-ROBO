#pragma once

#include "_ROBO/_MQTT/topics.h"

class WST_MQTT_topics final: public ROBO_MQTT_topics
{
	private:
		std::string SITE_UNIT_TMP_;
		std::string SITE_UNIT_HMD_;
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
			SITE_UNIT_TMP_ = concatenate({SITE_UNIT(), TMP});
			SITE_UNIT_HMD_ = concatenate({SITE_UNIT(), HMD});
		}
	public:
		static WST_MQTT_topics& instance()
		{
			static WST_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_UNIT_TMP() const
		{
			return SITE_UNIT_TMP_;
		}
		const std::string& SITE_UNIT_HMD() const
		{
			return SITE_UNIT_HMD_;
		}
	private:
		WST_MQTT_topics() = default;
};
