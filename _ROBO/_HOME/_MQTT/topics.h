#pragma once

#include "_ROBO/_MQTT/topics.h"

class HOME_MQTT_topics: public ROBO_MQTT_topics
{
	protected:
		HOME_MQTT_topics() = default;
		static constexpr auto __PWR = "PWR";
		static constexpr auto __SRC = "SRC";
		static constexpr auto __DSM = "DSM";
		static constexpr auto __CTL = "CTL";
		static constexpr auto __CLM = "CLM";
	private:
		std::string _SITE_PWR_SRC;
		std::string _SITE_UNIT_DSM;
		std::string _SITE_UNIT_DSM_CTL;
		std::string _SITE_UNIT_CLM_TMP;
		std::string _SITE_UNIT_CLM_HMD;
		std::string _SITE_UNIT_CLM_PRS;
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
			_SITE_PWR_SRC = concatenate({SITE(), __PWR, __SRC});
			_SITE_UNIT_DSM = concatenate({SITE_UNIT(), __DSM});
			_SITE_UNIT_DSM_CTL = concatenate({SITE_UNIT(), __DSM, __CTL});
			_SITE_UNIT_CLM_TMP = concatenate({SITE_UNIT(), __CLM, __TMP});
			_SITE_UNIT_CLM_HMD = concatenate({SITE_UNIT(), __CLM, __HMD});
			_SITE_UNIT_CLM_PRS = concatenate({SITE_UNIT(), __CLM, __PRS});
		}
	public:
		const std::string& SITE_PWR_SRC() const
		{
			return _SITE_PWR_SRC;
		}
		const std::string& SITE_UNIT_DSM() const
		{
			return _SITE_UNIT_DSM;
		}
		const std::string& SITE_UNIT_DSM_CTL() const
		{
			return _SITE_UNIT_DSM_CTL;
		}
		const std::string& SITE_UNIT_CLM_TMP() const
		{
			return _SITE_UNIT_CLM_TMP;
		}
		const std::string& SITE_UNIT_CLM_HMD() const
		{
			return _SITE_UNIT_CLM_HMD;
		}
		const std::string& SITE_UNIT_CLM_PRS() const
		{
			return _SITE_UNIT_CLM_PRS;
		}
};
