#pragma once

#include "std.h"
#include "I2C.h"
#include "thread.h"
#include "settings.h"

class ROBO_AHT21: public ROBO_thread
{
	private:
		static constexpr auto __TAG = "ROBO_AHT21";
		static constexpr ROBO_I2C::address_t __address = ROBO_I2C::__address::AHT21;
		struct __REGISTERS
		{
			static constexpr auto STATUS = 0x71;
			static constexpr auto TRIGGER = 0xac;
		};
		struct __TRIGGER
		{
			static constexpr auto BYTE_1 = 0x33;
			static constexpr auto BYTE_2 = 0x00;
		};
		static constexpr auto __STATUS_READY = 0x18;
		static constexpr auto __delay_80_millis = 80;
		static constexpr uint8_t __busy_mask = 0x80;
		enum class __tasks
		{
			idle,
			waiting_80,
			read
		};
		ROBO_I2C::device_t _device{};
		float_optional_t _humidity{std::nullopt};
		float_optional_t _temperature{std::nullopt};
		ROBO_timer::tick_t _last_millis{};
		__tasks _task{__tasks::idle};
		bool _initialized{false};
		inline void set_temperature(const float_optional_t temperature)
		{
			_temperature = temperature;
		}
		inline void set_humidity(const float_optional_t humidity)
		{
			_humidity = humidity;
		}
		void reset();
	public:
		inline bool detect() const
		{
			return ROBO_I2C::detect(__address);
		}
		inline float_optional_t temperature() const
		{
			return _temperature;
		}
		inline float_optional_t humidity() const
		{
			return _humidity;
		}
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_AHT21(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
