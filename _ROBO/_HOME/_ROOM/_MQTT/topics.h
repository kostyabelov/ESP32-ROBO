#pragma once

#include "_ROBO/_HOME/_MQTT/topics.h"

class ROOM_MQTT_topics final: public HOME_MQTT_topics
{
	private:
		static constexpr auto __OVR = "OVR";
		static constexpr auto __MOD = "MOD";
		static constexpr auto __HTN = "HTN";
		static constexpr auto __RMS = "RMS";
		static constexpr auto __TMR = "TMR";
		static constexpr auto __HON = "HON";
		static constexpr auto __HOF = "HOF";
		static constexpr auto __INC = "INC";
		static constexpr auto __DEC = "DEC";
		static constexpr auto __LGT = "LGT";
	private:
		static constexpr auto __max_lights = 4;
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
		std::string _SITE_UNIT_LGT[__max_lights];
		std::string _SITE_UNIT_LGT_CTL[__max_lights];
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			_SITE_HTN_MOD_CTL = concatenate({SITE(), __HTN, __MOD, __CTL});
			_SITE_UNIT_PWR_SRC = concatenate({SITE_UNIT(), __PWR, __SRC});
			_SITE_UNIT_PWR_OVR = concatenate({SITE_UNIT(), __PWR, __OVR});
			_SITE_UNIT_PWR_OVR_CTL = concatenate({SITE_UNIT(), __PWR, __OVR, __CTL});
			_SITE_UNIT_HTN_MOD = concatenate({SITE_UNIT(), __HTN, __MOD});
			_SITE_UNIT_HTN_MOD_CTL = concatenate({SITE_UNIT(), __HTN, __MOD, __CTL});
			_SITE_UNIT_HTN_TMP = concatenate({SITE_UNIT(), __HTN, __TMP});
			_SITE_UNIT_HTN_TMP_INC = concatenate({SITE_UNIT(), __HTN, __TMP, __INC});
			_SITE_UNIT_HTN_TMP_DEC = concatenate({SITE_UNIT(), __HTN, __TMP, __DEC});
			_SITE_UNIT_RMS = concatenate({SITE_UNIT(), __RMS});
			_SITE_UNIT_RMS_CTL = concatenate({SITE_UNIT(), __RMS, __CTL});
			_SITE_UNIT_RMS_TMR = concatenate({SITE_UNIT(), __RMS, __TMR});
			_SITE_UNIT_RMS_TMR_CTL = concatenate({SITE_UNIT(), __RMS, __TMR, __CTL});
			_SITE_UNIT_RMS_TMR_HON = concatenate({SITE_UNIT(), __RMS, __TMR, __HON});
			_SITE_UNIT_RMS_TMR_HON_INC = concatenate({SITE_UNIT(), __RMS, __TMR, __HON, __INC});
			_SITE_UNIT_RMS_TMR_HON_DEC = concatenate({SITE_UNIT(), __RMS, __TMR, __HON, __DEC});
			_SITE_UNIT_RMS_TMR_HOF = concatenate({SITE_UNIT(), __RMS, __TMR, __HOF});
			_SITE_UNIT_RMS_TMR_HOF_INC = concatenate({SITE_UNIT(), __RMS, __TMR, __HOF, __INC});
			_SITE_UNIT_RMS_TMR_HOF_DEC = concatenate({SITE_UNIT(), __RMS, __TMR, __HOF, __DEC});
			for (int light = 0; light < __max_lights; ++light)
			{
				_SITE_UNIT_LGT[light] = concatenate({SITE_UNIT(), __LGT, std::to_string(light + 1)});
				_SITE_UNIT_LGT_CTL[light] = concatenate({SITE_UNIT(), __LGT, __CTL, std::to_string(light + 1)});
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
			return _SITE_UNIT_LGT[light >= __max_lights ? __max_lights - 1 : light];
		}
		const std::string& SITE_UNIT_LGT_CTL(const uint8_t light) const
		{
			return _SITE_UNIT_LGT_CTL[light >= __max_lights ? __max_lights - 1 : light];
		}
	private:
		ROOM_MQTT_topics() = default;
};
