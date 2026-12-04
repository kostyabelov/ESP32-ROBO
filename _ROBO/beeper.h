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
				int signal_millis_;
				int pause_millis_;
			};
			int size_;
			const __signal* signals_;
		};
	private:
		static constexpr auto TAG = "ROBO_beeper";
		static constexpr auto FREQUENCY = 1953;
		std::mutex mutex_;
		ledc_channel_t ledc_channel_;
		ledc_timer_t ledc_timer_;
		gpio_num_t gpio_num_;
		uint32_t frequency_;
		bool disabled_{false};
		const __sequence* sequence_{nullptr};
		ROBO_timer::tick_t millis_{};
		int repeats_{0};
		int cycle_{0};
		int signal_{0};
		bool pause_{false};
		void reset();
	public:
		void set_frequency(const uint32_t frequency)
		{
			std::lock_guard lock(mutex_);
			ROBO_ESP_PWM::set_frequency(ledc_timer_, frequency);
			frequency_ = frequency;
		}
		void set_disabled(const bool disabled);
		void set_sequence(const __sequence* sequence, const int repeats);
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_beeper(ROBO_settings& settings, const gpio_num_t gpio_num, const ledc_channel_t ledc_channel = LEDC_CHANNEL_0, const ledc_timer_t ledc_timer = LEDC_TIMER_0, const uint32_t frequency = FREQUENCY):
			ROBO_thread(settings),
			ledc_channel_(ledc_channel),
			ledc_timer_(ledc_timer),
			gpio_num_(gpio_num),
			frequency_(frequency)
		{}
};
