#pragma once

#include "I2C.h"
#include "thread.h"

class ROBO_DS3231: public ROBO_thread
{
	private:
		static constexpr auto TAG = "ROBO_DS3231";
		static constexpr ROBO_I2C::address_t ADDRESS = ROBO_I2C::ADDRESS::DS3231;
		static constexpr auto REGISTER_DATE_TIME = 0x00;
		static constexpr auto SIZE_DATE_TIME = 7;
		static constexpr auto REGISTER_SECONDS = 0x00;
		static constexpr auto REGISTER_MINUTES = 0x01;
		static constexpr auto REGISTER_HOUR = 0x02;
		static constexpr auto REGISTER_DAY = 0x03;
		static constexpr auto REGISTER_DATE = 0x04;
		static constexpr auto REGISTER_CENTURY_MONTH = 0x05;
		static constexpr auto REGISTER_YEAR = 0x06;
		static constexpr auto REGISTER_A1 = 0x07;
		static constexpr auto SIZE_A1 = 4;
		static constexpr auto REGISTER_A1_SECONDS = 0x07;
		static constexpr auto REGISTER_A1_MINUTES = 0x08;
		static constexpr auto REGISTER_A1_HOUR = 0x09;
		static constexpr auto REGISTER_A1_DAY_DATE = 0x0a;
		static constexpr auto REGISTER_A2 = 0x0b;
		static constexpr auto SIZE_A2 = 3;
		static constexpr auto REGISTER_A2_MINUTES = 0x0b;
		static constexpr auto REGISTER_A2_HOUR = 0x0c;
		static constexpr auto REGISTER_A2_DAY_DATE = 0x0d;
		static constexpr auto REGISTER_CONTROL = 0x0e;
		static constexpr auto SIZE_CONTROL = 1;
		static constexpr auto REGISTER_CONTROL_STATUS = 0x0f;
		static constexpr auto SIZE_CONTROL_STATUS = 1;
		static constexpr auto REGISTER_AGING_OFFSET = 0x10;
		static constexpr auto SIZE_AGING_OFFSET = 1;
		static constexpr auto REGISTER_TEMPERATURE = 0x11;
		static constexpr auto SIZE_TEMPERATURE = 2;
		static constexpr auto REGISTER_TEMPERATURE_MSB = 0x11;
		static constexpr auto REGISTER_TEMPERATURE_LSB = 0x12;
		static constexpr auto DATA_SIZE = 19;
		uint8_t m_data[DATA_SIZE]{};
		struct
		{
			uint8_t year{0};
			bool century_flag{false};
			uint8_t month{0};
			uint8_t date{0};
			uint8_t day{0};
			bool AM_PM_flag{false};
			bool PM_flag{false};
			uint8_t hour{0};
			uint8_t minutes{0};
			uint8_t seconds{0};
		} m_date_time;
		struct
		{
			bool DY_DT_flag{false};
			bool M4_flag{false};
			bool M3_flag{false};
			bool M2_flag{false};
			bool M1_flag{false};
			uint8_t day_date{0};
			bool AM_PM_flag{false};
			bool PM_flag{false};
			uint8_t hour{0};
			uint8_t minutes{0};
			uint8_t seconds{0};
		} m_A1;
		struct
		{
			bool DY_DT_flag{false};
			bool M4_flag{false};
			bool M3_flag{false};
			bool M2_flag{false};
			uint8_t day_date{0};
			bool AM_PM_flag{false};
			bool PM_flag{false};
			uint8_t hour{0};
			uint8_t minutes{0};
		} m_A2;
		uint8_t m_control{0};
		uint8_t m_control_status{0};
		int8_t m_aging_offset{0};
		float m_temperature{0};
		ROBO_I2C::device_t m_device{};
		bool m_valid{false};
		esp_err_t read_data();
		void read_date_time();
		void read_A1();
		void read_A2();
		void read_control();
		void read_control_status();
		void read_aging_offset();
		void read_temperature();
	public:
		static constexpr auto DS3231_YEAR_TM = 100;
		static constexpr auto DS3231_MONTH_TM = 1;
		bool detect() const;
		esp_err_t initialize() override;
		esp_err_t update();
		bool get_A1_DY_DT_flag() const;
		bool get_A1_M4_flag() const;
		bool get_A1_M3_flag() const;
		bool get_A1_M2_flag() const;
		bool get_A1_M1_flag() const;
		uint8_t get_A1_day_date() const;
		bool get_A1_AM_PM_flag() const;
		bool get_A1_PM_flag() const;
		uint8_t get_A1_hour() const;
		uint8_t get_A1_minutes() const;
		uint8_t get_A1_seconds() const;
		bool get_A2_DY_DT_flag() const;
		bool get_A2_M4_flag() const;
		bool get_A2_M3_flag() const;
		bool get_A2_M2_flag() const;
		uint8_t get_A2_day_date() const;
		bool get_A2_AM_PM_flag() const;
		bool get_A2_PM_flag() const;
		uint8_t get_A2_hour() const;
		uint8_t get_A2_minutes() const;
		uint8_t get_year() const;
		bool get_century_flag() const;
		uint8_t get_month() const;
		uint8_t get_date() const;
		uint8_t get_day() const;
		bool get_AM_PM_flag() const;
		bool get_PM_flag() const;
		uint8_t get_hour() const;
		uint8_t get_minutes() const;
		uint8_t get_seconds() const;
		uint8_t get_control() const;
		uint8_t get_control_status() const;
		int8_t get_aging_offset() const;
		float get_temperature() const;
		void set_A1_DY_DT_flag(const bool DY_DT_flag);
		void set_A1_M4_flag(const bool M4_flag);
		void set_A1_M3_flag(const bool M3_flag);
		void set_A1_M2_flag(const bool M2_flag);
		void set_A1_M1_flag(const bool M1_flag);
		void set_A1_day_date(const uint8_t day_date);
		void set_A1_AM_PM_flag(const bool AM_PM_flag);
		void set_A1_PM_flag(const bool PM_flag);
		void set_A1_hour(const uint8_t hour);
		void set_A1_minutes(const uint8_t minutes);
		void set_A1_seconds(const uint8_t seconds);
		void set_A2_DY_DT_flag(const bool DY_DT_flag);
		void set_A2_M4_flag(const bool M4_flag);
		void set_A2_M3_flag(const bool M3_flag);
		void set_A2_M2_flag(const bool M2_flag);
		void set_A2_day_date(const uint8_t day_date);
		void set_A2_AM_PM_flag(const bool AM_PM_flag);
		void set_A2_PM_flag(const bool PM_flag);
		void set_A2_hour(const uint8_t hour);
		void set_A2_minutes(const uint8_t minutes);
		void set_year(const uint8_t year);
		void set_century_flag(const bool century = false);
		void set_month(const uint8_t month);
		void set_date(const uint8_t date);
		void set_day(const uint8_t day);
		void set_AM_PM_flag(const bool AM_PM_flag = false);
		void set_PM_flag(const bool PM_flag = false);
		void set_hour(const uint8_t hour);
		void set_minutes(const uint8_t minutes);
		void set_seconds(const uint8_t seconds);
		void set_control(const uint8_t control);
		void set_control_status(const uint8_t control_status);
		void set_aging_offset(const int8_t aging_offset);
		esp_err_t read();
		esp_err_t write_date_time();
		esp_err_t write_A1();
		esp_err_t write_A2();
		esp_err_t write_control();
		esp_err_t write_control_status();
		esp_err_t write_aging_offset();
		ROBO_DS3231(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
