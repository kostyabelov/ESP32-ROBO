#pragma once

#include "std.h"
#include "settings.h"
#include "thread.h"
#include "I2C.h"

class ROBO_SHT30: public ROBO_thread
{
	private:
		static constexpr auto TAG = "ROBO_SHT30";
		static constexpr auto TRIGGER_1 = 0x24;
		static constexpr auto TRIGGER_2 = 0x00;
		static constexpr auto READ_DELAY_MILLIS = 20;
		static constexpr ROBO_I2C::address_t ADDRESS = ROBO_I2C::ADDRESS::SHT30;
		enum class __states
		{
			IDLE,
			DELAY
		};
		ROBO_I2C::device_t device_{};
		float_optional_t humidity_{std::nullopt};
		float_optional_t temperature_{std::nullopt};
		ROBO_timer::tick_t delay_millis_{};
		__states state_{__states::IDLE};
		void reset();
	public:
		inline float_optional_t humidity() const
		{
			return humidity_;
		}
		inline float_optional_t temperature() const
		{
			return temperature_;
		}
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_SHT30(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
