#pragma once

#include "GPIO.h"
#include <driver/ledc.h>

namespace ROBO_ESP_PWM
{
	static constexpr auto __duty_resolution = LEDC_TIMER_13_BIT;
	static constexpr auto __zero_duty = 0;
	static constexpr auto __half_duty = 1U << (static_cast<unsigned>(__duty_resolution) - 1);
	void set_channel(const gpio_num_t gpio_num, const ledc_channel_t ledc_channel, const ledc_timer_t ledc_timer);
	void set_duty(const ledc_channel_t ledc_channel, const uint32_t duty = __zero_duty);
	void set_frequency(const ledc_timer_t ledc_timer, const uint32_t frequency);
	void set_timer(const ledc_timer_t ledc_timer, const uint32_t frequency);
}
