#pragma once

#include "_ROBO/_HOME/_MQTT/topics.h"

class CONTROL_MQTT_topics final: public HOME_MQTT_topics
{
	private:
		static constexpr auto __VL1 = "VL1";
		static constexpr auto __VL2 = "VL2";
		static constexpr auto __VL3 = "VL3";
		static constexpr auto __VGE = "VGE";
		static constexpr auto __VS1 = "VS1";
		static constexpr auto __VS2 = "VS2";
		static constexpr auto __VS3 = "VS3";
		static constexpr auto __VAU = "VAU";
		std::string _SITE_UNIT_VL1;
		std::string _SITE_UNIT_VL2;
		std::string _SITE_UNIT_VL3;
		std::string _SITE_UNIT_VGE;
		std::string _SITE_UNIT_VS1;
		std::string _SITE_UNIT_VS2;
		std::string _SITE_UNIT_VS3;
		std::string _SITE_UNIT_VAU;
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			_SITE_UNIT_VL1 = concatenate({SITE_UNIT(), __VL1});
			_SITE_UNIT_VL2 = concatenate({SITE_UNIT(), __VL2});
			_SITE_UNIT_VL3 = concatenate({SITE_UNIT(), __VL3});
			_SITE_UNIT_VGE = concatenate({SITE_UNIT(), __VGE});
			_SITE_UNIT_VS1 = concatenate({SITE_UNIT(), __VS1});
			_SITE_UNIT_VS2 = concatenate({SITE_UNIT(), __VS2});
			_SITE_UNIT_VS3 = concatenate({SITE_UNIT(), __VS3});
			_SITE_UNIT_VAU = concatenate({SITE_UNIT(), __VAU});
		}
	public:
		static CONTROL_MQTT_topics& instance()
		{
			static CONTROL_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_UNIT_VL1() const
		{
			return _SITE_UNIT_VL1;
		}
		const std::string& SITE_UNIT_VL2() const
		{
			return _SITE_UNIT_VL2;
		}
		const std::string& SITE_UNIT_VL3() const
		{
			return _SITE_UNIT_VL3;
		}
		const std::string& SITE_UNIT_VGE() const
		{
			return _SITE_UNIT_VGE;
		}
		const std::string& SITE_UNIT_VS1() const
		{
			return _SITE_UNIT_VS1;
		}
		const std::string& SITE_UNIT_VS2() const
		{
			return _SITE_UNIT_VS2;
		}
		const std::string& SITE_UNIT_VS3() const
		{
			return _SITE_UNIT_VS3;
		}
		const std::string& SITE_UNIT_VAU() const
		{
			return _SITE_UNIT_VAU;
		}
	private:
		CONTROL_MQTT_topics() = default;
};
