#include "buttons.h"
#include <esp_check.h>
#include "_ROBO/std.h"

void IRAM_ATTR ROOM_buttons::ISR()
{
	const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
	_L1.ISR(current_millis);
	_L2.ISR(current_millis);
	_L3.ISR(current_millis);
	_L4.ISR(current_millis);
}

esp_err_t ROOM_buttons::initialize()
{
	_EventGroupHandle = xEventGroupCreate();
	ESP_RETURN_ON_FALSE(_EventGroupHandle != nullptr, ESP_FAIL, TAG, "Failed to create Event Group");
	_L1.initialize(__GPIO::L1, _settings.button_mode(ROOM_settings::__lights::VALUE_1), _EventGroupHandle, __BITS::L1);
	_L2.initialize(__GPIO::L2, _settings.button_mode(ROOM_settings::__lights::VALUE_2), _EventGroupHandle, __BITS::L2);
	_L3.initialize(__GPIO::L3, _settings.button_mode(ROOM_settings::__lights::VALUE_3), _EventGroupHandle, __BITS::L3);
	_L4.initialize(__GPIO::L4, _settings.button_mode(ROOM_settings::__lights::VALUE_4), _EventGroupHandle, __BITS::L4);
	return ESP_OK;
}

void ROOM_buttons::process_lights(const uint8_t mode, const ROBO_timer::tick_t current_millis, ROBO_timer::tick_t& lights_millis, const uint8_t light_1)
{
	const uint8_t pairs[4]
	{
		static_cast<uint8_t>(mode & 0x03),
		static_cast<uint8_t>((mode >> 2) & 0x03),
		static_cast<uint8_t>((mode >> 4) & 0x03),
		static_cast<uint8_t>((mode >> 6) & 0x03)
	};
	uint8_t pair = 0;
	if (_settings.light_state(light_1))
	{
		pair |= BIT_0;
	}
	if (_settings.light_state(light_1 + 1))
	{
		pair |= BIT_1;
	}
	const bool is_timeout = 0 == lights_millis || (current_millis - lights_millis > _settings.lights_timeout());
	lights_millis = current_millis;
	if (pair != 0 && is_timeout)
	{
		pair = 0;
	}
	else
	{
		if (0 == pair)
		{
			pair = pairs[0];
		}
		else
		{
			if (pair == pairs[0])
			{
				pair = pairs[1];
			}
			else if (pair == pairs[1])
			{
				pair = pairs[2];
			}
			else
			{
				pair = pairs[3];
			}
		}
	}
	_settings.set_light_state(light_1, (pair & BIT_0) != 0);
	_settings.set_light_state(light_1 + 1, (pair & BIT_1) != 0);
}

void ROOM_buttons::process_raw()
{
	const EventBits_t EventBits = xEventGroupClearBits(_EventGroupHandle, __BITS::L1 | __BITS::L2 | __BITS::L3 | __BITS::L4);
	const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
	if (EventBits & __BITS::L1)
	{
		const uint8_t mode = _settings.lights_12_mode();
		if (mode && _settings.light_exists(ROOM_settings::__lights::VALUE_2))
		{
			process_lights(mode, current_millis, _lights_12_millis, ROOM_settings::__lights::VALUE_1);
		}
		else
		{
			_settings.set_light_state(ROOM_settings::__lights::VALUE_1, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & __BITS::L2)
	{
		const uint8_t mode = _settings.lights_23_mode();
		if (mode && _settings.light_exists(ROOM_settings::__lights::VALUE_3))
		{
			process_lights(mode, current_millis, _lights_23_millis, ROOM_settings::__lights::VALUE_2);
		}
		else
		{
			_settings.set_light_state(ROOM_settings::__lights::VALUE_2, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & __BITS::L3)
	{
		const uint8_t mode = _settings.lights_34_mode();
		if (mode && _settings.light_exists(ROOM_settings::__lights::VALUE_4))
		{
			process_lights(mode, current_millis, _lights_34_millis, ROOM_settings::__lights::VALUE_3);
		}
		else
		{
			_settings.set_light_state(ROOM_settings::__lights::VALUE_3, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & __BITS::L4)
	{
		_settings.set_light_state(ROOM_settings::__lights::VALUE_4, ROBO_settings::TOGGLE);
	}
}

EventGroupHandle_t ROOM_buttons::_EventGroupHandle{};
ROOM_button ROOM_buttons::_L1;
ROOM_button ROOM_buttons::_L2;
ROOM_button ROOM_buttons::_L3;
ROOM_button ROOM_buttons::_L4;
ROBO_timer::tick_t ROOM_buttons::_lights_12_millis{};
ROBO_timer::tick_t ROOM_buttons::_lights_23_millis{};
ROBO_timer::tick_t ROOM_buttons::_lights_34_millis{};
