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
		ROBO_SNTP_protocol& m_SNTP_protocol;
		ROBO_timer::tick_t m_last_request_millis{};
		ROBO_timer::tick_t m_next_request_interval_millis{};
		__states m_state{__states::NONE};
		bool m_secondary{false};
		inline void set_state(const __states state)
		{
			m_state = state;
		}
	public:
		esp_err_t initialize() override;
		inline __states get_state() const
		{
			return m_state;
		}
		void process_raw() override;
		ROBO_SNTP(ROBO_settings& settings, ROBO_SNTP_protocol& SNTP_protocol):
			ROBO_thread(settings),
			m_SNTP_protocol(SNTP_protocol)
		{}
};
