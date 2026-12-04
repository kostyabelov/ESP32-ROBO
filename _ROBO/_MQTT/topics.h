#pragma once

#include <string>
#include <initializer_list>

class ROBO_MQTT_topics
{
	protected:
		ROBO_MQTT_topics() = default;
		static constexpr auto REQ = "REQ";
		static constexpr auto TMP = "TMP";
		static constexpr auto HMD = "HMD";
		static constexpr auto PRS = "PRS";
		static constexpr auto ONL = "ONL";
	private:
		std::string SITE_;
		std::string SITE_REQ_;
		std::string SITE_UNIT_;
		std::string SITE_UNIT_ONL_;
	protected:
		static constexpr auto DIV = '/';
		static std::string concatenate(std::initializer_list<std::string> list);
		const std::string& SITE() const
		{
			return SITE_;
		}
		const std::string& SITE_UNIT() const
		{
			return SITE_UNIT_;
		}
		virtual void set()
		{
			SITE_REQ_ = concatenate({SITE(), REQ});
			SITE_UNIT_ONL_ = concatenate({SITE_UNIT(), ONL});
		}
	public:
		ROBO_MQTT_topics(const ROBO_MQTT_topics&) = delete;
		ROBO_MQTT_topics& operator=(const ROBO_MQTT_topics&) = delete;
		ROBO_MQTT_topics(ROBO_MQTT_topics&&) = delete;
		ROBO_MQTT_topics& operator=(ROBO_MQTT_topics&&) = delete;

		const std::string& SITE_REQ() const
		{
			return SITE_REQ_;
		}
		const std::string& SITE_UNIT_ONL() const
		{
			return SITE_UNIT_ONL_;
		}
		void set_SITE_UNIT(const std::string& SITE, const std::string& UNIT);
		virtual ~ROBO_MQTT_topics() = default;
};
