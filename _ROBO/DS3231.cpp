#include "DS3231.h"
#include <cstring>
#include "std.h"

// A1
bool ROBO_DS3231::get_A1_DY_DT_flag() const
{
	return _A1.DY_DT_flag;
}

bool ROBO_DS3231::get_A1_M4_flag() const
{
	return _A1.M4_flag;
}

bool ROBO_DS3231::get_A1_M3_flag() const
{
	return _A1.M3_flag;
}

bool ROBO_DS3231::get_A1_M2_flag() const
{
	return _A1.M2_flag;
}

bool ROBO_DS3231::get_A1_M1_flag() const
{
	return _A1.M1_flag;
}

uint8_t ROBO_DS3231::get_A1_day_date() const
{
	return _A1.day_date;
}

bool ROBO_DS3231::get_A1_AM_PM_flag() const
{
	return _A1.AM_PM_flag;
}

bool ROBO_DS3231::get_A1_PM_flag() const
{
	return _A1.PM_flag;
}

uint8_t ROBO_DS3231::get_A1_hour() const
{
	return _A1.hour;
}

uint8_t ROBO_DS3231::get_A1_minutes() const
{
	return _A1.minutes;
}

uint8_t ROBO_DS3231::get_A1_seconds() const
{
	return _A1.seconds;
}

// A2
bool ROBO_DS3231::get_A2_DY_DT_flag() const
{
	return _A2.DY_DT_flag;
}

bool ROBO_DS3231::get_A2_M4_flag() const
{
	return _A2.M4_flag;
}

bool ROBO_DS3231::get_A2_M3_flag() const
{
	return _A2.M3_flag;
}

bool ROBO_DS3231::get_A2_M2_flag() const
{
	return _A2.M2_flag;
}

uint8_t ROBO_DS3231::get_A2_day_date() const
{
	return _A2.day_date;
}

bool ROBO_DS3231::get_A2_AM_PM_flag() const
{
	return _A2.AM_PM_flag;
}

bool ROBO_DS3231::get_A2_PM_flag() const
{
	return _A2.PM_flag;
}

uint8_t ROBO_DS3231::get_A2_hour() const
{
	return _A2.hour;
}

uint8_t ROBO_DS3231::get_A2_minutes() const
{
	return _A2.minutes;
}

// Date, time
uint8_t ROBO_DS3231::get_year() const
{
	return _date_time.year;
}

bool ROBO_DS3231::get_century_flag() const
{
	return _date_time.century_flag;
}

uint8_t ROBO_DS3231::get_month() const
{
	return _date_time.month;
}

uint8_t ROBO_DS3231::get_date() const
{
	return _date_time.date;
}

uint8_t ROBO_DS3231::get_day() const
{
	return _date_time.day;
}

bool ROBO_DS3231::get_AM_PM_flag() const
{
	return _date_time.AM_PM_flag;
}

bool ROBO_DS3231::get_PM_flag() const
{
	return _date_time.PM_flag;
}

uint8_t ROBO_DS3231::get_hour() const
{
	return _date_time.hour;
}

uint8_t ROBO_DS3231::get_minutes() const
{
	return _date_time.minutes;
}

uint8_t ROBO_DS3231::get_seconds() const
{
	return _date_time.seconds;
}

// Control
uint8_t ROBO_DS3231::get_control() const
{
	return _control;
}

// Control/Status
uint8_t ROBO_DS3231::get_control_status() const
{
	return _control_status;
}

// Aging offset
int8_t ROBO_DS3231::get_aging_offset() const
{
	return _aging_offset;
}

// Temperature
float ROBO_DS3231::get_temperature() const
{
	return _temperature;
}

// Clear
void ROBO_DS3231::clear(void* data, const uint16_t size) const
{
	memset(data, 0, size);
}

// Date, time
void ROBO_DS3231::read_date_time()
{
	if (_valid)
	{
		_date_time.year = ((_data[__register_year] & (__bit_7 | __bit_6 | __bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_year] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
		_date_time.century_flag = (_data[__register_century_month] & __bit_7) != 0;
		_date_time.month = ((_data[__register_century_month] & __bit_4) >> 4) * 10 + (_data[__register_century_month] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
		_date_time.date = ((_data[__register_date] & (__bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_date] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
		_date_time.day = _data[__register_day] & (__bit_2 | __bit_1 | __bit_0);
		_date_time.AM_PM_flag = (_data[__register_hour] & __bit_6) != 0;
		_date_time.hour = (_data[__register_hour] & (__bit_3 | __bit_2 | __bit_1 | __bit_0)) + ((_data[__register_hour] & __bit_4) >> 4) * 10;
		if (_date_time.AM_PM_flag)
		{
			_date_time.PM_flag = (_data[__register_hour] & __bit_5) != 0;
		}
		else
		{
			_date_time.PM_flag = false;
			_date_time.hour += ((_data[__register_hour] & __bit_5) >> 5) * 20;
		}
		_date_time.minutes = ((_data[__register_minutes] & (__bit_6 | __bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_minutes] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
		_date_time.seconds = ((_data[__register_seconds] & (__bit_6 | __bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_seconds] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
	}
	else
	{
		clear(&_date_time, sizeof(_date_time));
	}
}

// A1
void ROBO_DS3231::read_A1()
{
	if (_valid)
	{
		_A1.M4_flag = (_data[__register_A1_day_date] & __bit_7) != 0;
		_A1.DY_DT_flag = (_data[__register_A1_day_date] & __bit_6) != 0;
		if (_A1.DY_DT_flag)
		{
			_A1.day_date = _data[__register_A1_day_date] & (__bit_2 | __bit_1 | __bit_0);
		}
		else
		{
			_A1.day_date = (_data[__register_A1_day_date] & (__bit_3 | __bit_2 | __bit_1 | __bit_0)) + ((_data[__register_A1_day_date] & (__bit_5 | __bit_4)) >> 4) * 10;
		}
		_A1.M3_flag = (_data[__register_A1_hour] & __bit_7) != 0;
		_A1.AM_PM_flag = (_data[__register_A1_hour] & __bit_6) != 0;
		_A1.hour = (_data[__register_A1_hour] & (__bit_3 | __bit_2 | __bit_1 | __bit_0)) + ((_data[__register_A1_hour] & __bit_4) >> 4) * 10;
		if (_A1.AM_PM_flag)
		{
			_A1.PM_flag = (_data[__register_hour] & __bit_5) != 0;
		}
		else
		{
			_A1.PM_flag = false;
			_A1.hour += ((_data[__register_A1_hour] & __bit_5) >> 5) * 20;
		}
		_A1.M2_flag = (_data[__register_A1_minutes] & __bit_7) != 0;
		_A1.minutes = ((_data[__register_A1_minutes] & (__bit_6 | __bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_A1_minutes] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
		_A1.M1_flag = (_data[__register_A1_seconds] & __bit_7) != 0;
		_A1.seconds = ((_data[__register_A1_seconds] & (__bit_6 | __bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_A1_seconds] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
	}
	else
	{
		clear(&_A1, sizeof(_A1));
	}
}

// A2
void ROBO_DS3231::read_A2()
{
	if (_valid)
	{
		_A2.M4_flag = (_data[__register_A2_day_date] & __bit_7) != 0;
		_A2.DY_DT_flag = (_data[__register_A2_day_date] & __bit_6) != 0;
		if (_A2.DY_DT_flag)
		{
			_A2.day_date = _data[__register_A2_day_date] & (__bit_2 | __bit_1 | __bit_0);
		}
		else
		{
			_A2.day_date = (_data[__register_A2_day_date] & (__bit_3 | __bit_2 | __bit_1 | __bit_0)) + ((_data[__register_A2_day_date] & (__bit_5 | __bit_4)) >> 4) * 10;
		}
		_A2.M3_flag = (_data[__register_A2_hour] & __bit_7) != 0;
		_A2.AM_PM_flag = (_data[__register_A2_hour] & __bit_6) != 0;
		_A2.hour = (_data[__register_A2_hour] & (__bit_3 | __bit_2 | __bit_1 | __bit_0)) + ((_data[__register_A2_hour] & __bit_4) >> 4) * 10;
		if (_A2.AM_PM_flag)
		{
			_A2.PM_flag = (_data[__register_hour] & __bit_5) != 0;
		}
		else
		{
			_A2.PM_flag = false;
			_A2.hour += ((_data[__register_A2_hour] & __bit_5) >> 5) * 20;
		}
		_A2.M2_flag = (_data[__register_A2_minutes] & __bit_7) != 0;
		_A2.minutes = ((_data[__register_A2_minutes] & (__bit_6 | __bit_5 | __bit_4)) >> 4) * 10 + (_data[__register_A2_minutes] & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
	}
	else
	{
		clear(&_A2, sizeof(_A2));
	}
}

// Control
void ROBO_DS3231::read_control()
{
	if (_valid)
	{
		_control = _data[__register_control];
	}
	else
	{
		clear(&_control, sizeof(_control));
	}
}

// Control/Status
void ROBO_DS3231::read_control_status()
{
	if (_valid)
	{
		_control_status = _data[__register_control_status];
	}
	else
	{
		clear(&_control_status, sizeof(_control_status));
	}
}

// Aging offset
void ROBO_DS3231::read_aging_offset()
{
	if (_valid)
	{
		_aging_offset = _data[__register_aging_offset];
	}
	else
	{
		clear(&_aging_offset, sizeof(_aging_offset));
	}
}

// Temperature
void ROBO_DS3231::read_temperature()
{
	if (_valid)
	{
		_temperature = (float)((int16_t)((_data[__register_temperature_MSB] & __bit_7) ? -1 : 1) * ((((uint16_t)_data[__register_temperature_MSB] & (__bit_6 | __bit_5 | __bit_4 | __bit_3 | __bit_2 | __bit_1 | __bit_0)) << 2) + ((uint16_t)(_data[__register_temperature_LSB]) >> 6))) / 4;
	}
	else
	{
		clear(&_temperature, sizeof(_temperature));
	}
}

// A1
void ROBO_DS3231::set_A1_DY_DT_flag(const bool DY_DT_flag)
{
	_A1.DY_DT_flag = DY_DT_flag;
}

void ROBO_DS3231::set_A1_M4_flag(const bool M4_flag)
{
	_A1.M4_flag = M4_flag;
}

void ROBO_DS3231::set_A1_M3_flag(const bool M3_flag)
{
	_A1.M3_flag = M3_flag;
}

void ROBO_DS3231::set_A1_M2_flag(const bool M2_flag)
{
	_A1.M2_flag = M2_flag;
}

void ROBO_DS3231::set_A1_M1_flag(const bool M1_flag)
{
	_A1.M1_flag = M1_flag;
}

void ROBO_DS3231::set_A1_day_date(const uint8_t day_date)
{
	_A1.day_date = day_date;
}

void ROBO_DS3231::set_A1_AM_PM_flag(const bool AM_PM_flag)
{
	_A1.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_A1_PM_flag(const bool PM_flag)
{
	_A1.PM_flag = PM_flag;
}

void ROBO_DS3231::set_A1_hour(const uint8_t hour)
{
	_A1.hour = hour;
}

void ROBO_DS3231::set_A1_minutes(const uint8_t minutes)
{
	_A1.minutes = minutes;
}

void ROBO_DS3231::set_A1_seconds(const uint8_t seconds)
{
	_A1.seconds = seconds;
}

// A2
void ROBO_DS3231::set_A2_DY_DT_flag(const bool DY_DT_flag)
{
	_A2.DY_DT_flag = DY_DT_flag;
}

void ROBO_DS3231::set_A2_M4_flag(const bool M4_flag)
{
	_A2.M4_flag = M4_flag;
}

void ROBO_DS3231::set_A2_M3_flag(const bool M3_flag)
{
	_A2.M3_flag = M3_flag;
}

void ROBO_DS3231::set_A2_M2_flag(const bool M2_flag)
{
	_A2.M2_flag = M2_flag;
}

void ROBO_DS3231::set_A2_day_date(const uint8_t day_date)
{
	_A2.day_date = day_date;
}

void ROBO_DS3231::set_A2_AM_PM_flag(const bool AM_PM_flag)
{
	_A2.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_A2_PM_flag(const bool PM_flag)
{
	_A2.PM_flag = PM_flag;
}

void ROBO_DS3231::set_A2_hour(const uint8_t hour)
{
	_A2.hour = hour;
}

void ROBO_DS3231::set_A2_minutes(const uint8_t minutes)
{
	_A2.minutes = minutes;
}

// Date, time
void ROBO_DS3231::set_year(const uint8_t year)
{
	_date_time.year = year;
}

void ROBO_DS3231::set_century_flag(const bool century_flag)
{
	_date_time.century_flag = century_flag;
}

void ROBO_DS3231::set_month(const uint8_t month)
{
	_date_time.month = month;
}

void ROBO_DS3231::set_date(const uint8_t date)
{
	_date_time.date = date;
}

void ROBO_DS3231::set_day(const uint8_t day)
{
	_date_time.day = day;
}

void ROBO_DS3231::set_AM_PM_flag(const bool AM_PM_flag)
{
	_date_time.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_PM_flag(const bool PM_flag)
{
	_date_time.PM_flag = PM_flag;
}

void ROBO_DS3231::set_hour(const uint8_t hour)
{
	_date_time.hour = hour;
}

void ROBO_DS3231::set_minutes(const uint8_t minutes)
{
	_date_time.minutes = minutes;
}

void ROBO_DS3231::set_seconds(const uint8_t seconds)
{
	_date_time.seconds = seconds;
}

// Control
void ROBO_DS3231::set_control(const uint8_t control)
{
	_control = control;
}

// Control/Status
void ROBO_DS3231::set_control_status(const uint8_t control_status)
{
	_control_status = control_status;
}

// Aging offset
void ROBO_DS3231::set_aging_offset(const int8_t aging_offset)
{
	_aging_offset = aging_offset;
}

// Date, time
esp_err_t ROBO_DS3231::write_date_time()
{
	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	_data[__register_year] = (uint8_t)(_date_time.year % 10) | ((uint8_t)(_date_time.year / 10) << 4);
	_data[__register_century_month] = (uint8_t)(_date_time.month % 10) | (((uint8_t)(_date_time.month / 10) << 4) & __bit_4);
	if (_date_time.century_flag)
	{
		_data[__register_century_month] |= __bit_7;
	}
	_data[__register_date] = (uint8_t)(_date_time.date % 10) | (((uint8_t)(_date_time.date / 10) << 4) & (__bit_5 | __bit_4));
	_data[__register_day] = _date_time.day & (__bit_2 | __bit_1 | __bit_0);
	_data[__register_hour] = ((uint8_t)(_date_time.hour % 10) & (__bit_3 | __bit_2 | __bit_1 | __bit_0));
	if (_date_time.hour >= 10 && _date_time.hour < 20)
	{
		_data[__register_hour] |= __bit_4;
	}
	if (_date_time.AM_PM_flag)
	{
		_data[__register_hour] |= __bit_6;
		if (_date_time.PM_flag)
		{
			_data[__register_hour] |= __bit_5;
		}
	}
	else
	{
		if (_date_time.hour >= 20)
		{
			_data[__register_hour] |= __bit_5;
		}
	}
	_data[__register_minutes] = (uint8_t)(_date_time.minutes % 10) | (((uint8_t)(_date_time.minutes / 10) << 4) & (__bit_6 | __bit_5 | __bit_4));
	_data[__register_seconds] = (uint8_t)(_date_time.seconds % 10) | (((uint8_t)(_date_time.seconds / 10) << 4) & (__bit_6 | __bit_5 | __bit_4));
	return ROBO_I2C::register_write_data(_device, __register_date_time, _data + __register_date_time, __size_date_time);
}

// A1
esp_err_t ROBO_DS3231::write_A1()
{
	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	_data[__register_A1_seconds] = (uint8_t)(_A1.seconds % 10) | (((uint8_t)(_A1.seconds / 10) << 4) & (__bit_6 | __bit_5 | __bit_4));
	if (_A1.M1_flag)
	{
		_data[__register_A1_seconds] |= __bit_7;
	}
	_data[__register_A1_minutes] = (uint8_t)(_A1.minutes % 10) | (((uint8_t)(_A1.minutes / 10) << 4) & (__bit_6 | __bit_5 | __bit_4));
	if (_A1.M2_flag)
	{
		_data[__register_A1_minutes] |= __bit_7;
	}
	_data[__register_A1_hour] = (uint8_t)(_A1.hour % 10) & (__bit_3 | __bit_2 | __bit_1 | __bit_0);
	if (_A1.hour >= 10 && _A1.hour < 20)
	{
		_data[__register_A1_hour] |= __bit_4;
	}
	if (_A1.AM_PM_flag)
	{
		_data[__register_A1_hour] |= __bit_6;
		if (_date_time.PM_flag)
		{
			_data[__register_A1_hour] |= __bit_5;
		}
	}
	else
	{
		if (_A1.hour >= 20)
		{
			_data[__register_A1_hour] |= __bit_5;
		}
	}
	if (_A1.M3_flag)
	{
		_data[__register_A1_hour] |= __bit_7;
	}
	if (_A1.DY_DT_flag)
	{
		_data[__register_A1_day_date] = ((uint8_t)_A1.day_date & (__bit_2 | __bit_1 | __bit_0)) | __bit_6;
	}
	else
	{
		_data[__register_A1_day_date] = (uint8_t)(_A1.day_date % 10) | (((uint8_t)(_A1.day_date / 10) << 4) & (__bit_5 | __bit_4));
	}
	if (_A1.M4_flag)
	{
		_data[__register_A1_day_date] |= __bit_7;
	}
	return ROBO_I2C::register_write_data(_device, __register_A1, _data + __register_A1, __size_A1);
}

// A2
esp_err_t ROBO_DS3231::write_A2()
{
	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	_data[__register_A2_minutes] = (uint8_t)(_A2.minutes % 10) | (((uint8_t)(_A2.minutes / 10) << 4) & (__bit_6 | __bit_5 | __bit_4));
	if (_A2.M2_flag)
	{
		_data[__register_A2_minutes] |= __bit_7;
	}
	_data[__register_A2_hour] = (uint8_t)(_A2.hour % 10) & (__bit_3 | __bit_2 | __bit_1 | __bit_0);
	if (_A2.hour >= 10 && _A2.hour < 20)
	{
		_data[__register_A2_hour] |= __bit_4;
	}
	if (_A2.AM_PM_flag)
	{
		_data[__register_A2_hour] |= __bit_6;
		if (_date_time.PM_flag)
		{
			_data[__register_A2_hour] |= __bit_5;
		}
	}
	else
	{
		if (_A2.hour >= 20)
		{
			_data[__register_A2_hour] |= __bit_5;
		}
	}
	if (_A2.M3_flag)
	{
		_data[__register_A2_hour] |= __bit_7;
	}
	if (_A2.DY_DT_flag)
	{
		_data[__register_A2_day_date] = ((uint8_t)_A2.day_date & (__bit_2 | __bit_1 | __bit_0)) | __bit_6;
	}
	else
	{
		_data[__register_A2_day_date] = (uint8_t)(_A2.day_date % 10) | (((uint8_t)(_A2.day_date / 10) << 4) & (__bit_5 | __bit_4));
	}
	if (_A2.M4_flag)
	{
		_data[__register_A2_day_date] |= __bit_7;
	}
	return ROBO_I2C::register_write_data(_device, __register_A2, _data + __register_A2, __size_A2);
}

// Detect
bool ROBO_DS3231::detect() const
{
	return ROBO_I2C::detect(_address);
}

// Initialization
esp_err_t ROBO_DS3231::initialize()
{
	esp_err_t err = {};
	if (_device == nullptr)
	{
		err = ROBO_I2C::device(_address, _device);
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
	if (_valid)
	{
		struct tm timeinfo = {};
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
		timeinfo.tm_mon = get_month() - 1;
		timeinfo.tm_year = get_year() + 100;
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

		const struct timeval tv = {timestamp, 0};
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
	if (_device == nullptr)
	{
		if (const esp_err_t err = ROBO_I2C::device(_address, _device); err != ESP_OK)
		{
			return err;
		}
	}
	time_t timestamp = time(NULL);
	struct tm timeinfo;
	localtime_r(&timestamp, &timeinfo);
	set_year(timeinfo.tm_year % 100);
	set_month(timeinfo.tm_mon + 1);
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
	_valid = false;
	clear(_data, __data_size);

	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	const esp_err_t err = ROBO_I2C::register_read_data(_device, __register_date_time, _data, __data_size);
	_valid = (err == ESP_OK);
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
	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	_data[__register_control] = _control;
	return ROBO_I2C::register_write_data(_device, __register_control, _data + __register_control, __size_control);
}

// Control/Status
esp_err_t ROBO_DS3231::write_control_status()
{
	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	_data[__register_control_status] = _control_status;
	return ROBO_I2C::register_write_data(_device, __register_control_status, _data + __register_control_status, __size_control_status);
}

// Aging offset
esp_err_t ROBO_DS3231::write_aging_offset()
{
	if (_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	_data[__register_aging_offset] = _aging_offset;
	return ROBO_I2C::register_write_data(_device, __register_aging_offset, _data + __register_aging_offset, __size_aging_offset);
}
