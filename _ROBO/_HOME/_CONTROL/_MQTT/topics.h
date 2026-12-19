#pragma once

#include "_ROBO/_HOME/_MQTT/topics.h"

class CONTROL_MQTT_topics final: public HOME_MQTT_topics
{
	private:
		static constexpr auto VL1{"VL1"};
		static constexpr auto VL2{"VL2"};
		static constexpr auto VL3{"VL3"};
		static constexpr auto VGE{"VGE"};
		static constexpr auto VS1{"VS1"};
		static constexpr auto VS2{"VS2"};
		static constexpr auto VS3{"VS3"};
		static constexpr auto VAU{"VAU"};
		static constexpr auto GSM{"GSM"};
		static constexpr auto OPR{"OPR"};
		static constexpr auto RSS{"RSS"};
		std::string m_SITE_UNIT_VL1;
		std::string m_SITE_UNIT_VL2;
		std::string m_SITE_UNIT_VL3;
		std::string m_SITE_UNIT_VGE;
		std::string m_SITE_UNIT_VS1;
		std::string m_SITE_UNIT_VS2;
		std::string m_SITE_UNIT_VS3;
		std::string m_SITE_UNIT_VAU;
		std::string m_SITE_UNIT_GSM_ONL;
		std::string m_SITE_UNIT_GSM_OPR;
		std::string m_SITE_UNIT_GSM_RSS;
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			m_SITE_UNIT_VL1 = concatenate({SITE_UNIT(), VL1});
			m_SITE_UNIT_VL2 = concatenate({SITE_UNIT(), VL2});
			m_SITE_UNIT_VL3 = concatenate({SITE_UNIT(), VL3});
			m_SITE_UNIT_VGE = concatenate({SITE_UNIT(), VGE});
			m_SITE_UNIT_VS1 = concatenate({SITE_UNIT(), VS1});
			m_SITE_UNIT_VS2 = concatenate({SITE_UNIT(), VS2});
			m_SITE_UNIT_VS3 = concatenate({SITE_UNIT(), VS3});
			m_SITE_UNIT_VAU = concatenate({SITE_UNIT(), VAU});
			m_SITE_UNIT_GSM_ONL = concatenate({SITE_UNIT(), GSM, ONL});
			m_SITE_UNIT_GSM_OPR = concatenate({SITE_UNIT(), GSM, OPR});
			m_SITE_UNIT_GSM_RSS = concatenate({SITE_UNIT(), GSM, RSS});
		}
	public:
		static CONTROL_MQTT_topics& instance()
		{
			static CONTROL_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_UNIT_VL1() const
		{
			return m_SITE_UNIT_VL1;
		}
		const std::string& SITE_UNIT_VL2() const
		{
			return m_SITE_UNIT_VL2;
		}
		const std::string& SITE_UNIT_VL3() const
		{
			return m_SITE_UNIT_VL3;
		}
		const std::string& SITE_UNIT_VGE() const
		{
			return m_SITE_UNIT_VGE;
		}
		const std::string& SITE_UNIT_VS1() const
		{
			return m_SITE_UNIT_VS1;
		}
		const std::string& SITE_UNIT_VS2() const
		{
			return m_SITE_UNIT_VS2;
		}
		const std::string& SITE_UNIT_VS3() const
		{
			return m_SITE_UNIT_VS3;
		}
		const std::string& SITE_UNIT_VAU() const
		{
			return m_SITE_UNIT_VAU;
		}
		const std::string& SITE_UNIT_GSM_ONL() const
		{
			return m_SITE_UNIT_GSM_ONL;
		}
		const std::string& SITE_UNIT_GSM_OPR() const
		{
			return m_SITE_UNIT_GSM_OPR;
		}
		const std::string& SITE_UNIT_GSM_RSS() const
		{
			return m_SITE_UNIT_GSM_RSS;
		}
	private:
		CONTROL_MQTT_topics() = default;
};
