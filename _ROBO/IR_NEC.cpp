#include "IR_NEC.h"
#include <cstdlib>
#include <esp_timer.h>
#include <esp_check.h>

void IRAM_ATTR ROBO_IR_NEC::ISR(void* args)
{
	__ISR_event ISR_event;
	ISR_event._micros = esp_timer_get_time();
	ISR_event._pulse_width = ISR_event._micros - _micros;
	_micros = ISR_event._micros;
	ISR_event._level = gpio_get_level(_gpio_num) != 0;
	xQueueSendFromISR(_QueueHandle, &ISR_event, nullptr);
}

esp_err_t ROBO_IR_NEC::initialize()
{
	if (_QueueHandle = xQueueCreate(__queue_size, sizeof(__ISR_event)); _QueueHandle == nullptr)
	{
		ESP_LOGE(__TAG, "Failed to create Queue");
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
	__ISR_event ISR_event;
	for (int i = 0; i < __queue_size; ++i)
	{
		if (xQueueReceive(_QueueHandle, &ISR_event, 0) != pdTRUE)
		{
			break;
		}
		const auto clear = []()
		{
			_data._32 = 0;
			_shift = 0x1;
			_received = false;
		};
		const auto compare_pulse_width = [](const ROBO_timer::__type pulse_width, const ROBO_timer::__type reference)
		{
			return std::abs(reference - pulse_width) < reference * __max_error / 100;
		};
		if (ISR_event._level)
		{
			if (compare_pulse_width(ISR_event._pulse_width, __preamble_high))
			{
				_micros_interval = _micros_high - _micros_preamble;
				_micros_preamble = _micros_high;
				_state = __states::preamble;
			}
			else
			{
				switch (_state)
				{
					case __states::preamble_repeat:
						{
							if (compare_pulse_width(ISR_event._pulse_width, __bit_start))
							{
								if (_received)
								{
									queue_packet({true, _data._4x8._address, _data._4x8._command});
								}
							}
							else
							{
								_received = false;
							}
							_state = __states::waiting_preamble;
							break;
						}
					case __states::packet_end:
						{
							if (compare_pulse_width(ISR_event._pulse_width, __bit_start))
							{
								_received = true;
								queue_packet({false, _data._4x8._address, _data._4x8._command});
							}
							_state = __states::waiting_preamble;
							break;
						}
					case __states::packet:
						{
							if (!compare_pulse_width(ISR_event._pulse_width, __bit_start))
							{
								_received = false;
								_state = __states::waiting_preamble;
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
				case __states::preamble:
					{
						if (compare_pulse_width(ISR_event._pulse_width, __preamble_low_packet))
						{
							_bit_micros = ISR_event._micros;
							_state = __states::packet;
							clear();
						}
						else if (compare_pulse_width(ISR_event._pulse_width, __preamble_low_repeat))
						{
							_state = __states::preamble_repeat;
							if (_micros_interval > __max_interval)
							{
								clear();
							}
						}
						else
						{
							_received = false;
							_state = __states::waiting_preamble;
						}
						break;
					}
				case __states::packet:
					{
						const ROBO_timer::__type bit_width = ISR_event._micros - _bit_micros;
						_bit_micros = ISR_event._micros;
						uint32_t bit = 0;
						if (compare_pulse_width(bit_width, __bit_0))
						{
							bit = 0;
						}
						else if (compare_pulse_width(bit_width, __bit_1))
						{
							bit = _shift;
						}
						else
						{
							_state = __states::waiting_preamble;
							break;
						}
						_data._32 |= bit;
						_shift <<= 1;
						if (_shift == 0x0)
						{
							if (_data._4x8._address == static_cast<uint8_t>(~_data._4x8._address_inverse) && _data._4x8._command == static_cast<uint8_t>(~_data._4x8._command_inverse))
							{
								_state = __states::packet_end;
							}
							else
							{
								_state = __states::waiting_preamble;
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

ROBO_IR_NEC::__data ROBO_IR_NEC::_data{};
QueueHandle_t ROBO_IR_NEC::_QueueHandle{};
ROBO_IR_NEC::__states ROBO_IR_NEC::_state{__states::waiting_preamble};
ROBO_timer::__type ROBO_IR_NEC::_bit_micros{};
ROBO_timer::__type ROBO_IR_NEC::_micros{};
ROBO_timer::__type ROBO_IR_NEC::_micros_high{};
ROBO_timer::__type ROBO_IR_NEC::_micros_interval{};
ROBO_timer::__type ROBO_IR_NEC::_micros_preamble{};
uint32_t ROBO_IR_NEC::_shift{0x1};
gpio_num_t ROBO_IR_NEC::_gpio_num{GPIO_NUM_NC};
bool ROBO_IR_NEC::_received{};
