#include "IR_NEC.h"
#include <cstdlib>
#include <esp_timer.h>
#include <esp_check.h>

void IRAM_ATTR ROBO_IR_NEC::ISR(void* args)
{
	isr_event_t ISR_event;
	ISR_event._micros = esp_timer_get_time();
	ISR_event._pulse_width = ISR_event._micros - _micros;
	_micros = ISR_event._micros;
	ISR_event._level = gpio_get_level(_gpio_num) != 0;
	xQueueSendFromISR(_QueueHandle, &ISR_event, nullptr);
}

esp_err_t ROBO_IR_NEC::initialize()
{
	if (_QueueHandle = xQueueCreate(QUEUE_SIZE, sizeof(isr_event_t)); _QueueHandle == nullptr)
	{
		ESP_LOGE(TAG, "Failed to create Queue");
		return ESP_FAIL;
	}
	if (const esp_err_t err = ROBO_IR::initialize(); err != ESP_OK)
	{
		vQueueDelete(_QueueHandle);
		_QueueHandle = nullptr;
		return err;
	}
	ROBO_GPIO::set_input_pullup(_gpio_num);
	ROBO_GPIO::attach_ISR_ANYEDGE(_gpio_num, ISR);
	return ESP_OK;
}

void ROBO_IR_NEC::process_raw()
{
	isr_event_t ISR_event;
	for (int i = 0; i < QUEUE_SIZE; ++i)
	{
		if (xQueueReceive(_QueueHandle, &ISR_event, 0) != pdTRUE)
		{
			break;
		}
		const auto clear = []()
		{
			_data = 0;
			_shift = 0x1;
			_received = false;
		};
		const auto compare_pulse_width = [](const ROBO_timer::tick_t pulse_width, const ROBO_timer::tick_t reference)
		{
			return std::abs(reference - pulse_width) < reference * MAX_ERROR / 100;
		};
		if (ISR_event._level)
		{
			if (compare_pulse_width(ISR_event._pulse_width, PREAMBLE_HIGH))
			{
				_micros_interval = _micros_high - _micros_preamble;
				_micros_preamble = _micros_high;
				_state = __states::PREAMBLE;
			}
			else
			{
				switch (_state)
				{
					case __states::PREAMBLE_REPEAT:
						{
							if (compare_pulse_width(ISR_event._pulse_width, BIT_START))
							{
								if (_received)
								{
									queue_packet({true, address(), command()});
								}
							}
							else
							{
								_received = false;
							}
							_state = __states::WAITING_PREAMBLE;
							break;
						}
					case __states::PACKET_END:
						{
							if (compare_pulse_width(ISR_event._pulse_width, BIT_START))
							{
								_received = true;
								queue_packet({false, address(), command()});
							}
							_state = __states::WAITING_PREAMBLE;
							break;
						}
					case __states::PACKET:
						{
							if (!compare_pulse_width(ISR_event._pulse_width, BIT_START))
							{
								_received = false;
								_state = __states::WAITING_PREAMBLE;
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
			_micros_high = ISR_event._micros;
			switch (_state)
			{
				case __states::PREAMBLE:
					{
						if (compare_pulse_width(ISR_event._pulse_width, PREAMBLE_LOW_PACKET))
						{
							_bit_micros = ISR_event._micros;
							_state = __states::PACKET;
							clear();
						}
						else if (compare_pulse_width(ISR_event._pulse_width, PREAMBLE_LOW_REPEAT))
						{
							_state = __states::PREAMBLE_REPEAT;
							if (_micros_interval > MAX_INTERVAL)
							{
								clear();
							}
						}
						else
						{
							_received = false;
							_state = __states::WAITING_PREAMBLE;
						}
						break;
					}
				case __states::PACKET:
					{
						const ROBO_timer::tick_t bit_width = ISR_event._micros - _bit_micros;
						_bit_micros = ISR_event._micros;
						uint32_t bit = 0;
						if (compare_pulse_width(bit_width, BIT_0))
						{
							bit = 0;
						}
						else if (compare_pulse_width(bit_width, BIT_1))
						{
							bit = _shift;
						}
						else
						{
							_state = __states::WAITING_PREAMBLE;
							break;
						}
						_data |= bit;
						_shift <<= 1;
						if (_shift == 0x0)
						{
							if (address() == static_cast<uint8_t>(~address_inverse()) && command() == static_cast<uint8_t>(~command_inverse()))
							{
								_state = __states::PACKET_END;
							}
							else
							{
								_state = __states::WAITING_PREAMBLE;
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

uint32_t ROBO_IR_NEC::_data{};
QueueHandle_t ROBO_IR_NEC::_QueueHandle{};
ROBO_IR_NEC::__states ROBO_IR_NEC::_state{__states::WAITING_PREAMBLE};
ROBO_timer::tick_t ROBO_IR_NEC::_bit_micros{};
ROBO_timer::tick_t ROBO_IR_NEC::_micros{};
ROBO_timer::tick_t ROBO_IR_NEC::_micros_high{};
ROBO_timer::tick_t ROBO_IR_NEC::_micros_interval{};
ROBO_timer::tick_t ROBO_IR_NEC::_micros_preamble{};
uint32_t ROBO_IR_NEC::_shift{0x1};
gpio_num_t ROBO_IR_NEC::_gpio_num{GPIO_NUM_NC};
bool ROBO_IR_NEC::_received{};
