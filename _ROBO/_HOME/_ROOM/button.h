#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include "_ROBO/GPIO.h"
#include "settings.h"

class ROOM_button
{
	private:
		static constexpr auto __TAG = "ROBO_button";
		static constexpr ROBO_timer::__type __minimal_pressed_millis = 5;
		gpio_num_t _gpio_num = {GPIO_NUM_NC};
		EventGroupHandle_t _EventGroupHandle = {};
		EventBits_t _EventBit = {};
		ROBO_timer::__type _millis = {};
		uint8_t _mode = {ROOM_settings::__button_modes::_LOW};
		ROBO_GPIO::__level _level = {ROBO_GPIO::__level::HIGH};
	public:
		void initialize(const gpio_num_t gpio_num, const uint8_t mode, EventGroupHandle_t EventGroupHandle, EventBits_t EventBit);
		void ISR(const ROBO_timer::__type current_millis);
};
