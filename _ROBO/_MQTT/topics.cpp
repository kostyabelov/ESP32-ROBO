#include "topics.h"
#include <initializer_list>

std::string ROBO_MQTT_topics::concatenate(std::initializer_list<std::string> list) const
{
	std::string result;
	for (const auto& item: list)
	{
		if (result.length())
		{
			result += __DIV;
		}
		result += item;
	}
	return result;
}

void ROBO_MQTT_topics::set_SITE_UNIT(const std::string& SITE, const std::string& UNIT)
{
	_SITE = SITE;
	_SITE_UNIT = concatenate({_SITE, UNIT});
	set();
}
