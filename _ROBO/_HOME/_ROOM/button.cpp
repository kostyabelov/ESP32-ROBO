#include "button.h"

void ROOM_button::initialize(const gpio_num_t gpio_num, const uint8_t mode, EventGroupHandle_t EventGroupHandle, EventBits_t EventBit)
{
	gpio_num_ = gpio_num;
	mode_ = mode;
	EventGroupHandle_ = EventGroupHandle;
	EventBit_ = EventBit;
	ROBO_GPIO::set_input(gpio_num_);
	level_ = ROBO_GPIO::get_level(gpio_num_);
}

void IRAM_ATTR ROOM_button::ISR(const ROBO_timer::tick_t current_millis)
{
	ROBO_GPIO::__level level = gpio_get_level(gpio_num_) == 0 ? ROBO_GPIO::__level::LOW : ROBO_GPIO::__level::HIGH;
	if (level != level_)
	{
		if (0 == millis_)
		{
			millis_ = current_millis;
		}
		else
		{
			if (current_millis - millis_ >= MINIMAL_PRESSED_MILLIS)
			{
				level_ = level;
				millis_ = 0;
				auto set_event_bit = [this]()
				{
					xEventGroupSetBitsFromISR(EventGroupHandle_, EventBit_, nullptr);
				};
				switch (mode_)
				{
					case ROOM_settings::BUTTON_MODES::LOW:
						{
							if (ROBO_GPIO::__level::LOW == level_)
							{
								set_event_bit();
							}
							break;
						}
					case ROOM_settings::BUTTON_MODES::HIGH:
						{
							if (ROBO_GPIO::__level::HIGH == level_)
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
		millis_ = 0;
	}
}
