#pragma once

#include <string>
#include <string_view>
#include <initializer_list>

class ROBO_MQTT_topics
{
	protected:
		ROBO_MQTT_topics() = default;
		static constexpr auto REQ{"REQ"};
		static constexpr auto TMP{"TMP"};
		static constexpr auto HMD{"HMD"};
		static constexpr auto PRS{"PRS"};
		static constexpr auto ONL{"ONL"};
	private:
		std::string m_SITE;
		std::string m_SITE_REQ;
		std::string m_SITE_UNIT;
		std::string m_SITE_UNIT_REQ;
		std::string m_SITE_UNIT_ONL;
	protected:
		static constexpr auto DIV{'/'};
		static std::string concatenate(std::initializer_list<std::string_view> list);
		const std::string& SITE() const
		{
			return m_SITE;
		}
		const std::string& SITE_UNIT() const
		{
			return m_SITE_UNIT;
		}
		virtual void set()
		{
			m_SITE_REQ = concatenate({SITE(), REQ});
			m_SITE_UNIT_REQ = concatenate({SITE_UNIT(), REQ});
			m_SITE_UNIT_ONL = concatenate({SITE_UNIT(), ONL});
		}
	public:
		ROBO_MQTT_topics(const ROBO_MQTT_topics&) = delete;
		ROBO_MQTT_topics& operator=(const ROBO_MQTT_topics&) = delete;
		ROBO_MQTT_topics(ROBO_MQTT_topics&&) = delete;
		ROBO_MQTT_topics& operator=(ROBO_MQTT_topics&&) = delete;

		const std::string& SITE_REQ() const
		{
			return m_SITE_REQ;
		}
		const std::string& SITE_UNIT_REQ() const
		{
			return m_SITE_UNIT_REQ;
		}
		const std::string& SITE_UNIT_ONL() const
		{
			return m_SITE_UNIT_ONL;
		}
		void set_SITE_UNIT(const std::string& SITE, const std::string& UNIT);
		virtual ~ROBO_MQTT_topics() = default;
};
