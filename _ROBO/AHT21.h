#pragma once

#include "std.h"
#include "I2C.h"
#include "thread.h"
#include "settings.h"

class ROBO_AHT21: public ROBO_thread
{
	private:
		static constexpr auto TAG = "ROBO_AHT21";
		static constexpr ROBO_I2C::address_t ADDRESS = ROBO_I2C::ADDRESS::AHT21;
		struct REGISTERS
		{
			static constexpr auto STATUS = 0x71;
			static constexpr auto TRIGGER = 0xac;
		};
		struct TRIGGER
		{
			static constexpr auto BYTE_1 = 0x33;
			static constexpr auto BYTE_2 = 0x00;
		};
		static constexpr auto STATUS_READY = 0x18;
		static constexpr auto DELAY_80_MILLIS = 80;
		static constexpr uint8_t BUSY_MASK = 0x80;
		enum class e_tasks
		{
			IDLE,
			WAITING_80,
			READ
		};
		ROBO_I2C::device_t m_device{};
		float_optional_t m_humidity{std::nullopt};
		float_optional_t m_temperature{std::nullopt};
		ROBO_timer::tick_t m_last_millis{};
		e_tasks m_task{e_tasks::IDLE};
		bool m_initialized{false};
		inline void set_temperature(const float_optional_t temperature)
		{
			m_temperature = temperature;
		}
		inline void set_humidity(const float_optional_t humidity)
		{
			m_humidity = humidity;
		}
		void reset();
	public:
		inline bool detect() const
		{
			return ROBO_I2C::detect(ADDRESS);
		}
		inline float_optional_t temperature() const
		{
			return m_temperature;
		}
		inline float_optional_t humidity() const
		{
			return m_humidity;
		}
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_AHT21(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
