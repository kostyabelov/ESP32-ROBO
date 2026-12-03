#pragma once

#include <string>
#include <initializer_list>

class ROBO_MQTT_topics
{
	protected:
		ROBO_MQTT_topics() = default;
		static constexpr auto __REQ = "REQ";
		static constexpr auto __TMP = "TMP";
		static constexpr auto __HMD = "HMD";
		static constexpr auto __PRS = "PRS";
		static constexpr auto __ONL = "ONL";
	private:
		std::string _SITE;
		std::string _SITE_REQ;
		std::string _SITE_UNIT;
		std::string _SITE_UNIT_ONL;
	protected:
		static constexpr auto __DIV = '/';
		static std::string concatenate(std::initializer_list<std::string> list);
		const std::string& SITE() const
		{
			return _SITE;
		}
		const std::string& SITE_UNIT() const
		{
			return _SITE_UNIT;
		}
		virtual void set()
		{
			_SITE_REQ = concatenate({SITE(), __REQ});
			_SITE_UNIT_ONL = concatenate({SITE_UNIT(), __ONL});
		}
	public:
		ROBO_MQTT_topics(const ROBO_MQTT_topics&) = delete;
		ROBO_MQTT_topics& operator=(const ROBO_MQTT_topics&) = delete;
		ROBO_MQTT_topics(ROBO_MQTT_topics&&) = delete;
		ROBO_MQTT_topics& operator=(ROBO_MQTT_topics&&) = delete;

		const std::string& SITE_REQ() const
		{
			return _SITE_REQ;
		}
		const std::string& SITE_UNIT_ONL() const
		{
			return _SITE_UNIT_ONL;
		}
		void set_SITE_UNIT(const std::string& SITE, const std::string& UNIT);
		virtual ~ROBO_MQTT_topics() = default;
};
