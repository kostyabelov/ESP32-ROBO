#pragma once

#include "_ROBO/_HOME/_MQTT/topics.h"

class CONTROL_MQTT_topics final: public HOME_MQTT_topics
{
	private:
		static constexpr auto VL1 = "VL1";
		static constexpr auto VL2 = "VL2";
		static constexpr auto VL3 = "VL3";
		static constexpr auto VGE = "VGE";
		static constexpr auto VS1 = "VS1";
		static constexpr auto VS2 = "VS2";
		static constexpr auto VS3 = "VS3";
		static constexpr auto VAU = "VAU";
		std::string SITE_UNIT_VL1_;
		std::string SITE_UNIT_VL2_;
		std::string SITE_UNIT_VL3_;
		std::string SITE_UNIT_VGE_;
		std::string SITE_UNIT_VS1_;
		std::string SITE_UNIT_VS2_;
		std::string SITE_UNIT_VS3_;
		std::string SITE_UNIT_VAU_;
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			SITE_UNIT_VL1_ = concatenate({SITE_UNIT(), VL1});
			SITE_UNIT_VL2_ = concatenate({SITE_UNIT(), VL2});
			SITE_UNIT_VL3_ = concatenate({SITE_UNIT(), VL3});
			SITE_UNIT_VGE_ = concatenate({SITE_UNIT(), VGE});
			SITE_UNIT_VS1_ = concatenate({SITE_UNIT(), VS1});
			SITE_UNIT_VS2_ = concatenate({SITE_UNIT(), VS2});
			SITE_UNIT_VS3_ = concatenate({SITE_UNIT(), VS3});
			SITE_UNIT_VAU_ = concatenate({SITE_UNIT(), VAU});
		}
	public:
		static CONTROL_MQTT_topics& instance()
		{
			static CONTROL_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_UNIT_VL1() const
		{
			return SITE_UNIT_VL1_;
		}
		const std::string& SITE_UNIT_VL2() const
		{
			return SITE_UNIT_VL2_;
		}
		const std::string& SITE_UNIT_VL3() const
		{
			return SITE_UNIT_VL3_;
		}
		const std::string& SITE_UNIT_VGE() const
		{
			return SITE_UNIT_VGE_;
		}
		const std::string& SITE_UNIT_VS1() const
		{
			return SITE_UNIT_VS1_;
		}
		const std::string& SITE_UNIT_VS2() const
		{
			return SITE_UNIT_VS2_;
		}
		const std::string& SITE_UNIT_VS3() const
		{
			return SITE_UNIT_VS3_;
		}
		const std::string& SITE_UNIT_VAU() const
		{
			return SITE_UNIT_VAU_;
		}
	private:
		CONTROL_MQTT_topics() = default;
};
