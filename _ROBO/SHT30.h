#pragma once

#include "std.h"
#include "settings.h"
#include "thread.h"
#include "I2C.h"

class ROBO_SHT30: public ROBO_thread
{
	private:
		static constexpr auto __TAG = "ROBO_SHT30";
		static constexpr auto __trigger_1 = 0x24;
		static constexpr auto __trigger_2 = 0x00;
		static constexpr auto __read_delay_millis = 20;
		static constexpr ROBO_I2C::address_t __address = ROBO_I2C::__address::SHT30;
		enum class __states
		{
			idle,
			delay
		};
		ROBO_I2C::device_t _device{};
		float_optional_t _humidity{std::nullopt};
		float_optional_t _temperature{std::nullopt};
		ROBO_timer::tick_t _delay_millis{};
		__states _state{__states::idle};
		void reset();
	public:
		inline float_optional_t humidity() const
		{
			return _humidity;
		}
		inline float_optional_t temperature() const
		{
			return _temperature;
		}
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_SHT30(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
