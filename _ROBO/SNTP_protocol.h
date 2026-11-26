#pragma once

#include "thread.h"
#include "UDP.h"
#include "DNS.h"

class ROBO_SNTP_protocol: public ROBO_thread
{
	public:
		enum class __states
		{
			none,
			resolving,
			waiting,
			success,
			timeout,
			error
		};
	private:
		static constexpr auto __NTP_port = 123;
		static constexpr auto __default_local_port = 1337;
		static constexpr auto __response_timeout = 1000;
		struct __packet
		{
			static constexpr auto size = 48;
			static constexpr auto LI_VN_mode = 0;
			static constexpr auto startum = 1;
			static constexpr auto poll = 2;
			static constexpr auto precision = 3;
			static constexpr auto root_delay_0 = 4;
			static constexpr auto root_delay_1 = 5;
			static constexpr auto root_delay_2 = 6;
			static constexpr auto root_delay_3 = 7;
			static constexpr auto root_dispersion_0 = 8;
			static constexpr auto root_dispersion_1 = 9;
			static constexpr auto root_dispersion_2 = 10;
			static constexpr auto root_dispersion_3 = 11;
			static constexpr auto reference_id_0 = 12;
			static constexpr auto reference_id_1 = 13;
			static constexpr auto reference_id_2 = 14;
			static constexpr auto reference_id_3 = 15;
			static constexpr auto reference_timestamp_0 = 16;
			static constexpr auto reference_timestamp_1 = 17;
			static constexpr auto reference_timestamp_2 = 18;
			static constexpr auto reference_timestamp_3 = 19;
			static constexpr auto origin_timestamp_0 = 24;
			static constexpr auto origin_timestamp_1 = 25;
			static constexpr auto origin_timestamp_2 = 26;
			static constexpr auto origin_timestamp_3 = 27;
			static constexpr auto receive_timestamp_0 = 32;
			static constexpr auto receive_timestamp_1 = 33;
			static constexpr auto receive_timestamp_2 = 34;
			static constexpr auto receive_timestamp_3 = 35;
			static constexpr auto transmit_timestamp_0 = 40;
			static constexpr auto transmit_timestamp_1 = 41;
			static constexpr auto transmit_timestamp_2 = 42;
			static constexpr auto transmit_timestamp_3 = 43;
		};
		static constexpr int64_t __seconds_NTP_epoch = 2208988800LL;
		static constexpr int64_t __seconds_NTP_era = 4294967296LL;
		static constexpr int64_t __maximal_valid_timestamp = 4102444800LL;
		static constexpr time_t __minimal_valid_timestamp = 1735689600;
		ip_addr_t _ip_addr = {};
		ROBO_DNS _ROBO_DNS;
		ROBO_UDP _UDP;
		__states _state = {__states::none};
		uint8_t _packet[__packet::size + 1] = {};
		uint8_t _request_stamp[8] = {};
		ROBO_timer::__type _last_millis = {};
		int _local_port = __default_local_port;
		bool _UDP_started = false;
	public:
		void clear();
		inline __states get_state() const
		{
			return _state;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		void request(const std::string host_name);
		void start(const int port = __default_local_port);
		void stop();
		ROBO_SNTP_protocol(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
