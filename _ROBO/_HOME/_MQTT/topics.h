#pragma once

#include "_ROBO/_MQTT/topics.h"

class HOME_MQTT_topics: public ROBO_MQTT_topics
{
	protected:
		HOME_MQTT_topics() = default;
		static constexpr auto PWR = "PWR";
		static constexpr auto SRC = "SRC";
		static constexpr auto DSM = "DSM";
		static constexpr auto CTL = "CTL";
		static constexpr auto CLM = "CLM";
	private:
		std::string SITE_PWR_SRC_;
		std::string SITE_UNIT_DSM_;
		std::string SITE_UNIT_DSM_CTL_;
		std::string SITE_UNIT_CLM_TMP_;
		std::string SITE_UNIT_CLM_HMD_;
		std::string SITE_UNIT_CLM_PRS_;
	protected:
		void set() override
		{
			ROBO_MQTT_topics::set();
			SITE_PWR_SRC_ = concatenate({SITE(), PWR, SRC});
			SITE_UNIT_DSM_ = concatenate({SITE_UNIT(), DSM});
			SITE_UNIT_DSM_CTL_ = concatenate({SITE_UNIT(), DSM, CTL});
			SITE_UNIT_CLM_TMP_ = concatenate({SITE_UNIT(), CLM, TMP});
			SITE_UNIT_CLM_HMD_ = concatenate({SITE_UNIT(), CLM, HMD});
			SITE_UNIT_CLM_PRS_ = concatenate({SITE_UNIT(), CLM, PRS});
		}
	public:
		const std::string& SITE_PWR_SRC() const
		{
			return SITE_PWR_SRC_;
		}
		const std::string& SITE_UNIT_DSM() const
		{
			return SITE_UNIT_DSM_;
		}
		const std::string& SITE_UNIT_DSM_CTL() const
		{
			return SITE_UNIT_DSM_CTL_;
		}
		const std::string& SITE_UNIT_CLM_TMP() const
		{
			return SITE_UNIT_CLM_TMP_;
		}
		const std::string& SITE_UNIT_CLM_HMD() const
		{
			return SITE_UNIT_CLM_HMD_;
		}
		const std::string& SITE_UNIT_CLM_PRS() const
		{
			return SITE_UNIT_CLM_PRS_;
		}
};
