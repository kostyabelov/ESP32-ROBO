#include "SNTP_protocol.h"
#include <cstring>
#include <sys/time.h>
#include "esp_random.h"

void ROBO_SNTP_protocol::clear()
{
	m_state = e_states::NONE;
	m_last_millis = 0;
}

esp_err_t ROBO_SNTP_protocol::initialize()
{
	return ESP_OK;
}

void ROBO_SNTP_protocol::process_raw()
{
	if (e_states::RESOLVING == m_state)
	{
		const auto DNS_state = m_ROBO_DNS.state(m_ip_addr);
		if (DNS_state == ROBO_DNS::e_resolve_state::FAILED)
		{
			m_state = e_states::ERROR;
			return;
		}
		if (DNS_state == ROBO_DNS::e_resolve_state::RESOLVED)
		{
			memset(m_packet, 0, PACKET::SIZE);
			esp_fill_random(m_request_stamp, sizeof(m_request_stamp));
			m_request_stamp[0] |= 0x01;
			memcpy(&m_packet[PACKET::TRANSMIT_TIMESTAMP_0], m_request_stamp, sizeof(m_request_stamp));
			m_packet[PACKET::LI_VN_MODE] = 0b00100000 | 0b00000011;
			if (m_UDP.send(esp_ip4_addr_t{.addr = m_ip_addr.u_addr.ip4.addr}, NTP_PORT, m_packet, PACKET::SIZE) == PACKET::SIZE)
			{
				m_last_millis = ROBO_timer::millis();
				m_state = e_states::WAITING;
			}
			else
			{
				m_state = e_states::ERROR;
			}
		}
		return;
	}
	if (e_states::WAITING != m_state)
	{
		return;
	}
	if (ROBO_timer::exceeded(ROBO_timer::millis(), m_last_millis, RESPONSE_TIMEOUT))
	{
		m_state = e_states::TIMEOUT;
		return;
	}
	memset(m_packet, 0, PACKET::SIZE);
	const ssize_t bytes_received = m_UDP.receive(m_packet, sizeof(m_packet));
	if (bytes_received)
	{
		if (-1 == bytes_received)
		{
			m_state = e_states::ERROR;
			return;
		}
		if (m_UDP.remote_IP().addr != m_ip_addr.u_addr.ip4.addr || m_UDP.remote_port() != NTP_PORT)
		{
			return;
		}
		if (bytes_received != PACKET::SIZE)
		{
			m_state = e_states::ERROR;
			return;
		}
		if (memcmp(&m_packet[PACKET::ORIGIN_TIMESTAMP_0], m_request_stamp, sizeof(m_request_stamp)) != 0)
		{
			return;
		}
		const uint8_t flags = m_packet[PACKET::LI_VN_MODE];
		const uint8_t li = flags >> 6;
		const uint8_t vn = (flags >> 3) & 0x07;
		const uint8_t mode = flags & 0x07;
		const uint8_t stratum = m_packet[PACKET::STRATUM];
		if (li == 3 || (vn != 3 && vn != 4) || mode != 4 || stratum == 0 || stratum > 15 || (m_packet[40] == 0 && m_packet[41] == 0 && m_packet[42] == 0 && m_packet[43] == 0 && m_packet[44] == 0 && m_packet[45] == 0 && m_packet[46] == 0 && m_packet[47] == 0))
		{
			m_state = e_states::ERROR;
			return;
		}
		const uint32_t ntp_seconds =
			(static_cast<uint32_t>(m_packet[PACKET::TRANSMIT_TIMESTAMP_0]) << 24) |
			(static_cast<uint32_t>(m_packet[PACKET::TRANSMIT_TIMESTAMP_1]) << 16) |
			(static_cast<uint32_t>(m_packet[PACKET::TRANSMIT_TIMESTAMP_2]) << 8) |
			static_cast<uint32_t>(m_packet[PACKET::TRANSMIT_TIMESTAMP_3]);
		int64_t timestamp = static_cast<int64_t>(ntp_seconds) - SECONDS_NTP_EPOCH;
		if (timestamp < MINIMAL_VALID_TIMESTAMP)
		{
			timestamp += SECONDS_NTP_ERA;
		}
		if (timestamp < MINIMAL_VALID_TIMESTAMP || timestamp >= MAXIMAL_VALID_TIMESTAMP)
		{
			m_state = e_states::ERROR;
			return;
		}
		struct timeval tv{
			.tv_sec = static_cast<time_t>(timestamp),
			.tv_usec = 0
		};
		if (settimeofday(&tv, nullptr) != 0)
		{
			m_state = e_states::ERROR;
			return;
		}
		m_state = e_states::SUCCESS;
	}
}

void ROBO_SNTP_protocol::request(const std::string& host_name)
{
	clear();
	if (!m_UDP_started)
	{
		start(m_local_port);
		if (!m_UDP_started)
		{
			m_state = e_states::ERROR;
			return;
		}
	}
	m_ROBO_DNS.resolve(host_name);
	m_state = e_states::RESOLVING;
}

void ROBO_SNTP_protocol::start(const int port)
{
	m_local_port = port;
	m_UDP_started = m_UDP.start(port);
}

void ROBO_SNTP_protocol::stop()
{
	m_UDP.stop();
	m_UDP_started = false;
}
