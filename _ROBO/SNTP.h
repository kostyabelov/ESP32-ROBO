#pragma once

#include "SNTP_protocol.h"
#include "flags.h"
#include "thread.h"

class ROBO_SNTP final: public ROBO_thread
{
	public:
		struct s_flags
		{
			inline static ROBO_flag time_request{};
			inline static ROBO_flag time_updated{};
		};
		enum class e_states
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
		e_states m_state{e_states::NONE};
		bool m_secondary{false};
		inline void set_state(const e_states state)
		{
			m_state = state;
		}
	public:
		esp_err_t initialize() override;
		inline e_states get_state() const
		{
			return m_state;
		}
		void process_raw() override;
		static ROBO_SNTP& instance(ROBO_settings& settings, ROBO_SNTP_protocol& SNTP_protocol)
		{
			static ROBO_SNTP value(settings, SNTP_protocol);
			return value;
		}

		ROBO_SNTP(const ROBO_SNTP&) = delete;
		ROBO_SNTP& operator=(const ROBO_SNTP&) = delete;

	private:
		ROBO_SNTP(ROBO_settings& settings, ROBO_SNTP_protocol& SNTP_protocol):
			ROBO_thread(settings),
			m_SNTP_protocol(SNTP_protocol)
		{}
};
