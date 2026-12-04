#include "DS3231.h"
#include <ctime>
#include <sys/time.h>
#include <cstring>
#include "std.h"

// A1
bool ROBO_DS3231::get_A1_DY_DT_flag() const
{
	return A1_.DY_DT_flag;
}

bool ROBO_DS3231::get_A1_M4_flag() const
{
	return A1_.M4_flag;
}

bool ROBO_DS3231::get_A1_M3_flag() const
{
	return A1_.M3_flag;
}

bool ROBO_DS3231::get_A1_M2_flag() const
{
	return A1_.M2_flag;
}

bool ROBO_DS3231::get_A1_M1_flag() const
{
	return A1_.M1_flag;
}

uint8_t ROBO_DS3231::get_A1_day_date() const
{
	return A1_.day_date;
}

bool ROBO_DS3231::get_A1_AM_PM_flag() const
{
	return A1_.AM_PM_flag;
}

bool ROBO_DS3231::get_A1_PM_flag() const
{
	return A1_.PM_flag;
}

uint8_t ROBO_DS3231::get_A1_hour() const
{
	return A1_.hour;
}

uint8_t ROBO_DS3231::get_A1_minutes() const
{
	return A1_.minutes;
}

uint8_t ROBO_DS3231::get_A1_seconds() const
{
	return A1_.seconds;
}

// A2
bool ROBO_DS3231::get_A2_DY_DT_flag() const
{
	return A2_.DY_DT_flag;
}

bool ROBO_DS3231::get_A2_M4_flag() const
{
	return A2_.M4_flag;
}

bool ROBO_DS3231::get_A2_M3_flag() const
{
	return A2_.M3_flag;
}

bool ROBO_DS3231::get_A2_M2_flag() const
{
	return A2_.M2_flag;
}

uint8_t ROBO_DS3231::get_A2_day_date() const
{
	return A2_.day_date;
}

bool ROBO_DS3231::get_A2_AM_PM_flag() const
{
	return A2_.AM_PM_flag;
}

bool ROBO_DS3231::get_A2_PM_flag() const
{
	return A2_.PM_flag;
}

uint8_t ROBO_DS3231::get_A2_hour() const
{
	return A2_.hour;
}

uint8_t ROBO_DS3231::get_A2_minutes() const
{
	return A2_.minutes;
}

// Date, time
uint8_t ROBO_DS3231::get_year() const
{
	return date_time_.year;
}

bool ROBO_DS3231::get_century_flag() const
{
	return date_time_.century_flag;
}

uint8_t ROBO_DS3231::get_month() const
{
	return date_time_.month;
}

uint8_t ROBO_DS3231::get_date() const
{
	return date_time_.date;
}

uint8_t ROBO_DS3231::get_day() const
{
	return date_time_.day;
}

bool ROBO_DS3231::get_AM_PM_flag() const
{
	return date_time_.AM_PM_flag;
}

bool ROBO_DS3231::get_PM_flag() const
{
	return date_time_.PM_flag;
}

uint8_t ROBO_DS3231::get_hour() const
{
	return date_time_.hour;
}

uint8_t ROBO_DS3231::get_minutes() const
{
	return date_time_.minutes;
}

uint8_t ROBO_DS3231::get_seconds() const
{
	return date_time_.seconds;
}

// Control
uint8_t ROBO_DS3231::get_control() const
{
	return control_;
}

// Control/Status
uint8_t ROBO_DS3231::get_control_status() const
{
	return control_status_;
}

// Aging offset
int8_t ROBO_DS3231::get_aging_offset() const
{
	return aging_offset_;
}

// Temperature
float ROBO_DS3231::get_temperature() const
{
	return temperature_;
}

// Date, time
void ROBO_DS3231::read_date_time()
{
	if (valid_)
	{
		date_time_.year = ((data_[REGISTER_YEAR] & (BIT_7 | BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_YEAR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		date_time_.century_flag = (data_[REGISTER_CENTURY_MONTH] & BIT_7) != 0;
		date_time_.month = ((data_[REGISTER_CENTURY_MONTH] & BIT_4) >> 4) * 10 + (data_[REGISTER_CENTURY_MONTH] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		date_time_.date = ((data_[REGISTER_DATE] & (BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_DATE] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		date_time_.day = data_[REGISTER_DAY] & (BIT_2 | BIT_1 | BIT_0);
		date_time_.AM_PM_flag = (data_[REGISTER_HOUR] & BIT_6) != 0;
		date_time_.hour = (data_[REGISTER_HOUR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((data_[REGISTER_HOUR] & BIT_4) >> 4) * 10;
		if (date_time_.AM_PM_flag)
		{
			date_time_.PM_flag = (data_[REGISTER_HOUR] & BIT_5) != 0;
		}
		else
		{
			date_time_.PM_flag = false;
			date_time_.hour += ((data_[REGISTER_HOUR] & BIT_5) >> 5) * 20;
		}
		date_time_.minutes = ((data_[REGISTER_MINUTES] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_MINUTES] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		date_time_.seconds = ((data_[REGISTER_SECONDS] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_SECONDS] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	}
	else
	{
		date_time_ = {};
	}
}

// A1
void ROBO_DS3231::read_A1()
{
	if (valid_)
	{
		A1_.M4_flag = (data_[REGISTER_A1_DAY_DATE] & BIT_7) != 0;
		A1_.DY_DT_flag = (data_[REGISTER_A1_DAY_DATE] & BIT_6) != 0;
		if (A1_.DY_DT_flag)
		{
			A1_.day_date = data_[REGISTER_A1_DAY_DATE] & (BIT_2 | BIT_1 | BIT_0);
		}
		else
		{
			A1_.day_date = (data_[REGISTER_A1_DAY_DATE] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((data_[REGISTER_A1_DAY_DATE] & (BIT_5 | BIT_4)) >> 4) * 10;
		}
		A1_.M3_flag = (data_[REGISTER_A1_HOUR] & BIT_7) != 0;
		A1_.AM_PM_flag = (data_[REGISTER_A1_HOUR] & BIT_6) != 0;
		A1_.hour = (data_[REGISTER_A1_HOUR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((data_[REGISTER_A1_HOUR] & BIT_4) >> 4) * 10;
		if (A1_.AM_PM_flag)
		{
			A1_.PM_flag = (data_[REGISTER_A1_HOUR] & BIT_5) != 0;
		}
		else
		{
			A1_.PM_flag = false;
			A1_.hour += ((data_[REGISTER_A1_HOUR] & BIT_5) >> 5) * 20;
		}
		A1_.M2_flag = (data_[REGISTER_A1_MINUTES] & BIT_7) != 0;
		A1_.minutes = ((data_[REGISTER_A1_MINUTES] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_A1_MINUTES] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		A1_.M1_flag = (data_[REGISTER_A1_SECONDS] & BIT_7) != 0;
		A1_.seconds = ((data_[REGISTER_A1_SECONDS] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_A1_SECONDS] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	}
	else
	{
		A1_ = {};
	}
}

// A2
void ROBO_DS3231::read_A2()
{
	if (valid_)
	{
		A2_.M4_flag = (data_[REGISTER_A2_DAY_DATE] & BIT_7) != 0;
		A2_.DY_DT_flag = (data_[REGISTER_A2_DAY_DATE] & BIT_6) != 0;
		if (A2_.DY_DT_flag)
		{
			A2_.day_date = data_[REGISTER_A2_DAY_DATE] & (BIT_2 | BIT_1 | BIT_0);
		}
		else
		{
			A2_.day_date = (data_[REGISTER_A2_DAY_DATE] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((data_[REGISTER_A2_DAY_DATE] & (BIT_5 | BIT_4)) >> 4) * 10;
		}
		A2_.M3_flag = (data_[REGISTER_A2_HOUR] & BIT_7) != 0;
		A2_.AM_PM_flag = (data_[REGISTER_A2_HOUR] & BIT_6) != 0;
		A2_.hour = (data_[REGISTER_A2_HOUR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((data_[REGISTER_A2_HOUR] & BIT_4) >> 4) * 10;
		if (A2_.AM_PM_flag)
		{
			A2_.PM_flag = (data_[REGISTER_A2_HOUR] & BIT_5) != 0;
		}
		else
		{
			A2_.PM_flag = false;
			A2_.hour += ((data_[REGISTER_A2_HOUR] & BIT_5) >> 5) * 20;
		}
		A2_.M2_flag = (data_[REGISTER_A2_MINUTES] & BIT_7) != 0;
		A2_.minutes = ((data_[REGISTER_A2_MINUTES] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (data_[REGISTER_A2_MINUTES] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	}
	else
	{
		A2_ = {};
	}
}

// Control
void ROBO_DS3231::read_control()
{
	if (valid_)
	{
		control_ = data_[REGISTER_CONTROL];
	}
	else
	{
		control_ = 0;
	}
}

// Control/Status
void ROBO_DS3231::read_control_status()
{
	if (valid_)
	{
		control_status_ = data_[REGISTER_CONTROL_STATUS];
	}
	else
	{
		control_status_ = 0;
	}
}

// Aging offset
void ROBO_DS3231::read_aging_offset()
{
	if (valid_)
	{
		aging_offset_ = data_[REGISTER_AGING_OFFSET];
	}
	else
	{
		aging_offset_ = 0;
	}
}

// Temperature
void ROBO_DS3231::read_temperature()
{
	if (valid_)
	{
		temperature_ = static_cast<int8_t>(data_[REGISTER_TEMPERATURE_MSB]) + (data_[REGISTER_TEMPERATURE_LSB] >> 6) * 0.25f;
	}
	else
	{
		temperature_ = 0.0f;
	}
}

// A1
void ROBO_DS3231::set_A1_DY_DT_flag(const bool DY_DT_flag)
{
	A1_.DY_DT_flag = DY_DT_flag;
}

void ROBO_DS3231::set_A1_M4_flag(const bool M4_flag)
{
	A1_.M4_flag = M4_flag;
}

void ROBO_DS3231::set_A1_M3_flag(const bool M3_flag)
{
	A1_.M3_flag = M3_flag;
}

void ROBO_DS3231::set_A1_M2_flag(const bool M2_flag)
{
	A1_.M2_flag = M2_flag;
}

void ROBO_DS3231::set_A1_M1_flag(const bool M1_flag)
{
	A1_.M1_flag = M1_flag;
}

void ROBO_DS3231::set_A1_day_date(const uint8_t day_date)
{
	A1_.day_date = day_date;
}

void ROBO_DS3231::set_A1_AM_PM_flag(const bool AM_PM_flag)
{
	A1_.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_A1_PM_flag(const bool PM_flag)
{
	A1_.PM_flag = PM_flag;
}

void ROBO_DS3231::set_A1_hour(const uint8_t hour)
{
	A1_.hour = hour;
}

void ROBO_DS3231::set_A1_minutes(const uint8_t minutes)
{
	A1_.minutes = minutes;
}

void ROBO_DS3231::set_A1_seconds(const uint8_t seconds)
{
	A1_.seconds = seconds;
}

// A2
void ROBO_DS3231::set_A2_DY_DT_flag(const bool DY_DT_flag)
{
	A2_.DY_DT_flag = DY_DT_flag;
}

void ROBO_DS3231::set_A2_M4_flag(const bool M4_flag)
{
	A2_.M4_flag = M4_flag;
}

void ROBO_DS3231::set_A2_M3_flag(const bool M3_flag)
{
	A2_.M3_flag = M3_flag;
}

void ROBO_DS3231::set_A2_M2_flag(const bool M2_flag)
{
	A2_.M2_flag = M2_flag;
}

void ROBO_DS3231::set_A2_day_date(const uint8_t day_date)
{
	A2_.day_date = day_date;
}

void ROBO_DS3231::set_A2_AM_PM_flag(const bool AM_PM_flag)
{
	A2_.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_A2_PM_flag(const bool PM_flag)
{
	A2_.PM_flag = PM_flag;
}

void ROBO_DS3231::set_A2_hour(const uint8_t hour)
{
	A2_.hour = hour;
}

void ROBO_DS3231::set_A2_minutes(const uint8_t minutes)
{
	A2_.minutes = minutes;
}

// Date, time
void ROBO_DS3231::set_year(const uint8_t year)
{
	date_time_.year = year;
}

void ROBO_DS3231::set_century_flag(const bool century_flag)
{
	date_time_.century_flag = century_flag;
}

void ROBO_DS3231::set_month(const uint8_t month)
{
	date_time_.month = month;
}

void ROBO_DS3231::set_date(const uint8_t date)
{
	date_time_.date = date;
}

void ROBO_DS3231::set_day(const uint8_t day)
{
	date_time_.day = day;
}

void ROBO_DS3231::set_AM_PM_flag(const bool AM_PM_flag)
{
	date_time_.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_PM_flag(const bool PM_flag)
{
	date_time_.PM_flag = PM_flag;
}

void ROBO_DS3231::set_hour(const uint8_t hour)
{
	date_time_.hour = hour;
}

void ROBO_DS3231::set_minutes(const uint8_t minutes)
{
	date_time_.minutes = minutes;
}

void ROBO_DS3231::set_seconds(const uint8_t seconds)
{
	date_time_.seconds = seconds;
}

// Control
void ROBO_DS3231::set_control(const uint8_t control)
{
	control_ = control;
}

// Control/Status
void ROBO_DS3231::set_control_status(const uint8_t control_status)
{
	control_status_ = control_status;
}

// Aging offset
void ROBO_DS3231::set_aging_offset(const int8_t aging_offset)
{
	aging_offset_ = aging_offset;
}

// Date, time
esp_err_t ROBO_DS3231::write_date_time()
{
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	data_[REGISTER_YEAR] = static_cast<uint8_t>((date_time_.year % 10) | ((date_time_.year / 10) << 4));
	data_[REGISTER_CENTURY_MONTH] = static_cast<uint8_t>((date_time_.month % 10) | (((date_time_.month / 10) << 4) & BIT_4));
	if (date_time_.century_flag)
	{
		data_[REGISTER_CENTURY_MONTH] |= BIT_7;
	}
	data_[REGISTER_DATE] = static_cast<uint8_t>((date_time_.date % 10) | (((date_time_.date / 10) << 4) & (BIT_5 | BIT_4)));
	data_[REGISTER_DAY] = date_time_.day & (BIT_2 | BIT_1 | BIT_0);
	data_[REGISTER_HOUR] = static_cast<uint8_t>(((date_time_.hour % 10) & (BIT_3 | BIT_2 | BIT_1 | BIT_0)));
	if (date_time_.hour >= 10 && date_time_.hour < 20)
	{
		data_[REGISTER_HOUR] |= BIT_4;
	}
	if (date_time_.AM_PM_flag)
	{
		data_[REGISTER_HOUR] |= BIT_6;
		if (date_time_.PM_flag)
		{
			data_[REGISTER_HOUR] |= BIT_5;
		}
	}
	else
	{
		if (date_time_.hour >= 20)
		{
			data_[REGISTER_HOUR] |= BIT_5;
		}
	}
	data_[REGISTER_MINUTES] = static_cast<uint8_t>((date_time_.minutes % 10) | (((date_time_.minutes / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	data_[REGISTER_SECONDS] = static_cast<uint8_t>((date_time_.seconds % 10) | (((date_time_.seconds / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	return ROBO_I2C::register_write_data(device_, REGISTER_DATE_TIME, data_ + REGISTER_DATE_TIME, SIZE_DATE_TIME);
}

// A1
esp_err_t ROBO_DS3231::write_A1()
{
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	data_[REGISTER_A1_SECONDS] = static_cast<uint8_t>((A1_.seconds % 10) | (((A1_.seconds / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	if (A1_.M1_flag)
	{
		data_[REGISTER_A1_SECONDS] |= BIT_7;
	}
	data_[REGISTER_A1_MINUTES] = static_cast<uint8_t>((A1_.minutes % 10) | (((A1_.minutes / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	if (A1_.M2_flag)
	{
		data_[REGISTER_A1_MINUTES] |= BIT_7;
	}
	data_[REGISTER_A1_HOUR] = static_cast<uint8_t>((A1_.hour % 10) & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	if (A1_.hour >= 10 && A1_.hour < 20)
	{
		data_[REGISTER_A1_HOUR] |= BIT_4;
	}
	if (A1_.AM_PM_flag)
	{
		data_[REGISTER_A1_HOUR] |= BIT_6;
		if (A1_.PM_flag)
		{
			data_[REGISTER_A1_HOUR] |= BIT_5;
		}
	}
	else
	{
		if (A1_.hour >= 20)
		{
			data_[REGISTER_A1_HOUR] |= BIT_5;
		}
	}
	if (A1_.M3_flag)
	{
		data_[REGISTER_A1_HOUR] |= BIT_7;
	}
	if (A1_.DY_DT_flag)
	{
		data_[REGISTER_A1_DAY_DATE] = static_cast<uint8_t>((A1_.day_date & (BIT_2 | BIT_1 | BIT_0)) | BIT_6);
	}
	else
	{
		data_[REGISTER_A1_DAY_DATE] = static_cast<uint8_t>((A1_.day_date % 10) | (((A1_.day_date / 10) << 4) & (BIT_5 | BIT_4)));
	}
	if (A1_.M4_flag)
	{
		data_[REGISTER_A1_DAY_DATE] |= BIT_7;
	}
	return ROBO_I2C::register_write_data(device_, REGISTER_A1, data_ + REGISTER_A1, SIZE_A1);
}

// A2
esp_err_t ROBO_DS3231::write_A2()
{
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	data_[REGISTER_A2_MINUTES] = static_cast<uint8_t>((A2_.minutes % 10) | (((A2_.minutes / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	if (A2_.M2_flag)
	{
		data_[REGISTER_A2_MINUTES] |= BIT_7;
	}
	data_[REGISTER_A2_HOUR] = static_cast<uint8_t>((A2_.hour % 10) & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	if (A2_.hour >= 10 && A2_.hour < 20)
	{
		data_[REGISTER_A2_HOUR] |= BIT_4;
	}
	if (A2_.AM_PM_flag)
	{
		data_[REGISTER_A2_HOUR] |= BIT_6;
		if (A2_.PM_flag)
		{
			data_[REGISTER_A2_HOUR] |= BIT_5;
		}
	}
	else
	{
		if (A2_.hour >= 20)
		{
			data_[REGISTER_A2_HOUR] |= BIT_5;
		}
	}
	if (A2_.M3_flag)
	{
		data_[REGISTER_A2_HOUR] |= BIT_7;
	}
	if (A2_.DY_DT_flag)
	{
		data_[REGISTER_A2_DAY_DATE] = static_cast<uint8_t>((A2_.day_date & (BIT_2 | BIT_1 | BIT_0)) | BIT_6);
	}
	else
	{
		data_[REGISTER_A2_DAY_DATE] = static_cast<uint8_t>((A2_.day_date % 10) | (((A2_.day_date / 10) << 4) & (BIT_5 | BIT_4)));
	}
	if (A2_.M4_flag)
	{
		data_[REGISTER_A2_DAY_DATE] |= BIT_7;
	}
	return ROBO_I2C::register_write_data(device_, REGISTER_A2, data_ + REGISTER_A2, SIZE_A2);
}

// Detect
bool ROBO_DS3231::detect() const
{
	return ROBO_I2C::detect(ADDRESS);
}

// Initialization
esp_err_t ROBO_DS3231::initialize()
{
	esp_err_t err{};
	if (device_ == nullptr)
	{
		err = ROBO_I2C::device(ADDRESS, device_);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	err = read();
	if (err != ESP_OK)
	{
		return err;
	}
	if (valid_)
	{
		struct tm timeinfo{};
		timeinfo.tm_sec = get_seconds();
		timeinfo.tm_min = get_minutes();
		int hour = get_hour();
		if (get_AM_PM_flag())
		{
			if (hour < 1 || hour > 12)
			{
				return ESP_ERR_INVALID_RESPONSE;
			}

			hour = hour % 12 + (get_PM_flag() ? 12 : 0);
		}
		timeinfo.tm_hour = hour;
		timeinfo.tm_mday = get_date();
		timeinfo.tm_mon = get_month() - DS3231_MONTH_TM;
		timeinfo.tm_year = get_year() + DS3231_YEAR_TM;
		timeinfo.tm_isdst = -1;
		const struct tm original = timeinfo;
		const time_t timestamp = mktime(&timeinfo);
		if (
				timestamp == static_cast<time_t>(-1) ||
				timeinfo.tm_year != original.tm_year ||
				timeinfo.tm_mon  != original.tm_mon  ||
				timeinfo.tm_mday != original.tm_mday ||
				timeinfo.tm_hour != original.tm_hour ||
				timeinfo.tm_min  != original.tm_min  ||
				timeinfo.tm_sec  != original.tm_sec
		   )
		{
			return ESP_ERR_INVALID_RESPONSE;
		}

		const struct timeval tv{timestamp, 0};
		if (settimeofday(&tv, nullptr) != 0)
		{
			return ESP_FAIL;
		}
	}
	return ESP_OK;
}

// Update
esp_err_t ROBO_DS3231::update()
{
	if (device_ == nullptr)
	{
		if (const esp_err_t err = ROBO_I2C::device(ADDRESS, device_); err != ESP_OK)
		{
			return err;
		}
	}
	const time_t timestamp = time(nullptr);
	struct tm timeinfo;
	if (localtime_r(&timestamp, &timeinfo) == nullptr)
	{
		return ESP_FAIL;
	}
	if (timeinfo.tm_year < 100 || timeinfo.tm_year > 199)
	{
		return ESP_ERR_INVALID_ARG;
	}
	set_year(timeinfo.tm_year - DS3231_YEAR_TM);
	set_century_flag(false);
	set_month(timeinfo.tm_mon + DS3231_MONTH_TM);
	set_date(timeinfo.tm_mday);
	set_day(static_cast<uint8_t>(timeinfo.tm_wday + 1));
	set_AM_PM_flag(false);
	set_PM_flag(false);
	set_hour(timeinfo.tm_hour);
	set_minutes(timeinfo.tm_min);
	set_seconds(timeinfo.tm_sec);
	return write_date_time();
}

// I2C read
esp_err_t ROBO_DS3231::read_data()
{
	valid_ = false;
	std::memset(data_, 0, sizeof(data_));
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	const esp_err_t err = ROBO_I2C::register_read_data(device_, REGISTER_DATE_TIME, data_, DATA_SIZE);
	valid_ = (err == ESP_OK);
	return err;
}

// Read
esp_err_t ROBO_DS3231::read()
{
    const esp_err_t err = read_data();
    read_date_time();
    read_A1();
    read_A2();
    read_control();
    read_control_status();
    read_aging_offset();
    read_temperature();
    return err;
}

// Control
esp_err_t ROBO_DS3231::write_control()
{
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	data_[REGISTER_CONTROL] = control_;
	return ROBO_I2C::register_write_data(device_, REGISTER_CONTROL, data_ + REGISTER_CONTROL, SIZE_CONTROL);
}

// Control/Status
esp_err_t ROBO_DS3231::write_control_status()
{
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	data_[REGISTER_CONTROL_STATUS] = control_status_;
	return ROBO_I2C::register_write_data(device_, REGISTER_CONTROL_STATUS, data_ + REGISTER_CONTROL_STATUS, SIZE_CONTROL_STATUS);
}

// Aging offset
esp_err_t ROBO_DS3231::write_aging_offset()
{
	if (device_ == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	data_[REGISTER_AGING_OFFSET] = aging_offset_;
	return ROBO_I2C::register_write_data(device_, REGISTER_AGING_OFFSET, data_ + REGISTER_AGING_OFFSET, SIZE_AGING_OFFSET);
}
