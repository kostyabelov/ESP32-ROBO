#include "IR_NEC.h"
#include <cstdlib>
#include <esp_timer.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "GPIO.h"
#include "timer.h"

namespace ROBO_IR_NEC
{
	static constexpr auto TAG = "ROBO_IR_NEC";
	static constexpr auto MAX_ERROR = 10;
	static constexpr auto MAX_INTERVAL = 120000;
	static constexpr auto PREAMBLE_HIGH = 9000;
	static constexpr auto PREAMBLE_LOW_PACKET = 4500;
	static constexpr auto PREAMBLE_LOW_REPEAT = 2250;
	static constexpr auto BIT_START = 560;
	static constexpr auto BIT_0 = 1120;
	static constexpr auto BIT_1 = 2250;
	static uint32_t data{};
	static uint8_t address()
	{
		return static_cast<uint8_t>(data);
	}
	static uint8_t address_inverse()
	{
		return static_cast<uint8_t>(data >> 8);
	}
	static uint8_t command()
	{
		return static_cast<uint8_t>(data >> 16);
	}
	static uint8_t command_inverse()
	{
		return static_cast<uint8_t>(data >> 24);
	}
	enum class e_states
	{
		WAITING_PREAMBLE,
		PREAMBLE,
		PREAMBLE_REPEAT,
		PACKET,
		PACKET_END
	};
	struct s_ISR_event
	{
		ROBO_timer::tick_t m_micros;
		ROBO_timer::tick_t m_pulse_width;
		bool m_level;
	};
	static constexpr auto EDGE_QUEUE_SIZE = 200;
	static QueueHandle_t edge_queue{};
	static e_states state{e_states::WAITING_PREAMBLE};
	static ROBO_timer::tick_t bit_micros{};
	static ROBO_timer::tick_t micros{};
	static ROBO_timer::tick_t micros_high{};
	static ROBO_timer::tick_t micros_interval{};
	static ROBO_timer::tick_t micros_preamble{};
	static uint32_t shift{0x1};
	static gpio_num_t receiver_gpio_num{GPIO_NUM_NC};
	static bool received{};
	static constexpr auto PACKET_QUEUE_SIZE = 5;
	static QueueHandle_t packet_queue{};

	packet_optional_t next_packet()
	{
		if (packet_queue == nullptr)
		{
			return std::nullopt;
		}
		s_packet packet;
		return xQueueReceive(packet_queue, &packet, 0) == pdTRUE ? packet_optional_t(packet) : std::nullopt;
	}

	static void queue_packet(const s_packet& packet)
	{
		if (pdPASS != xQueueSend(packet_queue, &packet, 0))
		{
			ESP_LOGW(TAG, "IR packet queue full");
		}
	}

	static void IRAM_ATTR ISR(void* args)
	{
		s_ISR_event ISR_event;
		ISR_event.m_micros = esp_timer_get_time();
		ISR_event.m_pulse_width = ISR_event.m_micros - micros;
		micros = ISR_event.m_micros;
		ISR_event.m_level = gpio_get_level(receiver_gpio_num) != 0;
		xQueueSendFromISR(edge_queue, &ISR_event, nullptr);
	}

	esp_err_t initialize(gpio_num_t gpio_num)
	{
		if (edge_queue != nullptr)
		{
			return receiver_gpio_num == gpio_num ? ESP_OK : ESP_ERR_INVALID_STATE;
		}
		if (edge_queue = xQueueCreate(EDGE_QUEUE_SIZE, sizeof(s_ISR_event)); edge_queue == nullptr)
		{
			ESP_LOGE(TAG, "Failed to create Queue");
			return ESP_FAIL;
		}
		packet_queue = xQueueCreate(PACKET_QUEUE_SIZE, sizeof(s_packet));
		if (packet_queue == nullptr)
		{
			vQueueDelete(edge_queue);
			edge_queue = nullptr;
			ESP_LOGE(TAG, "Failed to create packet queue");
			return ESP_FAIL;
		}
		receiver_gpio_num = gpio_num;
		ROBO_GPIO::set_input_pullup(receiver_gpio_num);
		ROBO_GPIO::attach_ISR_ANYEDGE(receiver_gpio_num, ISR);
		return ESP_OK;
	}

	void process()
	{
		if (edge_queue == nullptr)
		{
			return;
		}
		s_ISR_event ISR_event;
		for (int i = 0; i < EDGE_QUEUE_SIZE; ++i)
		{
			if (xQueueReceive(edge_queue, &ISR_event, 0) != pdTRUE)
			{
				break;
			}
			const auto clear = []()
			{
				data = 0;
				shift = 0x1;
				received = false;
			};
			const auto compare_pulse_width = [](const ROBO_timer::tick_t pulse_width, const ROBO_timer::tick_t reference)
			{
				return std::abs(reference - pulse_width) < reference * MAX_ERROR / 100;
			};
			if (ISR_event.m_level)
			{
				if (compare_pulse_width(ISR_event.m_pulse_width, PREAMBLE_HIGH))
				{
					micros_interval = micros_high - micros_preamble;
					micros_preamble = micros_high;
					state = e_states::PREAMBLE;
				}
				else
				{
					switch (state)
					{
						case e_states::PREAMBLE_REPEAT:
							{
								if (compare_pulse_width(ISR_event.m_pulse_width, BIT_START))
								{
									if (received)
									{
										queue_packet({true, address(), command()});
									}
								}
								else
								{
									received = false;
								}
								state = e_states::WAITING_PREAMBLE;
								break;
							}
						case e_states::PACKET_END:
							{
								if (compare_pulse_width(ISR_event.m_pulse_width, BIT_START))
								{
									received = true;
									queue_packet({false, address(), command()});
								}
								state = e_states::WAITING_PREAMBLE;
								break;
							}
						case e_states::PACKET:
							{
								if (!compare_pulse_width(ISR_event.m_pulse_width, BIT_START))
								{
									received = false;
									state = e_states::WAITING_PREAMBLE;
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
				micros_high = ISR_event.m_micros;
				switch (state)
				{
					case e_states::PREAMBLE:
						{
							if (compare_pulse_width(ISR_event.m_pulse_width, PREAMBLE_LOW_PACKET))
							{
								bit_micros = ISR_event.m_micros;
								state = e_states::PACKET;
								clear();
							}
							else if (compare_pulse_width(ISR_event.m_pulse_width, PREAMBLE_LOW_REPEAT))
							{
								state = e_states::PREAMBLE_REPEAT;
								if (micros_interval > MAX_INTERVAL)
								{
									clear();
								}
							}
							else
							{
								received = false;
								state = e_states::WAITING_PREAMBLE;
							}
							break;
						}
					case e_states::PACKET:
						{
							const ROBO_timer::tick_t bit_width = ISR_event.m_micros - bit_micros;
							bit_micros = ISR_event.m_micros;
							uint32_t bit = 0;
							if (compare_pulse_width(bit_width, BIT_0))
							{
								bit = 0;
							}
							else if (compare_pulse_width(bit_width, BIT_1))
							{
								bit = shift;
							}
							else
							{
								state = e_states::WAITING_PREAMBLE;
								break;
							}
							data |= bit;
							shift <<= 1;
							if (shift == 0x0)
							{
								if (address() == static_cast<uint8_t>(~address_inverse()) && command() == static_cast<uint8_t>(~command_inverse()))
								{
									state = e_states::PACKET_END;
								}
								else
								{
									state = e_states::WAITING_PREAMBLE;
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
}
