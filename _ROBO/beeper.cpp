#include "beeper.h"

void ROBO_beeper::reset()
{
	ROBO_ESP_PWM::set_duty(_ledc_channel, ROBO_ESP_PWM::__zero_duty);
	_millis = 0;
	_repeats = 0;
	_cycle = 0;
	_signal = 0;
	_pause = false;
	_sequence = nullptr;
}

void ROBO_beeper::set_disabled(const bool disabled)
{
	std::lock_guard lock(_mutex);
	bool changed = _disabled != disabled;
	_disabled = disabled;
	if (changed && _disabled)
	{
		reset();
	}
}

void ROBO_beeper::set_sequence(const __sequence* sequence, const int repeats)
{
	std::lock_guard lock(_mutex);
	if (!_disabled)
	{
		reset();
		if (sequence != nullptr && repeats > 0 && sequence->_size > 0 && sequence->_signals != nullptr)
		{
			if (sequence->_size)
			{
				_sequence = sequence;
				_repeats = repeats;
				_millis = ROBO_timer::millis();
				ROBO_ESP_PWM::set_duty(_ledc_channel, ROBO_ESP_PWM::__full_duty);
			}
		}
	}
}

esp_err_t ROBO_beeper::initialize()
{
	ROBO_GPIO::set_output(_gpio_num);
	ROBO_ESP_PWM::set_timer(_ledc_timer, _frequency);
	ROBO_ESP_PWM::set_channel(_gpio_num, _ledc_channel, _ledc_timer);
	return ESP_OK;
}

void ROBO_beeper::process_raw()
{
	std::lock_guard lock(_mutex);
	if (_sequence != nullptr)
	{
		ROBO_timer::__type millis = ROBO_timer::millis();
		ROBO_timer::__type duration_millis = _pause ? _sequence->_signals[_signal]._pause_millis : _sequence->_signals[_signal]._signal_millis;
		if (ROBO_timer::exceeded(millis, _millis, duration_millis))
		{
			if (_pause)
			{
				_pause = false;
				++_signal;
				if (_signal == _sequence->_size)
				{
					_signal = 0;
					++_cycle;
					if (_cycle == _repeats)
					{
						reset();
					}
				}
				if (_sequence != nullptr)
				{
					_millis = millis;
					ROBO_ESP_PWM::set_duty(_ledc_channel, ROBO_ESP_PWM::__full_duty);
				}
			}
			else
			{
				_pause = true;
				_millis = millis;
				ROBO_ESP_PWM::set_duty(_ledc_channel, ROBO_ESP_PWM::__zero_duty);
			}
		}
	}
}
