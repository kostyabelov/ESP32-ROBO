#pragma once

#include "std.h"
#include <mutex>
#include "thread.h"
#include "settings.h"
#include "I2C.h"

class ROBO_AHT21: public ROBO_thread
{
	private:
		static constexpr auto __TAG = "ROBO_AHT21";
		struct __REGISTERS
		{
			static constexpr auto STATUS = 0x71;
			static constexpr auto TRIGGER = 0xac;
		};
		struct __TRIGGER
		{
			static constexpr auto BYTE_1 = 0x30;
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
		ROBO_I2C::__type_address _address = {ROBO_I2C::__address::AHT21};
		ROBO_I2C::__type_device _device = {};
		std::mutex _mutex;
		__type_float_optional _humidity = {std::nullopt};
		__type_float_optional _temperature = {std::nullopt};
		ROBO_timer::__type _last_millis = {};
		__tasks _task = {__tasks::idle};
		bool _initialized = {false};
		inline void set_temperature(const __type_float_optional temperature)
		{
			_mutex.lock();
			_temperature = temperature;
			_mutex.unlock();
		}
		inline void set_humidity(const __type_float_optional humidity)
		{
			_mutex.lock();
			_humidity = humidity;
			_mutex.unlock();
		}
		void reset();
	public:
		inline bool detect() const
		{
			return ROBO_I2C::detect(_address);
		}
		inline __type_float_optional temperature()
		{
			_mutex.lock();
			__type_float_optional result = _temperature;
			_mutex.unlock();
			return result;
		}
		inline __type_float_optional humidity()
		{
			_mutex.lock();
			__type_float_optional result = _humidity;
			_mutex.unlock();
			return result;
		}
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_AHT21(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
