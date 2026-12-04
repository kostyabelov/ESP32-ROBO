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
		std::string SITE_HTN_MOD_CTL_;
		std::string SITE_UNIT_PWR_SRC_;
		std::string SITE_UNIT_PWR_OVR_;
		std::string SITE_UNIT_PWR_OVR_CTL_;
		std::string SITE_UNIT_HTN_MOD_;
		std::string SITE_UNIT_HTN_MOD_CTL_;
		std::string SITE_UNIT_HTN_TMP_;
		std::string SITE_UNIT_HTN_TMP_INC_;
		std::string SITE_UNIT_HTN_TMP_DEC_;
		std::string SITE_UNIT_RMS_;
		std::string SITE_UNIT_RMS_CTL_;
		std::string SITE_UNIT_RMS_TMR_;
		std::string SITE_UNIT_RMS_TMR_CTL_;
		std::string SITE_UNIT_RMS_TMR_HON_;
		std::string SITE_UNIT_RMS_TMR_HON_INC_;
		std::string SITE_UNIT_RMS_TMR_HON_DEC_;
		std::string SITE_UNIT_RMS_TMR_HOF_;
		std::string SITE_UNIT_RMS_TMR_HOF_INC_;
		std::string SITE_UNIT_RMS_TMR_HOF_DEC_;
		std::string SITE_UNIT_LGT_[MAX_LIGHTS];
		std::string SITE_UNIT_LGT_CTL_[MAX_LIGHTS];
	protected:
		void set() override
		{
			HOME_MQTT_topics::set();
			SITE_HTN_MOD_CTL_ = concatenate({SITE(), HTN, MOD, CTL});
			SITE_UNIT_PWR_SRC_ = concatenate({SITE_UNIT(), PWR, SRC});
			SITE_UNIT_PWR_OVR_ = concatenate({SITE_UNIT(), PWR, OVR});
			SITE_UNIT_PWR_OVR_CTL_ = concatenate({SITE_UNIT(), PWR, OVR, CTL});
			SITE_UNIT_HTN_MOD_ = concatenate({SITE_UNIT(), HTN, MOD});
			SITE_UNIT_HTN_MOD_CTL_ = concatenate({SITE_UNIT(), HTN, MOD, CTL});
			SITE_UNIT_HTN_TMP_ = concatenate({SITE_UNIT(), HTN, TMP});
			SITE_UNIT_HTN_TMP_INC_ = concatenate({SITE_UNIT(), HTN, TMP, INC});
			SITE_UNIT_HTN_TMP_DEC_ = concatenate({SITE_UNIT(), HTN, TMP, DEC});
			SITE_UNIT_RMS_ = concatenate({SITE_UNIT(), RMS});
			SITE_UNIT_RMS_CTL_ = concatenate({SITE_UNIT(), RMS, CTL});
			SITE_UNIT_RMS_TMR_ = concatenate({SITE_UNIT(), RMS, TMR});
			SITE_UNIT_RMS_TMR_CTL_ = concatenate({SITE_UNIT(), RMS, TMR, CTL});
			SITE_UNIT_RMS_TMR_HON_ = concatenate({SITE_UNIT(), RMS, TMR, HON});
			SITE_UNIT_RMS_TMR_HON_INC_ = concatenate({SITE_UNIT(), RMS, TMR, HON, INC});
			SITE_UNIT_RMS_TMR_HON_DEC_ = concatenate({SITE_UNIT(), RMS, TMR, HON, DEC});
			SITE_UNIT_RMS_TMR_HOF_ = concatenate({SITE_UNIT(), RMS, TMR, HOF});
			SITE_UNIT_RMS_TMR_HOF_INC_ = concatenate({SITE_UNIT(), RMS, TMR, HOF, INC});
			SITE_UNIT_RMS_TMR_HOF_DEC_ = concatenate({SITE_UNIT(), RMS, TMR, HOF, DEC});
			for (int light = 0; light < MAX_LIGHTS; ++light)
			{
				SITE_UNIT_LGT_[light] = concatenate({SITE_UNIT(), LGT, std::to_string(light + 1)});
				SITE_UNIT_LGT_CTL_[light] = concatenate({SITE_UNIT(), LGT, CTL, std::to_string(light + 1)});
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
			return SITE_HTN_MOD_CTL_;
		}
		const std::string& SITE_UNIT_PWR_SRC() const
		{
			return SITE_UNIT_PWR_SRC_;
		}
		const std::string& SITE_UNIT_PWR_OVR() const
		{
			return SITE_UNIT_PWR_OVR_;
		}
		const std::string& SITE_UNIT_PWR_OVR_CTL() const
		{
			return SITE_UNIT_PWR_OVR_CTL_;
		}
		const std::string& SITE_UNIT_HTN_MOD() const
		{
			return SITE_UNIT_HTN_MOD_;
		}
		const std::string& SITE_UNIT_HTN_MOD_CTL() const
		{
			return SITE_UNIT_HTN_MOD_CTL_;
		}
		const std::string& SITE_UNIT_HTN_TMP() const
		{
			return SITE_UNIT_HTN_TMP_;
		}
		const std::string& SITE_UNIT_HTN_TMP_INC() const
		{
			return SITE_UNIT_HTN_TMP_INC_;
		}
		const std::string& SITE_UNIT_HTN_TMP_DEC() const
		{
			return SITE_UNIT_HTN_TMP_DEC_;
		}
		const std::string& SITE_UNIT_RMS() const
		{
			return SITE_UNIT_RMS_;
		}
		const std::string& SITE_UNIT_RMS_CTL() const
		{
			return SITE_UNIT_RMS_CTL_;
		}
		const std::string& SITE_UNIT_RMS_TMR() const
		{
			return SITE_UNIT_RMS_TMR_;
		}
		const std::string& SITE_UNIT_RMS_TMR_CTL() const
		{
			return SITE_UNIT_RMS_TMR_CTL_;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON() const
		{
			return SITE_UNIT_RMS_TMR_HON_;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON_INC() const
		{
			return SITE_UNIT_RMS_TMR_HON_INC_;
		}
		const std::string& SITE_UNIT_RMS_TMR_HON_DEC() const
		{
			return SITE_UNIT_RMS_TMR_HON_DEC_;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF() const
		{
			return SITE_UNIT_RMS_TMR_HOF_;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF_INC() const
		{
			return SITE_UNIT_RMS_TMR_HOF_INC_;
		}
		const std::string& SITE_UNIT_RMS_TMR_HOF_DEC() const
		{
			return SITE_UNIT_RMS_TMR_HOF_DEC_;
		}
		const std::string& SITE_UNIT_LGT(const uint8_t light) const
		{
			return SITE_UNIT_LGT_[light >= MAX_LIGHTS ? MAX_LIGHTS - 1 : light];
		}
		const std::string& SITE_UNIT_LGT_CTL(const uint8_t light) const
		{
			return SITE_UNIT_LGT_CTL_[light >= MAX_LIGHTS ? MAX_LIGHTS - 1 : light];
		}
	private:
		ROOM_MQTT_topics() = default;
};
