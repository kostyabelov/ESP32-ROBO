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
			none,
			processing,
			failed
		};
	private:
		static constexpr auto __TAG = "ROBO_SNTP";
		ROBO_SNTP_protocol& _SNTP_protocol;
		ROBO_timer::__type _last_request_millis = {};
		ROBO_timer::__type _next_request_interval_millis = {};
		__states _state = {__states::none};
		bool _secondary = {false};
		inline void set_state(const __states state)
		{
			_state = state;
		}
	public:
		esp_err_t initialize() override;
		inline __states get_state() const
		{
			return _state;
		}
		void process_raw() override;
		ROBO_SNTP(ROBO_settings& settings, ROBO_SNTP_protocol& SNTP_protocol):
			ROBO_thread(settings),
			_SNTP_protocol(SNTP_protocol)
		{}
};
