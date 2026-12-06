#pragma once

#include <time.h>
#include <string>

namespace ROBO_date_time
{
	time_t set();
	int year();
	int month();
	int mday();
	int wday();
	const char* wday_cstr();
	int hour();
	int minutes();
	int seconds();
	void TZ_set(const std::string& TZ);
}
