#include "beeper.h"

void ROBO_beeper::reset()
{
	ROBO_ESP_PWM::set_duty(m_ledc_channel, ROBO_ESP_PWM::ZERO_DUTY);
	m_millis = 0;
	m_repeats = 0;
	m_cycle = 0;
	m_signal = 0;
	m_pause = false;
	m_sequence = nullptr;
}

void ROBO_beeper::set_disabled(const bool disabled)
{
	std::lock_guard lock(m_mutex);
	const bool changed = m_disabled != disabled;
	m_disabled = disabled;
	if (changed && m_disabled)
	{
		reset();
	}
}

void ROBO_beeper::set_sequence(const __sequence* sequence, const int repeats)
{
	std::lock_guard lock(m_mutex);
	if (!m_disabled)
	{
		reset();
		if (sequence != nullptr && repeats > 0 && sequence->m_size > 0 && sequence->m_signals != nullptr)
		{
			m_sequence = sequence;
			m_repeats = repeats;
			m_millis = ROBO_timer::millis();
			ROBO_ESP_PWM::set_duty(m_ledc_channel, ROBO_ESP_PWM::HALF_DUTY);
		}
	}
}

esp_err_t ROBO_beeper::initialize()
{
	ROBO_GPIO::set_output(m_gpio_num);
	ROBO_ESP_PWM::set_timer(m_ledc_timer, m_frequency);
	ROBO_ESP_PWM::set_channel(m_gpio_num, m_ledc_channel, m_ledc_timer);
	return ESP_OK;
}

void ROBO_beeper::process_raw()
{
	std::lock_guard lock(m_mutex);
	if (m_sequence == nullptr)
	{
		return;
	}
	const ROBO_timer::tick_t millis = ROBO_timer::millis();
	const ROBO_timer::tick_t duration_millis = m_pause ? m_sequence->m_signals[m_signal].m_pause_millis : m_sequence->m_signals[m_signal].m_signal_millis;
	if (!ROBO_timer::exceeded(millis, m_millis, duration_millis))
	{
		return;
	}
	if (m_pause)
	{
		m_pause = false;
		++m_signal;
		if (m_signal == m_sequence->m_size)
		{
			m_signal = 0;
			++m_cycle;
			if (m_cycle == m_repeats)
			{
				reset();
			}
		}
		if (m_sequence != nullptr)
		{
			m_millis = millis;
			ROBO_ESP_PWM::set_duty(m_ledc_channel, ROBO_ESP_PWM::HALF_DUTY);
		}
	}
	else
	{
		m_pause = true;
		m_millis = millis;
		ROBO_ESP_PWM::set_duty(m_ledc_channel, ROBO_ESP_PWM::ZERO_DUTY);
	}
}
