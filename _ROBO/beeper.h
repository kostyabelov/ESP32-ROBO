#pragma once

#include "thread.h"
#include "PWM.h"
#include <mutex>

class ROBO_beeper: public ROBO_thread
{
	public:
		struct s_sequence
		{
			struct s_signal
			{
				int m_signal_millis;
				int m_pause_millis;
			};
			int m_size;
			const s_signal* m_signals;
		};
	private:
		static constexpr auto TAG = "ROBO_beeper";
		static constexpr auto FREQUENCY = 1953;
		std::mutex m_mutex;
		ledc_channel_t m_ledc_channel;
		ledc_timer_t m_ledc_timer;
		gpio_num_t m_gpio_num;
		uint32_t m_frequency;
		bool m_disabled{false};
		const s_sequence* m_sequence{nullptr};
		ROBO_timer::tick_t m_millis{};
		int m_repeats{0};
		int m_cycle{0};
		int m_signal{0};
		bool m_pause{false};
		void reset();
	public:
		void set_frequency(const uint32_t frequency)
		{
			std::lock_guard lock(m_mutex);
			ROBO_ESP_PWM::set_frequency(m_ledc_timer, frequency);
			m_frequency = frequency;
		}
		void set_disabled(const bool disabled);
		void set_sequence(const s_sequence* sequence, const int repeats);
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_beeper(ROBO_settings& settings, const gpio_num_t gpio_num, const ledc_channel_t ledc_channel = LEDC_CHANNEL_0, const ledc_timer_t ledc_timer = LEDC_TIMER_0, const uint32_t frequency = FREQUENCY):
			ROBO_thread(settings),
			m_ledc_channel(ledc_channel),
			m_ledc_timer(ledc_timer),
			m_gpio_num(gpio_num),
			m_frequency(frequency)
		{}
};
