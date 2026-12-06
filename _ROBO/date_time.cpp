#include "date_time.h"
#include <esp_log.h>

namespace ROBO_date_time
{
	static constexpr auto WDAYS_CSTR = "Sun\0Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0";
	static constexpr auto WDAY_LENGTH = 4;
	static constexpr auto MAX_WDAY = 6;
	static struct tm m_tm{};

	time_t set()
	{
		const time_t timestamp = time(nullptr);
		struct tm timeinfo{};
		if (localtime_r(&timestamp, &timeinfo) != nullptr)
		{
			m_tm = timeinfo;
		}
		return timestamp;
	}

	int year()
	{
		return m_tm.tm_year % 100;
	}

	int month()
	{
		return m_tm.tm_mon + 1;
	}

	int mday()
	{
		return m_tm.tm_mday;
	}

	int wday()
	{
		return m_tm.tm_wday;
	}

	const char* wday_cstr()
	{
		return WDAYS_CSTR + (m_tm.tm_wday >= MAX_WDAY ? MAX_WDAY : m_tm.tm_wday) * WDAY_LENGTH;
	}

	int hour()
	{
		return m_tm.tm_hour;
	}

	int minutes()
	{
		return m_tm.tm_min;
	}

	int seconds()
	{
		return m_tm.tm_sec;
	}

	void TZ_set(const std::string& TZ)
	{
		if (0 != setenv("TZ", TZ.c_str(), 1))
		{
			ESP_LOGE("ROBO_date_time", "Failed to set TZ");
			return;
		}
		tzset();
	}
}
