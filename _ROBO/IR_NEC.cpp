#include "IR_NEC.h"
#include <cstdlib>
#include <esp_timer.h>
#include <esp_check.h>

void IRAM_ATTR ROBO_IR_NEC::ISR(void* args)
{
	__ISR_event ISR_event;
	ISR_event.m_micros = esp_timer_get_time();
	ISR_event.m_pulse_width = ISR_event.m_micros - m_micros;
	m_micros = ISR_event.m_micros;
	ISR_event.m_level = gpio_get_level(m_gpio_num) != 0;
	xQueueSendFromISR(m_QueueHandle, &ISR_event, nullptr);
}

esp_err_t ROBO_IR_NEC::initialize()
{
	if (m_QueueHandle = xQueueCreate(QUEUE_SIZE, sizeof(__ISR_event)); m_QueueHandle == nullptr)
	{
		ESP_LOGE(TAG, "Failed to create Queue");
		return ESP_FAIL;
	}
	if (const esp_err_t err = ROBO_IR::initialize(); err != ESP_OK)
	{
		vQueueDelete(m_QueueHandle);
		m_QueueHandle = nullptr;
		return err;
	}
	ROBO_GPIO::set_input_pullup(m_gpio_num);
	ROBO_GPIO::attach_ISR_ANYEDGE(m_gpio_num, ISR);
	return ESP_OK;
}

void ROBO_IR_NEC::process_raw()
{
	__ISR_event ISR_event;
	for (int i = 0; i < QUEUE_SIZE; ++i)
	{
		if (xQueueReceive(m_QueueHandle, &ISR_event, 0) != pdTRUE)
		{
			break;
		}
		const auto clear = []()
		{
			m_data = 0;
			m_shift = 0x1;
			m_received = false;
		};
		const auto compare_pulse_width = [](const ROBO_timer::tick_t pulse_width, const ROBO_timer::tick_t reference)
		{
			return std::abs(reference - pulse_width) < reference * MAX_ERROR / 100;
		};
		if (ISR_event.m_level)
		{
			if (compare_pulse_width(ISR_event.m_pulse_width, PREAMBLE_HIGH))
			{
				m_micros_interval = m_micros_high - m_micros_preamble;
				m_micros_preamble = m_micros_high;
				m_state = __states::PREAMBLE;
			}
			else
			{
				switch (m_state)
				{
					case __states::PREAMBLE_REPEAT:
						{
							if (compare_pulse_width(ISR_event.m_pulse_width, BIT_START))
							{
								if (m_received)
								{
									queue_packet({true, address(), command()});
								}
							}
							else
							{
								m_received = false;
							}
							m_state = __states::WAITING_PREAMBLE;
							break;
						}
					case __states::PACKET_END:
						{
							if (compare_pulse_width(ISR_event.m_pulse_width, BIT_START))
							{
								m_received = true;
								queue_packet({false, address(), command()});
							}
							m_state = __states::WAITING_PREAMBLE;
							break;
						}
					case __states::PACKET:
						{
							if (!compare_pulse_width(ISR_event.m_pulse_width, BIT_START))
							{
								m_received = false;
								m_state = __states::WAITING_PREAMBLE;
							}
							break;
						}
					default:
						{
							break;
						}
				}
			}
		}
		else
		{
			m_micros_high = ISR_event.m_micros;
			switch (m_state)
			{
				case __states::PREAMBLE:
					{
						if (compare_pulse_width(ISR_event.m_pulse_width, PREAMBLE_LOW_PACKET))
						{
							m_bit_micros = ISR_event.m_micros;
							m_state = __states::PACKET;
							clear();
						}
						else if (compare_pulse_width(ISR_event.m_pulse_width, PREAMBLE_LOW_REPEAT))
						{
							m_state = __states::PREAMBLE_REPEAT;
							if (m_micros_interval > MAX_INTERVAL)
							{
								clear();
							}
						}
						else
						{
							m_received = false;
							m_state = __states::WAITING_PREAMBLE;
						}
						break;
					}
				case __states::PACKET:
					{
						const ROBO_timer::tick_t bit_width = ISR_event.m_micros - m_bit_micros;
						m_bit_micros = ISR_event.m_micros;
						uint32_t bit = 0;
						if (compare_pulse_width(bit_width, BIT_0))
						{
							bit = 0;
						}
						else if (compare_pulse_width(bit_width, BIT_1))
						{
							bit = m_shift;
						}
						else
						{
							m_state = __states::WAITING_PREAMBLE;
							break;
						}
						m_data |= bit;
						m_shift <<= 1;
						if (m_shift == 0x0)
						{
							if (address() == static_cast<uint8_t>(~address_inverse()) && command() == static_cast<uint8_t>(~command_inverse()))
							{
								m_state = __states::PACKET_END;
							}
							else
							{
								m_state = __states::WAITING_PREAMBLE;
							}
						}
						break;
					}
				default:
					{
						break;
					}
			}
		}
	}
}

uint32_t ROBO_IR_NEC::m_data{};
QueueHandle_t ROBO_IR_NEC::m_QueueHandle{};
ROBO_IR_NEC::__states ROBO_IR_NEC::m_state{__states::WAITING_PREAMBLE};
ROBO_timer::tick_t ROBO_IR_NEC::m_bit_micros{};
ROBO_timer::tick_t ROBO_IR_NEC::m_micros{};
ROBO_timer::tick_t ROBO_IR_NEC::m_micros_high{};
ROBO_timer::tick_t ROBO_IR_NEC::m_micros_interval{};
ROBO_timer::tick_t ROBO_IR_NEC::m_micros_preamble{};
uint32_t ROBO_IR_NEC::m_shift{0x1};
gpio_num_t ROBO_IR_NEC::m_gpio_num{GPIO_NUM_NC};
bool ROBO_IR_NEC::m_received{};
