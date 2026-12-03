#pragma once

#include "GPIO.h"
#include "IR.h"

class ROBO_IR_NEC: public ROBO_IR
{
	private:
		static constexpr auto TAG = "ROBO_IR_NEC";
		static constexpr auto MAX_ERROR = 10;
		static constexpr auto MAX_INTERVAL = 120000;
		static constexpr auto PREAMBLE_HIGH = 9000;
		static constexpr auto PREAMBLE_LOW_PACKET = 4500;
		static constexpr auto PREAMBLE_LOW_REPEAT = 2250;
		static constexpr auto BIT_START = 560;
		static constexpr auto BIT_0 = 1120;
		static constexpr auto BIT_1 = 2250;
		static uint32_t _data;
		static uint8_t address()
		{
			return static_cast<uint8_t>(_data);
		}
		static uint8_t address_inverse()
		{
			return static_cast<uint8_t>(_data >> 8);
		}
		static uint8_t command()
		{
			return static_cast<uint8_t>(_data >> 16);
		}
		static uint8_t command_inverse()
		{
			return static_cast<uint8_t>(_data >> 24);
		}
		enum class __states
		{
			WAITING_PREAMBLE,
			PREAMBLE,
			PREAMBLE_REPEAT,
			PACKET,
			PACKET_END
		};
		struct isr_event_t
		{
			ROBO_timer::tick_t _micros;
			ROBO_timer::tick_t _pulse_width;
			bool _level;
		};
		static constexpr auto QUEUE_SIZE = 200;
		static QueueHandle_t _QueueHandle;
		static __states _state;
		static ROBO_timer::tick_t _bit_micros;
		static ROBO_timer::tick_t _micros;
		static ROBO_timer::tick_t _micros_high;
		static ROBO_timer::tick_t _micros_interval;
		static ROBO_timer::tick_t _micros_preamble;
		static uint32_t _shift;
		static gpio_num_t _gpio_num;
		static bool _received;
		static void IRAM_ATTR ISR(void* args);
	public:
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_IR_NEC(ROBO_settings& settings, const gpio_num_t gpio_num):
			ROBO_IR(settings)
		{
			_gpio_num = gpio_num;
		}
};
