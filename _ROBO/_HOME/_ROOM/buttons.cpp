#include "buttons.h"
#include <esp_check.h>
#include "_ROBO/std.h"

void IRAM_ATTR ROOM_buttons::ISR()
{
	const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
	m_L1.ISR(current_millis);
	m_L2.ISR(current_millis);
	m_L3.ISR(current_millis);
	m_L4.ISR(current_millis);
}

esp_err_t ROOM_buttons::initialize()
{
	m_EventGroupHandle = xEventGroupCreate();
	ESP_RETURN_ON_FALSE(m_EventGroupHandle != nullptr, ESP_FAIL, TAG, "Failed to create Event Group");
	m_L1.initialize(GPIO::L1, m_settings.button_mode(ROOM_settings::LIGHTS::VALUE_1), m_EventGroupHandle, BITS::L1);
	m_L2.initialize(GPIO::L2, m_settings.button_mode(ROOM_settings::LIGHTS::VALUE_2), m_EventGroupHandle, BITS::L2);
	m_L3.initialize(GPIO::L3, m_settings.button_mode(ROOM_settings::LIGHTS::VALUE_3), m_EventGroupHandle, BITS::L3);
	m_L4.initialize(GPIO::L4, m_settings.button_mode(ROOM_settings::LIGHTS::VALUE_4), m_EventGroupHandle, BITS::L4);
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
	if (m_settings.light_state(light_1))
	{
		pair |= BIT_0;
	}
	if (m_settings.light_state(light_1 + 1))
	{
		pair |= BIT_1;
	}
	const bool is_timeout = 0 == lights_millis || (current_millis - lights_millis > m_settings.lights_timeout());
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
	m_settings.set_light_state(light_1, (pair & BIT_0) != 0);
	m_settings.set_light_state(light_1 + 1, (pair & BIT_1) != 0);
}

void ROOM_buttons::process_raw()
{
	const EventBits_t EventBits = xEventGroupClearBits(m_EventGroupHandle, BITS::L1 | BITS::L2 | BITS::L3 | BITS::L4);
	const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
	if (EventBits & BITS::L1)
	{
		const uint8_t mode = m_settings.lights_12_mode();
		if (mode && m_settings.light_exists(ROOM_settings::LIGHTS::VALUE_2))
		{
			process_lights(mode, current_millis, m_lights_12_millis, ROOM_settings::LIGHTS::VALUE_1);
		}
		else
		{
			m_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_1, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & BITS::L2)
	{
		const uint8_t mode = m_settings.lights_23_mode();
		if (mode && m_settings.light_exists(ROOM_settings::LIGHTS::VALUE_3))
		{
			process_lights(mode, current_millis, m_lights_23_millis, ROOM_settings::LIGHTS::VALUE_2);
		}
		else
		{
			m_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_2, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & BITS::L3)
	{
		const uint8_t mode = m_settings.lights_34_mode();
		if (mode && m_settings.light_exists(ROOM_settings::LIGHTS::VALUE_4))
		{
			process_lights(mode, current_millis, m_lights_34_millis, ROOM_settings::LIGHTS::VALUE_3);
		}
		else
		{
			m_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_3, ROBO_settings::TOGGLE);
		}
	}
	if (EventBits & BITS::L4)
	{
		m_settings.set_light_state(ROOM_settings::LIGHTS::VALUE_4, ROBO_settings::TOGGLE);
	}
}

EventGroupHandle_t ROOM_buttons::m_EventGroupHandle{};
ROOM_button ROOM_buttons::m_L1;
ROOM_button ROOM_buttons::m_L2;
ROOM_button ROOM_buttons::m_L3;
ROOM_button ROOM_buttons::m_L4;
ROBO_timer::tick_t ROOM_buttons::m_lights_12_millis{};
ROBO_timer::tick_t ROOM_buttons::m_lights_23_millis{};
ROBO_timer::tick_t ROOM_buttons::m_lights_34_millis{};
