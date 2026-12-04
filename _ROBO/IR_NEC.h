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
		static uint32_t m_data;
		static uint8_t address()
		{
			return static_cast<uint8_t>(m_data);
		}
		static uint8_t address_inverse()
		{
			return static_cast<uint8_t>(m_data >> 8);
		}
		static uint8_t command()
		{
			return static_cast<uint8_t>(m_data >> 16);
		}
		static uint8_t command_inverse()
		{
			return static_cast<uint8_t>(m_data >> 24);
		}
		enum class e_states
		{
			WAITING_PREAMBLE,
			PREAMBLE,
			PREAMBLE_REPEAT,
			PACKET,
			PACKET_END
		};
		struct __ISR_event
		{
			ROBO_timer::tick_t m_micros;
			ROBO_timer::tick_t m_pulse_width;
			bool m_level;
		};
		static constexpr auto QUEUE_SIZE = 200;
		static QueueHandle_t m_QueueHandle;
		static e_states m_state;
		static ROBO_timer::tick_t m_bit_micros;
		static ROBO_timer::tick_t m_micros;
		static ROBO_timer::tick_t m_micros_high;
		static ROBO_timer::tick_t m_micros_interval;
		static ROBO_timer::tick_t m_micros_preamble;
		static uint32_t m_shift;
		static gpio_num_t m_gpio_num;
		static bool m_received;
		static void IRAM_ATTR ISR(void* args);
	public:
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_IR_NEC(ROBO_settings& settings, const gpio_num_t gpio_num):
			ROBO_IR(settings)
		{
			m_gpio_num = gpio_num;
		}
};
