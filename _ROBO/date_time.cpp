#include "date_time.h"
#include <esp_log.h>

struct tm ROBO_date_time::m_tm{};

time_t ROBO_date_time::set()
{
	const time_t timestamp = time(nullptr);
	struct tm timeinfo{};
	if (localtime_r(&timestamp, &timeinfo) != nullptr)
	{
		m_tm = timeinfo;
	}
	return timestamp;
}

int ROBO_date_time::year()
{
	return m_tm.tm_year % 100;
}

int ROBO_date_time::month()
{
	return m_tm.tm_mon + 1;
}

int ROBO_date_time::mday()
{
	return m_tm.tm_mday;
}

int ROBO_date_time::wday()
{
	return m_tm.tm_wday;
}

const char* ROBO_date_time::wday_cstr()
{
	return WDAYS_CSTR + (m_tm.tm_wday >= MAX_WDAY ? MAX_WDAY : m_tm.tm_wday) * WDAY_LENGTH;
}

int ROBO_date_time::hour()
{
	return m_tm.tm_hour;
}

int ROBO_date_time::minutes()
{
	return m_tm.tm_min;
}

int ROBO_date_time::seconds()
{
	return m_tm.tm_sec;
}

void ROBO_date_time::TZ_set(const std::string& TZ)
{
	if (0 != setenv("TZ", TZ.c_str(), 1))
	{
		ESP_LOGE("ROBO_date_time", "Failed to set TZ");
		return;
	}
	tzset();
}

