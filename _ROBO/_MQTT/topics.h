#pragma once

#include <string>

class ROBO_MQTT_topics
{
	protected:
		static constexpr auto __REQ = "REQ";
		static constexpr auto __TMP = "TMP";
		static constexpr auto __HMD = "HMD";
		static constexpr auto __PRS = "PRS";
	private:
		std::string _SITE;
		std::string _SITE_REQ;
		std::string _SITE_UNIT;
	protected:
		static constexpr auto __DIV = '/';
		std::string concatenate(std::initializer_list<std::string> list) const;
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
		}
	public:
		const std::string& SITE_REQ() const
		{
			return _SITE_REQ;
		}
		void set_SITE_UNIT(const std::string& SITE, const std::string& UNIT);
};
