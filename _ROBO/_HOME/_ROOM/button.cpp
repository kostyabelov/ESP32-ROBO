#include "button.h"

void ROOM_button::initialize(const gpio_num_t gpio_num, const uint8_t mode, EventGroupHandle_t EventGroupHandle, EventBits_t EventBit)
{
	m_gpio_num = gpio_num;
	m_mode = mode;
	m_EventGroupHandle = EventGroupHandle;
	m_EventBit = EventBit;
	ROBO_GPIO::set_input(m_gpio_num);
	m_level = ROBO_GPIO::get_level(m_gpio_num);
}

void IRAM_ATTR ROOM_button::ISR(const ROBO_timer::tick_t current_millis)
{
	ROBO_GPIO::e_level level = gpio_get_level(m_gpio_num) == 0 ? ROBO_GPIO::e_level::LOW : ROBO_GPIO::e_level::HIGH;
	if (level != m_level)
	{
		if (0 == m_millis)
		{
			m_millis = current_millis;
		}
		else
		{
			if (current_millis - m_millis >= MINIMAL_PRESSED_MILLIS)
			{
				m_level = level;
				m_millis = 0;
				auto set_event_bit = [this]()
				{
					xEventGroupSetBitsFromISR(m_EventGroupHandle, m_EventBit, nullptr);
				};
				switch (m_mode)
				{
					case ROOM_settings::BUTTON_MODES::LOW:
						{
							if (ROBO_GPIO::e_level::LOW == m_level)
							{
								set_event_bit();
							}
							break;
						}
					case ROOM_settings::BUTTON_MODES::HIGH:
						{
							if (ROBO_GPIO::e_level::HIGH == m_level)
							{
								set_event_bit();
							}
							break;
						}
					case ROOM_settings::BUTTON_MODES::CHANGE:
						{
							set_event_bit();
							break;
						}
				}
			}
		}
	}
	else
	{
		m_millis = 0;
	}
}
