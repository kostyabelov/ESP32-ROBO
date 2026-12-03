#pragma once

#include "base.h"
#include "flag.h"
#include "timer.h"

class ROBO_base_thread: public ROBO_base
{
	private:
		static constexpr auto __TAG = "ROBO_base_thread";
		ROBO_timer::tick_t _interval_micros{};
		ROBO_timer::tick_t _last_micros{};
		bool _as_timer{false};
	protected:
		ROBO_flag _awake;
		ROBO_flag _ready;
		inline void set_ready()
		{
			_ready.set();
		}
		inline void reset_event()
		{
			_last_micros = ROBO_timer::micros();
		}
	public:
		inline void awake()
		{
			_awake.set();
		}
		inline bool ready()
		{
			return _ready.is_set_reset();
		}
		void process() override;
		virtual void process_event();
		virtual void process_raw() {}
		inline void set_as_timer()
		{
			_as_timer = true;
		}
		inline void set_interval_micros(const ROBO_timer::tick_t interval_micros)
		{
			_interval_micros = interval_micros > 0 ? interval_micros : 0;
			_last_micros = 0;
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
