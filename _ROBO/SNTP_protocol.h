#pragma once

#include "thread.h"
#include "UDP.h"
#include "DNS.h"

class ROBO_SNTP_protocol: public ROBO_thread
{
	public:
		enum class e_states
		{
			NONE,
			RESOLVING,
			WAITING,
			SUCCESS,
			TIMEOUT,
			ERROR
		};
	private:
		static constexpr auto NTP_PORT = 123;
		static constexpr auto DEFAULT_LOCAL_PORT = 1337;
		static constexpr auto RESPONSE_TIMEOUT = 1000;
		struct PACKET
		{
			static constexpr auto SIZE = 48;
			static constexpr auto LI_VN_MODE = 0;
			static constexpr auto STRATUM = 1;
			static constexpr auto POLL = 2;
			static constexpr auto PRECISION = 3;
			static constexpr auto ROOT_DELAY_0 = 4;
			static constexpr auto ROOT_DELAY_1 = 5;
			static constexpr auto ROOT_DELAY_2 = 6;
			static constexpr auto ROOT_DELAY_3 = 7;
			static constexpr auto ROOT_DISPERSION_0 = 8;
			static constexpr auto ROOT_DISPERSION_1 = 9;
			static constexpr auto ROOT_DISPERSION_2 = 10;
			static constexpr auto ROOT_DISPERSION_3 = 11;
			static constexpr auto REFERENCE_ID_0 = 12;
			static constexpr auto REFERENCE_ID_1 = 13;
			static constexpr auto REFERENCE_ID_2 = 14;
			static constexpr auto REFERENCE_ID_3 = 15;
			static constexpr auto REFERENCE_TIMESTAMP_0 = 16;
			static constexpr auto REFERENCE_TIMESTAMP_1 = 17;
			static constexpr auto REFERENCE_TIMESTAMP_2 = 18;
			static constexpr auto REFERENCE_TIMESTAMP_3 = 19;
			static constexpr auto ORIGIN_TIMESTAMP_0 = 24;
			static constexpr auto ORIGIN_TIMESTAMP_1 = 25;
			static constexpr auto ORIGIN_TIMESTAMP_2 = 26;
			static constexpr auto ORIGIN_TIMESTAMP_3 = 27;
			static constexpr auto RECEIVE_TIMESTAMP_0 = 32;
			static constexpr auto RECEIVE_TIMESTAMP_1 = 33;
			static constexpr auto RECEIVE_TIMESTAMP_2 = 34;
			static constexpr auto RECEIVE_TIMESTAMP_3 = 35;
			static constexpr auto TRANSMIT_TIMESTAMP_0 = 40;
			static constexpr auto TRANSMIT_TIMESTAMP_1 = 41;
			static constexpr auto TRANSMIT_TIMESTAMP_2 = 42;
			static constexpr auto TRANSMIT_TIMESTAMP_3 = 43;
		};
		static constexpr int64_t SECONDS_NTP_EPOCH = 2208988800LL;
		static constexpr int64_t SECONDS_NTP_ERA = 4294967296LL;
		static constexpr int64_t MAXIMAL_VALID_TIMESTAMP = 4102444800LL;
		static constexpr time_t MINIMAL_VALID_TIMESTAMP = 1735689600;
		ip_addr_t m_ip_addr{};
		ROBO_DNS m_ROBO_DNS;
		ROBO_UDP m_UDP;
		e_states m_state{e_states::NONE};
		uint8_t m_packet[PACKET::SIZE + 1]{};
		uint8_t m_request_stamp[8]{};
		ROBO_timer::tick_t m_last_millis{};
		int m_local_port = DEFAULT_LOCAL_PORT;
		bool m_UDP_started = false;
	public:
		void clear();
		inline e_states get_state() const
		{
			return m_state;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		void request(const std::string& host_name);
		void start(const int port = DEFAULT_LOCAL_PORT);
		void stop();
		ROBO_SNTP_protocol(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
