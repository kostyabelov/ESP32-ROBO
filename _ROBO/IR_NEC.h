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
		static uint32_t data_;
		static uint8_t address()
		{
			return static_cast<uint8_t>(data_);
		}
		static uint8_t address_inverse()
		{
			return static_cast<uint8_t>(data_ >> 8);
		}
		static uint8_t command()
		{
			return static_cast<uint8_t>(data_ >> 16);
		}
		static uint8_t command_inverse()
		{
			return static_cast<uint8_t>(data_ >> 24);
		}
		enum class __states
		{
			WAITING_PREAMBLE,
			PREAMBLE,
			PREAMBLE_REPEAT,
			PACKET,
			PACKET_END
		};
		struct __ISR_event
		{
			ROBO_timer::tick_t micros_;
			ROBO_timer::tick_t pulse_width_;
			bool level_;
		};
		static constexpr auto QUEUE_SIZE = 200;
		static QueueHandle_t QueueHandle_;
		static __states state_;
		static ROBO_timer::tick_t bit_micros_;
		static ROBO_timer::tick_t micros_;
		static ROBO_timer::tick_t micros_high_;
		static ROBO_timer::tick_t micros_interval_;
		static ROBO_timer::tick_t micros_preamble_;
		static uint32_t shift_;
		static gpio_num_t gpio_num_;
		static bool received_;
		static void IRAM_ATTR ISR(void* args);
	public:
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_IR_NEC(ROBO_settings& settings, const gpio_num_t gpio_num):
			ROBO_IR(settings)
		{
			gpio_num_ = gpio_num;
		}
};
