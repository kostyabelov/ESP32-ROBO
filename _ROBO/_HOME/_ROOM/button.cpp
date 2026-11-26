#include "button.h"

void ROOM_button::initialize(const gpio_num_t gpio_num, const uint8_t mode, EventGroupHandle_t EventGroupHandle, EventBits_t EventBit)
{
	_gpio_num = gpio_num;
	_mode = mode;
	_EventGroupHandle = EventGroupHandle;
	_EventBit = EventBit;
	ROBO_GPIO::set_input(_gpio_num);
	_level = ROBO_GPIO::get_level(_gpio_num);
}

void IRAM_ATTR ROOM_button::ISR(const ROBO_timer::__type current_millis)
{
	ROBO_GPIO::__level level = gpio_get_level(_gpio_num) == 0 ? ROBO_GPIO::__level::LOW : ROBO_GPIO::__level::HIGH;
	if (level != _level)
	{
		if (0 == _millis)
		{
			_millis = current_millis;
		}
		else
		{
			if (current_millis - _millis >= __minimal_pressed_millis)
			{
				_level = level;
				_millis = 0;
				auto set_event_bit = [*this]()
				{
					xEventGroupSetBitsFromISR(_EventGroupHandle, _EventBit, nullptr);
				};
				switch (_mode)
				{
					case ROOM_settings::__button_modes::LOW:
						{
							if (ROBO_GPIO::__level::LOW == _level)
							{
								set_event_bit();
							}
							break;
						}
					case ROOM_settings::__button_modes::HIGH:
						{
							if (ROBO_GPIO::__level::HIGH == _level)
							{
								set_event_bit();
							}
							break;
						}
					case ROOM_settings::__button_modes::CHANGE:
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
		_millis = 0;
	}
}
