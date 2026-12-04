#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include "_ROBO/GPIO.h"
#include "settings.h"

class ROOM_button
{
	private:
		static constexpr auto TAG = "ROBO_button";
		static constexpr ROBO_timer::tick_t MINIMAL_PRESSED_MILLIS = 5;
		gpio_num_t m_gpio_num{GPIO_NUM_NC};
		EventGroupHandle_t m_EventGroupHandle{};
		EventBits_t m_EventBit{};
		ROBO_timer::tick_t m_millis{};
		uint8_t m_mode{ROOM_settings::BUTTON_MODES::LOW};
		ROBO_GPIO::__level m_level{ROBO_GPIO::__level::HIGH};
	public:
		void initialize(const gpio_num_t gpio_num, const uint8_t mode, EventGroupHandle_t EventGroupHandle, EventBits_t EventBit);
		void ISR(const ROBO_timer::tick_t current_millis);
};
