#pragma once

#include "_ROBO/_HOME/_MQTT/topics.h"

class ROOM_MQTT_topics final: public HOME_MQTT_topics
{
	private:
		static constexpr auto OVR = "OVR";
		static constexpr auto MOD = "MOD";
		static constexpr auto HTN = "HTN";
		static constexpr auto RMS = "RMS";
		static constexpr auto TMR = "TMR";
		static constexpr auto HON = "HON";
		static constexpr auto HOF = "HOF";
		static constexpr auto INC = "INC";
		static constexpr auto DEC = "DEC";
		static constexpr auto LGT = "LGT";
	private:
		static constexpr auto MAX_LIGHTS = 4;
		std::string _SITE_HTN_MOD_CTL;
		std::string _SITE_UNIT_PWR_SRC;
		std::string _SITE_UNIT_PWR_OVR;
		std::string _SITE_UNIT_PWR_OVR_CTL;
		std::string _SITE_UNIT_HTN_MOD;
		std::string _SITE_UNIT_HTN_MOD_CTL;
		std::string _SITE_UNIT_HTN_TMP;
		std::string _SITE_UNIT_HTN_TMP_INC;
		std::string _SITE_UNIT_HTN_TMP_DEC;
		std::string _SITE_UNIT_RMS;
		std::string _SITE_UNIT_RMS_CTL;
		std::string _SITE_UNIT_RMS_TMR;
		std::string _SITE_UNIT_RMS_TMR_CTL;
		std::string _SITE_UNIT_RMS_TMR_HON;
		std::string _SITE_UNIT_RMS_TMR_HON_INC;
		std::string _SITE_UNIT_RMS_TMR_HON_DEC;
		std::string _SITE_UNIT_RMS_TMR_HOF;
		std::string _SITE_UNIT_RMS_TMR_HOF_INC;
		std::string _SITE_UNIT_RMS_TMR_HOF_DEC;
		std::string _SITE_UNIT_LGT[MAX_LIGHTS];
		std::string _SITE_UNIT_LGT_CTL[MAX_LIGHTS];
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			_SITE_HTN_MOD_CTL = concatenate({SITE(), HTN, MOD, CTL});
			_SITE_UNIT_PWR_SRC = concatenate({SITE_UNIT(), PWR, SRC});
			_SITE_UNIT_PWR_OVR = concatenate({SITE_UNIT(), PWR, OVR});
			_SITE_UNIT_PWR_OVR_CTL = concatenate({SITE_UNIT(), PWR, OVR, CTL});
			_SITE_UNIT_HTN_MOD = concatenate({SITE_UNIT(), HTN, MOD});
			_SITE_UNIT_HTN_MOD_CTL = concatenate({SITE_UNIT(), HTN, MOD, CTL});
			_SITE_UNIT_HTN_TMP = concatenate({SITE_UNIT(), HTN, TMP});
			_SITE_UNIT_HTN_TMP_INC = concatenate({SITE_UNIT(), HTN, TMP, INC});
			_SITE_UNIT_HTN_TMP_DEC = concatenate({SITE_UNIT(), HTN, TMP, DEC});
			_SITE_UNIT_RMS = concatenate({SITE_UNIT(), RMS});
			_SITE_UNIT_RMS_CTL = concatenate({SITE_UNIT(), RMS, CTL});
			_SITE_UNIT_RMS_TMR = concatenate({SITE_UNIT(), RMS, TMR});
			_SITE_UNIT_RMS_TMR_CTL = concatenate({SITE_UNIT(), RMS, TMR, CTL});
			_SITE_UNIT_RMS_TMR_HON = concatenate({SITE_UNIT(), RMS, TMR, HON});
			_SITE_UNIT_RMS_TMR_HON_INC = concatenate({SITE_UNIT(), RMS, TMR, HON, INC});
			_SITE_UNIT_RMS_TMR_HON_DEC = concatenate({SITE_UNIT(), RMS, TMR, HON, DEC});
			_SITE_UNIT_RMS_TMR_HOF = concatenate({SITE_UNIT(), RMS, TMR, HOF});
			_SITE_UNIT_RMS_TMR_HOF_INC = concatenate({SITE_UNIT(), RMS, TMR, HOF, INC});
			_SITE_UNIT_RMS_TMR_HOF_DEC = concatenate({SITE_UNIT(), RMS, TMR, HOF, DEC});
			for (int light = 0; light < MAX_LIGHTS; ++light)
			{
				_SITE_UNIT_LGT[light] = concatenate({SITE_UNIT(), LGT, std::to_string(light + 1)});
				_SITE_UNIT_LGT_CTL[light] = concatenate({SITE_UNIT(), LGT, CTL, std::to_string(light + 1)});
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
			return _SITE_HTN_MOD_CTL;
		}
		const std::string& SITE_UNIT_PWR_SRC() const
		{
			return _SITE_UNIT_PWR_SRC;
		}
		const std::string& SITE_UNIT_PWR_OVR() const
		{
			return _SITE_UNIT_PWR_OVR;
		}
		const std::string& SITE_UNIT_PWR_OVR_CTL() const
		{
			return _SITE_UNIT_PWR_OVR_CTL;
		}
		const std::string& SITE_UNIT_HTN_MOD() const
		{
			return _SITE_UNIT_HTN_MOD;
		}
		const std::string& SITE_UNIT_HTN_MOD_CTL() const
		{
			return _SITE_UNIT_HTN_MOD_CTL;
		}
		const std::string& SITE_UNIT_HTN_TMP() const
		{
			return _SITE_UNIT_HTN_TMP;
		}
		const std::string& SITE_UNIT_HTN_TMP_INC() const
		{
			return _SITE_UNIT_HTN_TMP_INC;
		}
		const std::string& SITE_UNIT_HTN_TMP_DEC() const
		{
			return _SITE_UNIT_HTN_TMP_DEC;
		}
		const std::string& SITE_UNIT_RMS() const
		{
			return _SITE_UNIT_RMS;
		}
		const std::string& SITE_UNIT_RMS_CTL() const
		{
			return _SITE_UNIT_RMS_CTL;
		}
		const std::string& SITE_UNIT_RMS_TMR() const
		{
			return _SITE_UNIT_RMS_TMR;
		}
		const std::string& SITE_UNIT_RMS_TMR_CTL() const
		{
			return _SITE_UNIT_RMS_TMR_CTL;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON() const
		{
			return _SITE_UNIT_RMS_TMR_HON;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON_INC() const
		{
			return _SITE_UNIT_RMS_TMR_HON_INC;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON_DEC() const
		{
			return _SITE_UNIT_RMS_TMR_HON_DEC;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF() const
		{
			return _SITE_UNIT_RMS_TMR_HOF;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF_INC() const
		{
			return _SITE_UNIT_RMS_TMR_HOF_INC;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF_DEC() const
		{
			return _SITE_UNIT_RMS_TMR_HOF_DEC;
		}
		const std::string& SITE_UNIT_LGT(const uint8_t light) const
		{
			return _SITE_UNIT_LGT[light >= MAX_LIGHTS ? MAX_LIGHTS - 1 : light];
		}
		const std::string& SITE_UNIT_LGT_CTL(const uint8_t light) const
		{
			return _SITE_UNIT_LGT_CTL[light >= MAX_LIGHTS ? MAX_LIGHTS - 1 : light];
		}
	private:
		ROOM_MQTT_topics() = default;
};
