#include "PWM.h"
#include "esp.h"

namespace ROBO_ESP_PWM
{
	void set_channel(const gpio_num_t gpio_num, const ledc_channel_t ledc_channel, const ledc_timer_t ledc_timer)
	{
		ledc_channel_config_t ledc_channel_config{};
		ledc_channel_config.gpio_num = gpio_num;
		ledc_channel_config.speed_mode = LEDC_LOW_SPEED_MODE;
		ledc_channel_config.channel = ledc_channel;
		ledc_channel_config.intr_type = LEDC_INTR_DISABLE;
		ledc_channel_config.timer_sel = ledc_timer;
		ledc_channel_config.duty = ZERO_DUTY;
		ledc_channel_config.hpoint = 0;
		ROBO_ERROR_CHECK(::ledc_channel_config(&ledc_channel_config));
	}
	void set_duty(const ledc_channel_t ledc_channel, const uint32_t duty)
	{
		ROBO_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, ledc_channel, duty));
		ROBO_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, ledc_channel));
	}
	void set_frequency(const ledc_timer_t ledc_timer, const uint32_t frequency)
	{
		ROBO_ERROR_CHECK(ledc_set_freq(LEDC_LOW_SPEED_MODE, ledc_timer, frequency));
	}
	void set_timer(const ledc_timer_t ledc_timer, const uint32_t frequency)
	{
		ledc_timer_config_t ledc_timer_config{};
		ledc_timer_config.speed_mode = LEDC_LOW_SPEED_MODE;
		ledc_timer_config.duty_resolution = DUTY_RESOLUTION;
		ledc_timer_config.timer_num = ledc_timer;
		ledc_timer_config.freq_hz = frequency;
		ledc_timer_config.clk_cfg = LEDC_AUTO_CLK;
		ROBO_ERROR_CHECK(::ledc_timer_config(&ledc_timer_config));
	}
}
