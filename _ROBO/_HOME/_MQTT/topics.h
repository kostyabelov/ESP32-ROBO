#pragma once

#include "_ROBO/_MQTT/topics.h"

class HOME_MQTT_topics: public ROBO_MQTT_topics
{
	protected:
		HOME_MQTT_topics() = default;
		static constexpr auto PWR{"PWR"};
		static constexpr auto SRC{"SRC"};
		static constexpr auto DSM{"DSM"};
		static constexpr auto CTL{"CTL"};
		static constexpr auto CLM{"CLM"};
		static constexpr auto DST{"DST"};
	private:
		std::string m_SITE_PWR_SRC;
		std::string m_SITE_UNIT_DSM;
		std::string m_SITE_UNIT_DSM_CTL;
		std::string m_SITE_UNIT_CLM_TMP;
		std::string m_SITE_UNIT_CLM_HMD;
		std::string m_SITE_UNIT_CLM_PRS;
		std::string m_SITE_UNIT_DST;
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
			m_SITE_PWR_SRC = concatenate({SITE(), PWR, SRC});
			m_SITE_UNIT_DSM = concatenate({SITE_UNIT(), DSM});
			m_SITE_UNIT_DSM_CTL = concatenate({SITE_UNIT(), DSM, CTL});
			m_SITE_UNIT_CLM_TMP = concatenate({SITE_UNIT(), CLM, TMP});
			m_SITE_UNIT_CLM_HMD = concatenate({SITE_UNIT(), CLM, HMD});
			m_SITE_UNIT_CLM_PRS = concatenate({SITE_UNIT(), CLM, PRS});
			m_SITE_UNIT_DST = concatenate({SITE_UNIT(), DST});
		}
	public:
		const std::string& SITE_PWR_SRC() const
		{
			return m_SITE_PWR_SRC;
		}
		const std::string& SITE_UNIT_DSM() const
		{
			return m_SITE_UNIT_DSM;
		}
		const std::string& SITE_UNIT_DSM_CTL() const
		{
			return m_SITE_UNIT_DSM_CTL;
		}
		const std::string& SITE_UNIT_CLM_TMP() const
		{
			return m_SITE_UNIT_CLM_TMP;
		}
		const std::string& SITE_UNIT_CLM_HMD() const
		{
			return m_SITE_UNIT_CLM_HMD;
		}
		const std::string& SITE_UNIT_CLM_PRS() const
		{
			return m_SITE_UNIT_CLM_PRS;
		}
		const std::string& SITE_UNIT_DST() const
		{
			return m_SITE_UNIT_DST;
		}
};
