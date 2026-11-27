#pragma once

#include <time.h>
#include <string>

class ROBO_date_time
{
	private:
		static constexpr auto __wdays_cstr = "Sun\0Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0";
		static constexpr auto __wday_length = 4;
		static constexpr auto __max_wday = 6;
		static struct tm _tm{};
	public:
		static time_t set();
		static int year();
		static int month();
		static int mday();
		static int wday();
		static const char* wday_cstr();
		static int hour();
		static int minutes();
		static int seconds();
		static void TZ_set(const std::string& TZ);
};
