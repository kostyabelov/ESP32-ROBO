#include "date_time.h"
#include <esp_log.h>

namespace ROBO_date_time
{
	static constexpr auto WDAYS_CSTR = "Sun\0Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0";
	static constexpr auto WDAY_LENGTH = 4;
	static constexpr auto MAX_WDAY = 6;
	static struct tm local_time{};

	time_t set()
	{
		const time_t timestamp = time(nullptr);
		struct tm timeinfo{};
		if (localtime_r(&timestamp, &timeinfo) != nullptr)
		{
			local_time = timeinfo;
		}
		return timestamp;
	}

	int year()
	{
		return local_time.tm_year % 100;
	}

	int month()
	{
		return local_time.tm_mon + 1;
	}

	int mday()
	{
		return local_time.tm_mday;
	}

	int wday()
	{
		return local_time.tm_wday;
	}

	const char* wday_cstr()
	{
		return WDAYS_CSTR + (local_time.tm_wday >= MAX_WDAY ? MAX_WDAY : local_time.tm_wday) * WDAY_LENGTH;
	}

	int hour()
	{
		return local_time.tm_hour;
	}

	int minutes()
	{
		return local_time.tm_min;
	}

	int seconds()
	{
		return local_time.tm_sec;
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
