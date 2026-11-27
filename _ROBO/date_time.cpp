#include "date_time.h"
#include <esp_log.h>

struct tm ROBO_date_time::_tm{};

time_t ROBO_date_time::set()
{
	const time_t timestamp = time(nullptr);
	struct tm timeinfo{};
	if (localtime_r(&timestamp, &timeinfo) != nullptr)
	{
		_tm = timeinfo;
	}
	return timestamp;
}

int ROBO_date_time::year()
{
	return _tm.tm_year % 100;
}

int ROBO_date_time::month()
{
	return _tm.tm_mon + 1;
}

int ROBO_date_time::mday()
{
	return _tm.tm_mday;
}

int ROBO_date_time::wday()
{
	return _tm.tm_wday;
}

const char* ROBO_date_time::wday_cstr()
{
	return __wdays_cstr + (_tm.tm_wday >= __max_wday ? __max_wday : _tm.tm_wday) * __wday_length;
}

int ROBO_date_time::hour()
{
	return _tm.tm_hour;
}

int ROBO_date_time::minutes()
{
	return _tm.tm_min;
}

int ROBO_date_time::seconds()
{
	return _tm.tm_sec;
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

