#pragma once

#include "GPIO.h"
#include <driver/ledc.h>

namespace ROBO_ESP_PWM
{
	static constexpr auto DUTY_RESOLUTION = LEDC_TIMER_13_BIT;
	static constexpr auto ZERO_DUTY = 0;
	static constexpr auto HALF_DUTY = 1U << (static_cast<unsigned>(DUTY_RESOLUTION) - 1);
	void set_channel(const gpio_num_t gpio_num, const ledc_channel_t ledc_channel, const ledc_timer_t ledc_timer);
	void set_duty(const ledc_channel_t ledc_channel, const uint32_t duty = ZERO_DUTY);
	void set_frequency(const ledc_timer_t ledc_timer, const uint32_t frequency);
	void set_timer(const ledc_timer_t ledc_timer, const uint32_t frequency);
}
