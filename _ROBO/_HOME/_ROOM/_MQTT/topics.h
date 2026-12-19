#pragma once

#include "_ROBO/_HOME/_MQTT/topics.h"

class ROOM_MQTT_topics final: public HOME_MQTT_topics
{
	private:
		static constexpr auto OVR{"OVR"};
		static constexpr auto MOD{"MOD"};
		static constexpr auto HTN{"HTN"};
		static constexpr auto RMS{"RMS"};
		static constexpr auto TMR{"TMR"};
		static constexpr auto HON{"HON"};
		static constexpr auto HOF{"HOF"};
		static constexpr auto INC{"INC"};
		static constexpr auto DEC{"DEC"};
		static constexpr auto LGT{"LGT"};
		static constexpr auto MAX{"MAX"};
	private:
		static constexpr auto MAX_LIGHTS{4};
		std::string m_SITE_HTN_MOD_CTL;
		std::string m_SITE_UNIT_PWR_SRC;
		std::string m_SITE_UNIT_PWR_OVR;
		std::string m_SITE_UNIT_PWR_OVR_CTL;
		std::string m_SITE_UNIT_HTN_MOD;
		std::string m_SITE_UNIT_HTN_MOD_CTL;
		std::string m_SITE_UNIT_HTN_TMP;
		std::string m_SITE_UNIT_HTN_TMP_CTL;
		std::string m_SITE_UNIT_HTN_TMP_INC;
		std::string m_SITE_UNIT_HTN_TMP_DEC;
		std::string m_SITE_UNIT_RMS;
		std::string m_SITE_UNIT_RMS_CTL;
		std::string m_SITE_UNIT_RMS_TMR;
		std::string m_SITE_UNIT_RMS_TMR_CTL;
		std::string m_SITE_UNIT_RMS_TMR_HON;
		std::string m_SITE_UNIT_RMS_TMR_HON_INC;
		std::string m_SITE_UNIT_RMS_TMR_HON_DEC;
		std::string m_SITE_UNIT_RMS_TMR_HOF;
		std::string m_SITE_UNIT_RMS_TMR_HOF_INC;
		std::string m_SITE_UNIT_RMS_TMR_HOF_DEC;
		std::string m_SITE_LGT_CTL;
		std::string m_SITE_UNIT_LGT_MAX;
		std::string m_SITE_UNIT_LGT[MAX_LIGHTS];
		std::string m_SITE_UNIT_LGT_CTL[MAX_LIGHTS];
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			m_SITE_HTN_MOD_CTL = concatenate({SITE(), HTN, MOD, CTL});
			m_SITE_UNIT_PWR_SRC = concatenate({SITE_UNIT(), PWR, SRC});
			m_SITE_UNIT_PWR_OVR = concatenate({SITE_UNIT(), PWR, OVR});
			m_SITE_UNIT_PWR_OVR_CTL = concatenate({SITE_UNIT(), PWR, OVR, CTL});
			m_SITE_UNIT_HTN_MOD = concatenate({SITE_UNIT(), HTN, MOD});
			m_SITE_UNIT_HTN_MOD_CTL = concatenate({SITE_UNIT(), HTN, MOD, CTL});
			m_SITE_UNIT_HTN_TMP = concatenate({SITE_UNIT(), HTN, TMP});
			m_SITE_UNIT_HTN_TMP_CTL = concatenate({SITE_UNIT(), HTN, TMP, CTL});
			m_SITE_UNIT_HTN_TMP_INC = concatenate({SITE_UNIT(), HTN, TMP, INC});
			m_SITE_UNIT_HTN_TMP_DEC = concatenate({SITE_UNIT(), HTN, TMP, DEC});
			m_SITE_UNIT_RMS = concatenate({SITE_UNIT(), RMS});
			m_SITE_UNIT_RMS_CTL = concatenate({SITE_UNIT(), RMS, CTL});
			m_SITE_UNIT_RMS_TMR = concatenate({SITE_UNIT(), RMS, TMR});
			m_SITE_UNIT_RMS_TMR_CTL = concatenate({SITE_UNIT(), RMS, TMR, CTL});
			m_SITE_UNIT_RMS_TMR_HON = concatenate({SITE_UNIT(), RMS, TMR, HON});
			m_SITE_UNIT_RMS_TMR_HON_INC = concatenate({SITE_UNIT(), RMS, TMR, HON, INC});
			m_SITE_UNIT_RMS_TMR_HON_DEC = concatenate({SITE_UNIT(), RMS, TMR, HON, DEC});
			m_SITE_UNIT_RMS_TMR_HOF = concatenate({SITE_UNIT(), RMS, TMR, HOF});
			m_SITE_UNIT_RMS_TMR_HOF_INC = concatenate({SITE_UNIT(), RMS, TMR, HOF, INC});
			m_SITE_UNIT_RMS_TMR_HOF_DEC = concatenate({SITE_UNIT(), RMS, TMR, HOF, DEC});
			m_SITE_LGT_CTL = concatenate({SITE(), LGT, CTL});
			m_SITE_UNIT_LGT_MAX = concatenate({SITE_UNIT(), LGT, MAX});
			for (int light = 0; light < MAX_LIGHTS; ++light)
			{
				m_SITE_UNIT_LGT[light] = concatenate({SITE_UNIT(), LGT, std::to_string(light + 1)});
				m_SITE_UNIT_LGT_CTL[light] = concatenate({SITE_UNIT(), LGT, CTL, std::to_string(light + 1)});
			}
		}
	public:
		static ROOM_MQTT_topics& instance()
		{
			static ROOM_MQTT_topics topics;
			return topics;
		}

		const std::string& SITE_HTN_MOD_CTL() const
		{
			return m_SITE_HTN_MOD_CTL;
		}
		const std::string& SITE_UNIT_PWR_SRC() const
		{
			return m_SITE_UNIT_PWR_SRC;
		}
		const std::string& SITE_UNIT_PWR_OVR() const
		{
			return m_SITE_UNIT_PWR_OVR;
		}
		const std::string& SITE_UNIT_PWR_OVR_CTL() const
		{
			return m_SITE_UNIT_PWR_OVR_CTL;
		}
		const std::string& SITE_UNIT_HTN_MOD() const
		{
			return m_SITE_UNIT_HTN_MOD;
		}
		const std::string& SITE_UNIT_HTN_MOD_CTL() const
		{
			return m_SITE_UNIT_HTN_MOD_CTL;
		}
		const std::string& SITE_UNIT_HTN_TMP() const
		{
			return m_SITE_UNIT_HTN_TMP;
		}
		const std::string& SITE_UNIT_HTN_TMP_CTL() const
		{
			return m_SITE_UNIT_HTN_TMP_CTL;
		}
		const std::string& SITE_UNIT_HTN_TMP_INC() const
		{
			return m_SITE_UNIT_HTN_TMP_INC;
		}
		const std::string& SITE_UNIT_HTN_TMP_DEC() const
		{
			return m_SITE_UNIT_HTN_TMP_DEC;
		}
		const std::string& SITE_UNIT_RMS() const
		{
			return m_SITE_UNIT_RMS;
		}
		const std::string& SITE_UNIT_RMS_CTL() const
		{
			return m_SITE_UNIT_RMS_CTL;
		}
		const std::string& SITE_UNIT_RMS_TMR() const
		{
			return m_SITE_UNIT_RMS_TMR;
		}
		const std::string& SITE_UNIT_RMS_TMR_CTL() const
		{
			return m_SITE_UNIT_RMS_TMR_CTL;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON() const
		{
			return m_SITE_UNIT_RMS_TMR_HON;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON_INC() const
		{
			return m_SITE_UNIT_RMS_TMR_HON_INC;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON_DEC() const
		{
			return m_SITE_UNIT_RMS_TMR_HON_DEC;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF() const
		{
			return m_SITE_UNIT_RMS_TMR_HOF;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF_INC() const
		{
			return m_SITE_UNIT_RMS_TMR_HOF_INC;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF_DEC() const
		{
			return m_SITE_UNIT_RMS_TMR_HOF_DEC;
		}
		const std::string& SITE_LGT_CTL() const
		{
			return m_SITE_LGT_CTL;
		}
		std::string_view UNIT() const
		{
			return std::string_view(SITE_UNIT()).substr(SITE().size() + 1);
		}
		const std::string& SITE_UNIT_LGT_MAX() const
		{
			return m_SITE_UNIT_LGT_MAX;
		}
		const std::string& SITE_UNIT_LGT(const uint8_t light) const
		{
			return m_SITE_UNIT_LGT[light >= MAX_LIGHTS ? MAX_LIGHTS - 1 : light];
		}
		const std::string& SITE_UNIT_LGT_CTL(const uint8_t light) const
		{
			return m_SITE_UNIT_LGT_CTL[light >= MAX_LIGHTS ? MAX_LIGHTS - 1 : light];
		}
	private:
		ROOM_MQTT_topics() = default;
};
