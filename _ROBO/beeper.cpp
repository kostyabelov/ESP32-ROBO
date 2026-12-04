#include "beeper.h"

void ROBO_beeper::reset()
{
	ROBO_ESP_PWM::set_duty(ledc_channel_, ROBO_ESP_PWM::ZERO_DUTY);
	millis_ = 0;
	repeats_ = 0;
	cycle_ = 0;
	signal_ = 0;
	pause_ = false;
	sequence_ = nullptr;
}

void ROBO_beeper::set_disabled(const bool disabled)
{
	std::lock_guard lock(mutex_);
	const bool changed = disabled_ != disabled;
	disabled_ = disabled;
	if (changed && disabled_)
	{
		reset();
	}
}

void ROBO_beeper::set_sequence(const __sequence* sequence, const int repeats)
{
	std::lock_guard lock(mutex_);
	if (!disabled_)
	{
		reset();
		if (sequence != nullptr && repeats > 0 && sequence->size_ > 0 && sequence->signals_ != nullptr)
		{
			sequence_ = sequence;
			repeats_ = repeats;
			millis_ = ROBO_timer::millis();
			ROBO_ESP_PWM::set_duty(ledc_channel_, ROBO_ESP_PWM::HALF_DUTY);
		}
	}
}

esp_err_t ROBO_beeper::initialize()
{
	ROBO_GPIO::set_output(gpio_num_);
	ROBO_ESP_PWM::set_timer(ledc_timer_, frequency_);
	ROBO_ESP_PWM::set_channel(gpio_num_, ledc_channel_, ledc_timer_);
	return ESP_OK;
}

void ROBO_beeper::process_raw()
{
	std::lock_guard lock(mutex_);
	if (sequence_ == nullptr)
	{
		return;
	}
	const ROBO_timer::tick_t millis = ROBO_timer::millis();
	const ROBO_timer::tick_t duration_millis = pause_ ? sequence_->signals_[signal_].pause_millis_ : sequence_->signals_[signal_].signal_millis_;
	if (!ROBO_timer::exceeded(millis, millis_, duration_millis))
	{
		return;
	}
	if (pause_)
	{
		pause_ = false;
		++signal_;
		if (signal_ == sequence_->size_)
		{
			signal_ = 0;
			++cycle_;
			if (cycle_ == repeats_)
			{
				reset();
			}
		}
		if (sequence_ != nullptr)
		{
			millis_ = millis;
			ROBO_ESP_PWM::set_duty(ledc_channel_, ROBO_ESP_PWM::HALF_DUTY);
		}
	}
	else
	{
		pause_ = true;
		millis_ = millis;
		ROBO_ESP_PWM::set_duty(ledc_channel_, ROBO_ESP_PWM::ZERO_DUTY);
	}
}
