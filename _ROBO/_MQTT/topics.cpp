#include "topics.h"

std::string ROBO_MQTT_topics::concatenate(std::initializer_list<std::string_view> list)
{
	std::string result;
	for (const auto& item: list)
	{
		if (result.length())
		{
			result += DIV;
		}
		result += item;
	}
	return result;
}

void ROBO_MQTT_topics::set_SITE_UNIT(const std::string& SITE, const std::string& UNIT)
{
	m_SITE = SITE;
	m_SITE_UNIT = concatenate({m_SITE, UNIT});
	set();
}
