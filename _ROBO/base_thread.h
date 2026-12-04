#pragma once

#include "base.h"
#include "flag.h"
#include "timer.h"

class ROBO_base_thread: public ROBO_base
{
	private:
		static constexpr auto TAG = "ROBO_base_thread";
		ROBO_timer::tick_t interval_micros_{};
		ROBO_timer::tick_t last_micros_{};
		bool as_timer_{false};
	protected:
		ROBO_flag awake_;
		ROBO_flag ready_;
		inline void set_ready()
		{
			ready_.set();
		}
		inline void reset_event()
		{
			last_micros_ = ROBO_timer::micros();
		}
	public:
		inline void awake()
		{
			awake_.set();
		}
		inline bool ready()
		{
			return ready_.is_set_reset();
		}
		void process() override;
		virtual void process_event();
		virtual void process_raw() {}
		inline void set_as_timer()
		{
			as_timer_ = true;
		}
		inline void set_interval_micros(const ROBO_timer::tick_t interval_micros)
		{
			interval_micros_ = interval_micros > 0 ? interval_micros : 0;
			last_micros_ = 0;
		}
		inline void set_interval_millis(const ROBO_timer::tick_t interval_millis)
		{
			set_interval_micros(interval_millis * 1000);
		}
		inline void set_interval_seconds(const ROBO_timer::tick_t interval_seconds)
		{
			set_interval_millis(interval_seconds * 1000);
		}
};
