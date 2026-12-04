#pragma once

#include "_ROBO/_MQTT/topics.h"

class WST_MQTT_topics final: public ROBO_MQTT_topics
{
	private:
		std::string m_SITE_UNIT_TMP;
		std::string m_SITE_UNIT_HMD;
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
			m_SITE_UNIT_TMP = concatenate({SITE_UNIT(), TMP});
			m_SITE_UNIT_HMD = concatenate({SITE_UNIT(), HMD});
		}
	public:
		static WST_MQTT_topics& instance()
		{
			static WST_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_UNIT_TMP() const
		{
			return m_SITE_UNIT_TMP;
		}
		const std::string& SITE_UNIT_HMD() const
		{
			return m_SITE_UNIT_HMD;
		}
	private:
		WST_MQTT_topics() = default;
};
