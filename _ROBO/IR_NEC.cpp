#include "IR_NEC.h"
#include <cstdlib>
#include <esp_timer.h>
#include <esp_check.h>

void IRAM_ATTR ROBO_IR_NEC::ISR(void* args)
{
	__ISR_event ISR_event;
	ISR_event.micros_ = esp_timer_get_time();
	ISR_event.pulse_width_ = ISR_event.micros_ - micros_;
	micros_ = ISR_event.micros_;
	ISR_event.level_ = gpio_get_level(gpio_num_) != 0;
	xQueueSendFromISR(QueueHandle_, &ISR_event, nullptr);
}

esp_err_t ROBO_IR_NEC::initialize()
{
	if (QueueHandle_ = xQueueCreate(QUEUE_SIZE, sizeof(__ISR_event)); QueueHandle_ == nullptr)
	{
		ESP_LOGE(TAG, "Failed to create Queue");
		return ESP_FAIL;
	}
	if (const esp_err_t err = ROBO_IR::initialize(); err != ESP_OK)
	{
		vQueueDelete(QueueHandle_);
		QueueHandle_ = nullptr;
		return err;
	}
	ROBO_GPIO::set_input_pullup(gpio_num_);
	ROBO_GPIO::attach_ISR_ANYEDGE(gpio_num_, ISR);
	return ESP_OK;
}

void ROBO_IR_NEC::process_raw()
{
	__ISR_event ISR_event;
	for (int i = 0; i < QUEUE_SIZE; ++i)
	{
		if (xQueueReceive(QueueHandle_, &ISR_event, 0) != pdTRUE)
		{
			break;
		}
		const auto clear = []()
		{
			data_ = 0;
			shift_ = 0x1;
			received_ = false;
		};
		const auto compare_pulse_width = [](const ROBO_timer::tick_t pulse_width, const ROBO_timer::tick_t reference)
		{
			return std::abs(reference - pulse_width) < reference * MAX_ERROR / 100;
		};
		if (ISR_event.level_)
		{
			if (compare_pulse_width(ISR_event.pulse_width_, PREAMBLE_HIGH))
			{
				micros_interval_ = micros_high_ - micros_preamble_;
				micros_preamble_ = micros_high_;
				state_ = __states::PREAMBLE;
			}
			else
			{
				switch (state_)
				{
					case __states::PREAMBLE_REPEAT:
						{
							if (compare_pulse_width(ISR_event.pulse_width_, BIT_START))
							{
								if (received_)
								{
									queue_packet({true, address(), command()});
								}
							}
							else
							{
								received_ = false;
							}
							state_ = __states::WAITING_PREAMBLE;
							break;
						}
					case __states::PACKET_END:
						{
							if (compare_pulse_width(ISR_event.pulse_width_, BIT_START))
							{
								received_ = true;
								queue_packet({false, address(), command()});
							}
							state_ = __states::WAITING_PREAMBLE;
							break;
						}
					case __states::PACKET:
						{
							if (!compare_pulse_width(ISR_event.pulse_width_, BIT_START))
							{
								received_ = false;
								state_ = __states::WAITING_PREAMBLE;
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
			micros_high_ = ISR_event.micros_;
			switch (state_)
			{
				case __states::PREAMBLE:
					{
						if (compare_pulse_width(ISR_event.pulse_width_, PREAMBLE_LOW_PACKET))
						{
							bit_micros_ = ISR_event.micros_;
							state_ = __states::PACKET;
							clear();
						}
						else if (compare_pulse_width(ISR_event.pulse_width_, PREAMBLE_LOW_REPEAT))
						{
							state_ = __states::PREAMBLE_REPEAT;
							if (micros_interval_ > MAX_INTERVAL)
							{
								clear();
							}
						}
						else
						{
							received_ = false;
							state_ = __states::WAITING_PREAMBLE;
						}
						break;
					}
				case __states::PACKET:
					{
						const ROBO_timer::tick_t bit_width = ISR_event.micros_ - bit_micros_;
						bit_micros_ = ISR_event.micros_;
						uint32_t bit = 0;
						if (compare_pulse_width(bit_width, BIT_0))
						{
							bit = 0;
						}
						else if (compare_pulse_width(bit_width, BIT_1))
						{
							bit = shift_;
						}
						else
						{
							state_ = __states::WAITING_PREAMBLE;
							break;
						}
						data_ |= bit;
						shift_ <<= 1;
						if (shift_ == 0x0)
						{
							if (address() == static_cast<uint8_t>(~address_inverse()) && command() == static_cast<uint8_t>(~command_inverse()))
							{
								state_ = __states::PACKET_END;
							}
							else
							{
								state_ = __states::WAITING_PREAMBLE;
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

uint32_t ROBO_IR_NEC::data_{};
QueueHandle_t ROBO_IR_NEC::QueueHandle_{};
ROBO_IR_NEC::__states ROBO_IR_NEC::state_{__states::WAITING_PREAMBLE};
ROBO_timer::tick_t ROBO_IR_NEC::bit_micros_{};
ROBO_timer::tick_t ROBO_IR_NEC::micros_{};
ROBO_timer::tick_t ROBO_IR_NEC::micros_high_{};
ROBO_timer::tick_t ROBO_IR_NEC::micros_interval_{};
ROBO_timer::tick_t ROBO_IR_NEC::micros_preamble_{};
uint32_t ROBO_IR_NEC::shift_{0x1};
gpio_num_t ROBO_IR_NEC::gpio_num_{GPIO_NUM_NC};
bool ROBO_IR_NEC::received_{};
