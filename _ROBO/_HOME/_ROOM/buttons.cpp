#include "buttons.h"
#include <esp_check.h>
#include "_ROBO/std.h"

void IRAM_ATTR ROOM_buttons::ISR()
{
	const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
	L1_.ISR(current_millis);
	L2_.ISR(current_millis);
	L3_.ISR(current_millis);
	L4_.ISR(current_millis);
}

esp_err_t ROOM_buttons::initialize()
{
	EventGroupHandle_ = xEventGroupCreate();
	ESP_RETURN_ON_FALSE(EventGroupHandle_ != nullptr, ESP_FAIL, TAG, "Failed to create Event Group");
	L1_.initialize(GPIO::L1, settings_.button_mode(ROOM_settings::LIGHTS::VALUE_1), EventGroupHandle_, BITS::L1);
	L2_.initialize(GPIO::L2, settings_.button_mode(ROOM_settings::LIGHTS::VALUE_2), EventGroupHandle_, BITS::L2);
	L3_.initialize(GPIO::L3, settings_.button_mode(ROOM_settings::LIGHTS::VALUE_3), EventGroupHandle_, BITS::L3);
	L4_.initialize(GPIO::L4, settings_.button_mode(ROOM_settings::LIGHTS::VALUE_4), EventGroupHandle_, BITS::L4);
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
	if (settings_.light_state(light_1))
	{
		pair |= BIT_0;
	}
	if (settings_.light_state(light_1 + 1))
	{
		pair |= BIT_1;
	}
	const bool is_timeout = 0 == lights_millis || (current_millis - lights_millis > settings_.lights_timeout());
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
	settings_.set_light_state(light_1, (pair & BIT_0) != 0);
	settings_.set_light_state(light_1 + 1, (pair & BIT_1) != 0);
}

void ROOM_buttons::process_raw()
{
	const EventBits_t EventBits = xEventGroupClearBits(EventGroupHandle_, BITS::L1 | BITS::L2 | BITS::L3 | BITS::L4);
	const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
	if (EventBits & BITS::L1)
	{
		const uint8_t mode = settings_.lights_12_mode();
		if (mode && settings_.light_exists(ROOM_settings::LIGHTS::VALUE_2))
		{
			process_lights(mode, current_millis, lights_12_millis_, ROOM_settings::LIGHTS::VALUE_1);
		}
		else
		{
			settings_.set_light_state(ROOM_settings::LIGHTS::VALUE_1, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & BITS::L2)
	{
		const uint8_t mode = settings_.lights_23_mode();
		if (mode && settings_.light_exists(ROOM_settings::LIGHTS::VALUE_3))
		{
			process_lights(mode, current_millis, lights_23_millis_, ROOM_settings::LIGHTS::VALUE_2);
		}
		else
		{
			settings_.set_light_state(ROOM_settings::LIGHTS::VALUE_2, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & BITS::L3)
	{
		const uint8_t mode = settings_.lights_34_mode();
		if (mode && settings_.light_exists(ROOM_settings::LIGHTS::VALUE_4))
		{
			process_lights(mode, current_millis, lights_34_millis_, ROOM_settings::LIGHTS::VALUE_3);
		}
		else
		{
			settings_.set_light_state(ROOM_settings::LIGHTS::VALUE_3, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & BITS::L4)
	{
		settings_.set_light_state(ROOM_settings::LIGHTS::VALUE_4, ROBO_settings::TOGGLE);
	}
}

EventGroupHandle_t ROOM_buttons::EventGroupHandle_{};
ROOM_button ROOM_buttons::L1_;
ROOM_button ROOM_buttons::L2_;
ROOM_button ROOM_buttons::L3_;
ROOM_button ROOM_buttons::L4_;
ROBO_timer::tick_t ROOM_buttons::lights_12_millis_{};
ROBO_timer::tick_t ROOM_buttons::lights_23_millis_{};
ROBO_timer::tick_t ROOM_buttons::lights_34_millis_{};
