#pragma once

#include <time.h>
#include <string>

class ROBO_date_time
{
	private:
		static constexpr auto WDAYS_CSTR = "Sun\0Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0";
		static constexpr auto WDAY_LENGTH = 4;
		static constexpr auto MAX_WDAY = 6;
		inline static struct tm m_tm{};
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
