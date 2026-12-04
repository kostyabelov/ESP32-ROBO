#include "DS3231.h"
#include <ctime>
#include <sys/time.h>
#include <cstring>
#include "std.h"

// A1
bool ROBO_DS3231::get_A1_DY_DT_flag() const
{
	return m_A1.DY_DT_flag;
}

bool ROBO_DS3231::get_A1_M4_flag() const
{
	return m_A1.M4_flag;
}

bool ROBO_DS3231::get_A1_M3_flag() const
{
	return m_A1.M3_flag;
}

bool ROBO_DS3231::get_A1_M2_flag() const
{
	return m_A1.M2_flag;
}

bool ROBO_DS3231::get_A1_M1_flag() const
{
	return m_A1.M1_flag;
}

uint8_t ROBO_DS3231::get_A1_day_date() const
{
	return m_A1.day_date;
}

bool ROBO_DS3231::get_A1_AM_PM_flag() const
{
	return m_A1.AM_PM_flag;
}

bool ROBO_DS3231::get_A1_PM_flag() const
{
	return m_A1.PM_flag;
}

uint8_t ROBO_DS3231::get_A1_hour() const
{
	return m_A1.hour;
}

uint8_t ROBO_DS3231::get_A1_minutes() const
{
	return m_A1.minutes;
}

uint8_t ROBO_DS3231::get_A1_seconds() const
{
	return m_A1.seconds;
}

// A2
bool ROBO_DS3231::get_A2_DY_DT_flag() const
{
	return m_A2.DY_DT_flag;
}

bool ROBO_DS3231::get_A2_M4_flag() const
{
	return m_A2.M4_flag;
}

bool ROBO_DS3231::get_A2_M3_flag() const
{
	return m_A2.M3_flag;
}

bool ROBO_DS3231::get_A2_M2_flag() const
{
	return m_A2.M2_flag;
}

uint8_t ROBO_DS3231::get_A2_day_date() const
{
	return m_A2.day_date;
}

bool ROBO_DS3231::get_A2_AM_PM_flag() const
{
	return m_A2.AM_PM_flag;
}

bool ROBO_DS3231::get_A2_PM_flag() const
{
	return m_A2.PM_flag;
}

uint8_t ROBO_DS3231::get_A2_hour() const
{
	return m_A2.hour;
}

uint8_t ROBO_DS3231::get_A2_minutes() const
{
	return m_A2.minutes;
}

// Date, time
uint8_t ROBO_DS3231::get_year() const
{
	return m_date_time.year;
}

bool ROBO_DS3231::get_century_flag() const
{
	return m_date_time.century_flag;
}

uint8_t ROBO_DS3231::get_month() const
{
	return m_date_time.month;
}

uint8_t ROBO_DS3231::get_date() const
{
	return m_date_time.date;
}

uint8_t ROBO_DS3231::get_day() const
{
	return m_date_time.day;
}

bool ROBO_DS3231::get_AM_PM_flag() const
{
	return m_date_time.AM_PM_flag;
}

bool ROBO_DS3231::get_PM_flag() const
{
	return m_date_time.PM_flag;
}

uint8_t ROBO_DS3231::get_hour() const
{
	return m_date_time.hour;
}

uint8_t ROBO_DS3231::get_minutes() const
{
	return m_date_time.minutes;
}

uint8_t ROBO_DS3231::get_seconds() const
{
	return m_date_time.seconds;
}

// Control
uint8_t ROBO_DS3231::get_control() const
{
	return m_control;
}

// Control/Status
uint8_t ROBO_DS3231::get_control_status() const
{
	return m_control_status;
}

// Aging offset
int8_t ROBO_DS3231::get_aging_offset() const
{
	return m_aging_offset;
}

// Temperature
float ROBO_DS3231::get_temperature() const
{
	return m_temperature;
}

// Date, time
void ROBO_DS3231::read_date_time()
{
	if (m_valid)
	{
		m_date_time.year = ((m_data[REGISTER_YEAR] & (BIT_7 | BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_YEAR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		m_date_time.century_flag = (m_data[REGISTER_CENTURY_MONTH] & BIT_7) != 0;
		m_date_time.month = ((m_data[REGISTER_CENTURY_MONTH] & BIT_4) >> 4) * 10 + (m_data[REGISTER_CENTURY_MONTH] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		m_date_time.date = ((m_data[REGISTER_DATE] & (BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_DATE] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		m_date_time.day = m_data[REGISTER_DAY] & (BIT_2 | BIT_1 | BIT_0);
		m_date_time.AM_PM_flag = (m_data[REGISTER_HOUR] & BIT_6) != 0;
		m_date_time.hour = (m_data[REGISTER_HOUR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((m_data[REGISTER_HOUR] & BIT_4) >> 4) * 10;
		if (m_date_time.AM_PM_flag)
		{
			m_date_time.PM_flag = (m_data[REGISTER_HOUR] & BIT_5) != 0;
		}
		else
		{
			m_date_time.PM_flag = false;
			m_date_time.hour += ((m_data[REGISTER_HOUR] & BIT_5) >> 5) * 20;
		}
		m_date_time.minutes = ((m_data[REGISTER_MINUTES] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_MINUTES] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		m_date_time.seconds = ((m_data[REGISTER_SECONDS] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_SECONDS] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	}
	else
	{
		m_date_time = {};
	}
}

// A1
void ROBO_DS3231::read_A1()
{
	if (m_valid)
	{
		m_A1.M4_flag = (m_data[REGISTER_A1_DAY_DATE] & BIT_7) != 0;
		m_A1.DY_DT_flag = (m_data[REGISTER_A1_DAY_DATE] & BIT_6) != 0;
		if (m_A1.DY_DT_flag)
		{
			m_A1.day_date = m_data[REGISTER_A1_DAY_DATE] & (BIT_2 | BIT_1 | BIT_0);
		}
		else
		{
			m_A1.day_date = (m_data[REGISTER_A1_DAY_DATE] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((m_data[REGISTER_A1_DAY_DATE] & (BIT_5 | BIT_4)) >> 4) * 10;
		}
		m_A1.M3_flag = (m_data[REGISTER_A1_HOUR] & BIT_7) != 0;
		m_A1.AM_PM_flag = (m_data[REGISTER_A1_HOUR] & BIT_6) != 0;
		m_A1.hour = (m_data[REGISTER_A1_HOUR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((m_data[REGISTER_A1_HOUR] & BIT_4) >> 4) * 10;
		if (m_A1.AM_PM_flag)
		{
			m_A1.PM_flag = (m_data[REGISTER_A1_HOUR] & BIT_5) != 0;
		}
		else
		{
			m_A1.PM_flag = false;
			m_A1.hour += ((m_data[REGISTER_A1_HOUR] & BIT_5) >> 5) * 20;
		}
		m_A1.M2_flag = (m_data[REGISTER_A1_MINUTES] & BIT_7) != 0;
		m_A1.minutes = ((m_data[REGISTER_A1_MINUTES] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_A1_MINUTES] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
		m_A1.M1_flag = (m_data[REGISTER_A1_SECONDS] & BIT_7) != 0;
		m_A1.seconds = ((m_data[REGISTER_A1_SECONDS] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_A1_SECONDS] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	}
	else
	{
		m_A1 = {};
	}
}

// A2
void ROBO_DS3231::read_A2()
{
	if (m_valid)
	{
		m_A2.M4_flag = (m_data[REGISTER_A2_DAY_DATE] & BIT_7) != 0;
		m_A2.DY_DT_flag = (m_data[REGISTER_A2_DAY_DATE] & BIT_6) != 0;
		if (m_A2.DY_DT_flag)
		{
			m_A2.day_date = m_data[REGISTER_A2_DAY_DATE] & (BIT_2 | BIT_1 | BIT_0);
		}
		else
		{
			m_A2.day_date = (m_data[REGISTER_A2_DAY_DATE] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((m_data[REGISTER_A2_DAY_DATE] & (BIT_5 | BIT_4)) >> 4) * 10;
		}
		m_A2.M3_flag = (m_data[REGISTER_A2_HOUR] & BIT_7) != 0;
		m_A2.AM_PM_flag = (m_data[REGISTER_A2_HOUR] & BIT_6) != 0;
		m_A2.hour = (m_data[REGISTER_A2_HOUR] & (BIT_3 | BIT_2 | BIT_1 | BIT_0)) + ((m_data[REGISTER_A2_HOUR] & BIT_4) >> 4) * 10;
		if (m_A2.AM_PM_flag)
		{
			m_A2.PM_flag = (m_data[REGISTER_A2_HOUR] & BIT_5) != 0;
		}
		else
		{
			m_A2.PM_flag = false;
			m_A2.hour += ((m_data[REGISTER_A2_HOUR] & BIT_5) >> 5) * 20;
		}
		m_A2.M2_flag = (m_data[REGISTER_A2_MINUTES] & BIT_7) != 0;
		m_A2.minutes = ((m_data[REGISTER_A2_MINUTES] & (BIT_6 | BIT_5 | BIT_4)) >> 4) * 10 + (m_data[REGISTER_A2_MINUTES] & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	}
	else
	{
		m_A2 = {};
	}
}

// Control
void ROBO_DS3231::read_control()
{
	if (m_valid)
	{
		m_control = m_data[REGISTER_CONTROL];
	}
	else
	{
		m_control = 0;
	}
}

// Control/Status
void ROBO_DS3231::read_control_status()
{
	if (m_valid)
	{
		m_control_status = m_data[REGISTER_CONTROL_STATUS];
	}
	else
	{
		m_control_status = 0;
	}
}

// Aging offset
void ROBO_DS3231::read_aging_offset()
{
	if (m_valid)
	{
		m_aging_offset = m_data[REGISTER_AGING_OFFSET];
	}
	else
	{
		m_aging_offset = 0;
	}
}

// Temperature
void ROBO_DS3231::read_temperature()
{
	if (m_valid)
	{
		m_temperature = static_cast<int8_t>(m_data[REGISTER_TEMPERATURE_MSB]) + (m_data[REGISTER_TEMPERATURE_LSB] >> 6) * 0.25f;
	}
	else
	{
		m_temperature = 0.0f;
	}
}

// A1
void ROBO_DS3231::set_A1_DY_DT_flag(const bool DY_DT_flag)
{
	m_A1.DY_DT_flag = DY_DT_flag;
}

void ROBO_DS3231::set_A1_M4_flag(const bool M4_flag)
{
	m_A1.M4_flag = M4_flag;
}

void ROBO_DS3231::set_A1_M3_flag(const bool M3_flag)
{
	m_A1.M3_flag = M3_flag;
}

void ROBO_DS3231::set_A1_M2_flag(const bool M2_flag)
{
	m_A1.M2_flag = M2_flag;
}

void ROBO_DS3231::set_A1_M1_flag(const bool M1_flag)
{
	m_A1.M1_flag = M1_flag;
}

void ROBO_DS3231::set_A1_day_date(const uint8_t day_date)
{
	m_A1.day_date = day_date;
}

void ROBO_DS3231::set_A1_AM_PM_flag(const bool AM_PM_flag)
{
	m_A1.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_A1_PM_flag(const bool PM_flag)
{
	m_A1.PM_flag = PM_flag;
}

void ROBO_DS3231::set_A1_hour(const uint8_t hour)
{
	m_A1.hour = hour;
}

void ROBO_DS3231::set_A1_minutes(const uint8_t minutes)
{
	m_A1.minutes = minutes;
}

void ROBO_DS3231::set_A1_seconds(const uint8_t seconds)
{
	m_A1.seconds = seconds;
}

// A2
void ROBO_DS3231::set_A2_DY_DT_flag(const bool DY_DT_flag)
{
	m_A2.DY_DT_flag = DY_DT_flag;
}

void ROBO_DS3231::set_A2_M4_flag(const bool M4_flag)
{
	m_A2.M4_flag = M4_flag;
}

void ROBO_DS3231::set_A2_M3_flag(const bool M3_flag)
{
	m_A2.M3_flag = M3_flag;
}

void ROBO_DS3231::set_A2_M2_flag(const bool M2_flag)
{
	m_A2.M2_flag = M2_flag;
}

void ROBO_DS3231::set_A2_day_date(const uint8_t day_date)
{
	m_A2.day_date = day_date;
}

void ROBO_DS3231::set_A2_AM_PM_flag(const bool AM_PM_flag)
{
	m_A2.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_A2_PM_flag(const bool PM_flag)
{
	m_A2.PM_flag = PM_flag;
}

void ROBO_DS3231::set_A2_hour(const uint8_t hour)
{
	m_A2.hour = hour;
}

void ROBO_DS3231::set_A2_minutes(const uint8_t minutes)
{
	m_A2.minutes = minutes;
}

// Date, time
void ROBO_DS3231::set_year(const uint8_t year)
{
	m_date_time.year = year;
}

void ROBO_DS3231::set_century_flag(const bool century_flag)
{
	m_date_time.century_flag = century_flag;
}

void ROBO_DS3231::set_month(const uint8_t month)
{
	m_date_time.month = month;
}

void ROBO_DS3231::set_date(const uint8_t date)
{
	m_date_time.date = date;
}

void ROBO_DS3231::set_day(const uint8_t day)
{
	m_date_time.day = day;
}

void ROBO_DS3231::set_AM_PM_flag(const bool AM_PM_flag)
{
	m_date_time.AM_PM_flag = AM_PM_flag;
}

void ROBO_DS3231::set_PM_flag(const bool PM_flag)
{
	m_date_time.PM_flag = PM_flag;
}

void ROBO_DS3231::set_hour(const uint8_t hour)
{
	m_date_time.hour = hour;
}

void ROBO_DS3231::set_minutes(const uint8_t minutes)
{
	m_date_time.minutes = minutes;
}

void ROBO_DS3231::set_seconds(const uint8_t seconds)
{
	m_date_time.seconds = seconds;
}

// Control
void ROBO_DS3231::set_control(const uint8_t control)
{
	m_control = control;
}

// Control/Status
void ROBO_DS3231::set_control_status(const uint8_t control_status)
{
	m_control_status = control_status;
}

// Aging offset
void ROBO_DS3231::set_aging_offset(const int8_t aging_offset)
{
	m_aging_offset = aging_offset;
}

// Date, time
esp_err_t ROBO_DS3231::write_date_time()
{
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	m_data[REGISTER_YEAR] = static_cast<uint8_t>((m_date_time.year % 10) | ((m_date_time.year / 10) << 4));
	m_data[REGISTER_CENTURY_MONTH] = static_cast<uint8_t>((m_date_time.month % 10) | (((m_date_time.month / 10) << 4) & BIT_4));
	if (m_date_time.century_flag)
	{
		m_data[REGISTER_CENTURY_MONTH] |= BIT_7;
	}
	m_data[REGISTER_DATE] = static_cast<uint8_t>((m_date_time.date % 10) | (((m_date_time.date / 10) << 4) & (BIT_5 | BIT_4)));
	m_data[REGISTER_DAY] = m_date_time.day & (BIT_2 | BIT_1 | BIT_0);
	m_data[REGISTER_HOUR] = static_cast<uint8_t>(((m_date_time.hour % 10) & (BIT_3 | BIT_2 | BIT_1 | BIT_0)));
	if (m_date_time.hour >= 10 && m_date_time.hour < 20)
	{
		m_data[REGISTER_HOUR] |= BIT_4;
	}
	if (m_date_time.AM_PM_flag)
	{
		m_data[REGISTER_HOUR] |= BIT_6;
		if (m_date_time.PM_flag)
		{
			m_data[REGISTER_HOUR] |= BIT_5;
		}
	}
	else
	{
		if (m_date_time.hour >= 20)
		{
			m_data[REGISTER_HOUR] |= BIT_5;
		}
	}
	m_data[REGISTER_MINUTES] = static_cast<uint8_t>((m_date_time.minutes % 10) | (((m_date_time.minutes / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	m_data[REGISTER_SECONDS] = static_cast<uint8_t>((m_date_time.seconds % 10) | (((m_date_time.seconds / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	return ROBO_I2C::register_write_data(m_device, REGISTER_DATE_TIME, m_data + REGISTER_DATE_TIME, SIZE_DATE_TIME);
}

// A1
esp_err_t ROBO_DS3231::write_A1()
{
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	m_data[REGISTER_A1_SECONDS] = static_cast<uint8_t>((m_A1.seconds % 10) | (((m_A1.seconds / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	if (m_A1.M1_flag)
	{
		m_data[REGISTER_A1_SECONDS] |= BIT_7;
	}
	m_data[REGISTER_A1_MINUTES] = static_cast<uint8_t>((m_A1.minutes % 10) | (((m_A1.minutes / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	if (m_A1.M2_flag)
	{
		m_data[REGISTER_A1_MINUTES] |= BIT_7;
	}
	m_data[REGISTER_A1_HOUR] = static_cast<uint8_t>((m_A1.hour % 10) & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	if (m_A1.hour >= 10 && m_A1.hour < 20)
	{
		m_data[REGISTER_A1_HOUR] |= BIT_4;
	}
	if (m_A1.AM_PM_flag)
	{
		m_data[REGISTER_A1_HOUR] |= BIT_6;
		if (m_A1.PM_flag)
		{
			m_data[REGISTER_A1_HOUR] |= BIT_5;
		}
	}
	else
	{
		if (m_A1.hour >= 20)
		{
			m_data[REGISTER_A1_HOUR] |= BIT_5;
		}
	}
	if (m_A1.M3_flag)
	{
		m_data[REGISTER_A1_HOUR] |= BIT_7;
	}
	if (m_A1.DY_DT_flag)
	{
		m_data[REGISTER_A1_DAY_DATE] = static_cast<uint8_t>((m_A1.day_date & (BIT_2 | BIT_1 | BIT_0)) | BIT_6);
	}
	else
	{
		m_data[REGISTER_A1_DAY_DATE] = static_cast<uint8_t>((m_A1.day_date % 10) | (((m_A1.day_date / 10) << 4) & (BIT_5 | BIT_4)));
	}
	if (m_A1.M4_flag)
	{
		m_data[REGISTER_A1_DAY_DATE] |= BIT_7;
	}
	return ROBO_I2C::register_write_data(m_device, REGISTER_A1, m_data + REGISTER_A1, SIZE_A1);
}

// A2
esp_err_t ROBO_DS3231::write_A2()
{
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	m_data[REGISTER_A2_MINUTES] = static_cast<uint8_t>((m_A2.minutes % 10) | (((m_A2.minutes / 10) << 4) & (BIT_6 | BIT_5 | BIT_4)));
	if (m_A2.M2_flag)
	{
		m_data[REGISTER_A2_MINUTES] |= BIT_7;
	}
	m_data[REGISTER_A2_HOUR] = static_cast<uint8_t>((m_A2.hour % 10) & (BIT_3 | BIT_2 | BIT_1 | BIT_0));
	if (m_A2.hour >= 10 && m_A2.hour < 20)
	{
		m_data[REGISTER_A2_HOUR] |= BIT_4;
	}
	if (m_A2.AM_PM_flag)
	{
		m_data[REGISTER_A2_HOUR] |= BIT_6;
		if (m_A2.PM_flag)
		{
			m_data[REGISTER_A2_HOUR] |= BIT_5;
		}
	}
	else
	{
		if (m_A2.hour >= 20)
		{
			m_data[REGISTER_A2_HOUR] |= BIT_5;
		}
	}
	if (m_A2.M3_flag)
	{
		m_data[REGISTER_A2_HOUR] |= BIT_7;
	}
	if (m_A2.DY_DT_flag)
	{
		m_data[REGISTER_A2_DAY_DATE] = static_cast<uint8_t>((m_A2.day_date & (BIT_2 | BIT_1 | BIT_0)) | BIT_6);
	}
	else
	{
		m_data[REGISTER_A2_DAY_DATE] = static_cast<uint8_t>((m_A2.day_date % 10) | (((m_A2.day_date / 10) << 4) & (BIT_5 | BIT_4)));
	}
	if (m_A2.M4_flag)
	{
		m_data[REGISTER_A2_DAY_DATE] |= BIT_7;
	}
	return ROBO_I2C::register_write_data(m_device, REGISTER_A2, m_data + REGISTER_A2, SIZE_A2);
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
	if (m_device == nullptr)
	{
		err = ROBO_I2C::device(ADDRESS, m_device);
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
	if (m_valid)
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
	if (m_device == nullptr)
	{
		if (const esp_err_t err = ROBO_I2C::device(ADDRESS, m_device); err != ESP_OK)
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
	m_valid = false;
	std::memset(m_data, 0, sizeof(m_data));
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	const esp_err_t err = ROBO_I2C::register_read_data(m_device, REGISTER_DATE_TIME, m_data, DATA_SIZE);
	m_valid = (err == ESP_OK);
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
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	m_data[REGISTER_CONTROL] = m_control;
	return ROBO_I2C::register_write_data(m_device, REGISTER_CONTROL, m_data + REGISTER_CONTROL, SIZE_CONTROL);
}

// Control/Status
esp_err_t ROBO_DS3231::write_control_status()
{
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	m_data[REGISTER_CONTROL_STATUS] = m_control_status;
	return ROBO_I2C::register_write_data(m_device, REGISTER_CONTROL_STATUS, m_data + REGISTER_CONTROL_STATUS, SIZE_CONTROL_STATUS);
}

// Aging offset
esp_err_t ROBO_DS3231::write_aging_offset()
{
	if (m_device == nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	m_data[REGISTER_AGING_OFFSET] = m_aging_offset;
	return ROBO_I2C::register_write_data(m_device, REGISTER_AGING_OFFSET, m_data + REGISTER_AGING_OFFSET, SIZE_AGING_OFFSET);
}
