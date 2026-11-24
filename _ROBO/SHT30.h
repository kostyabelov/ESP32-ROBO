#pragma once

#include "std.h"
#include <cmath>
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
		enum class __states
		{
			idle,
			delay,
			read
		};
		ROBO_I2C::__type_device _device = {};
		ROBO_I2C::__type_address _address = {ROBO_I2C::__address::SHT30};
		__type_float_optional _humidity = {std::nullopt};
		__type_float_optional _temperature = {std::nullopt};
		ROBO_timer::__type _delay_millis = {};
		__states _state = {__states::idle};
		inline bool detect() const
		{
			return ROBO_I2C::detect(_address);
		}
		void reset();
	public:
		inline __type_float_optional humidity() const
		{
			return _humidity;
		}
		inline __type_float_optional temperature() const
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
