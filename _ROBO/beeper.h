#pragma once

#include "thread.h"
#include "PWM.h"
#include <mutex>

class ROBO_beeper: public ROBO_thread
{
	public:
		struct __sequence
		{
			struct __signal
			{
				int _signal_millis;
				int _pause_millis;
			};
			int _size;
			const __signal* _signals;
		};
	private:
		static constexpr auto __TAG = "ROBO_beeper";
		static constexpr auto __frequency = 1953;
		std::mutex _mutex;
		ledc_channel_t _ledc_channel;
		ledc_timer_t _ledc_timer;
		gpio_num_t _gpio_num;
		uint32_t _frequency;
		bool _disabled{false};
		const __sequence* _sequence{nullptr};
		ROBO_timer::tick_t _millis{};
		int _repeats{0};
		int _cycle{0};
		int _signal{0};
		bool _pause{false};
		void reset();
	public:
		void set_frequency(const uint32_t frequency)
		{
			std::lock_guard lock(_mutex);
			ROBO_ESP_PWM::set_frequency(_ledc_timer, frequency);
			_frequency = frequency;
		}
		void set_disabled(const bool disabled);
		void set_sequence(const __sequence* sequence, const int repeats);
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_beeper(ROBO_settings& settings, const gpio_num_t gpio_num, const ledc_channel_t ledc_channel = LEDC_CHANNEL_0, const ledc_timer_t ledc_timer = LEDC_TIMER_0, const uint32_t frequency = __frequency):
			ROBO_thread(settings),
			_ledc_channel(ledc_channel),
			_ledc_timer(ledc_timer),
			_gpio_num(gpio_num),
			_frequency(frequency)
		{}
};
