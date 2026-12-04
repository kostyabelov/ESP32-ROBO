#pragma once

#include "SNTP_protocol.h"
#include "flags.h"
#include "thread.h"

class ROBO_SNTP: public ROBO_thread
{
	public:
		struct __flags
		{
			static ROBO_flag time_request;
			static ROBO_flag time_updated;
		};
		enum class __states
		{
			NONE,
			PROCESSING,
			FAILED
		};
	private:
		static constexpr auto TAG = "ROBO_SNTP";
		ROBO_SNTP_protocol& SNTP_protocol_;
		ROBO_timer::tick_t last_request_millis_{};
		ROBO_timer::tick_t next_request_interval_millis_{};
		__states state_{__states::NONE};
		bool secondary_{false};
		inline void set_state(const __states state)
		{
			state_ = state;
		}
	public:
		esp_err_t initialize() override;
		inline __states get_state() const
		{
			return state_;
		}
		void process_raw() override;
		ROBO_SNTP(ROBO_settings& settings, ROBO_SNTP_protocol& SNTP_protocol):
			ROBO_thread(settings),
			SNTP_protocol_(SNTP_protocol)
		{}
};
