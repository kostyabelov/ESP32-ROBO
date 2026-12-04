#include "SNTP_protocol.h"
#include <cstring>
#include <sys/time.h>
#include "esp_random.h"

void ROBO_SNTP_protocol::clear()
{
	state_ = __states::NONE;
	last_millis_ = 0;
}

esp_err_t ROBO_SNTP_protocol::initialize()
{
	return ESP_OK;
}

void ROBO_SNTP_protocol::process_raw()
{
	if (__states::RESOLVING == state_)
	{
		const auto DNS_state = ROBO_DNS_.state(ip_addr_);
		if (DNS_state == ROBO_DNS::__resolve_state::FAILED)
		{
			state_ = __states::ERROR;
			return;
		}
		if (DNS_state == ROBO_DNS::__resolve_state::RESOLVED)
		{
			memset(packet_, 0, PACKET::SIZE);
			esp_fill_random(request_stamp_, sizeof(request_stamp_));
			request_stamp_[0] |= 0x01;
			memcpy(&packet_[PACKET::TRANSMIT_TIMESTAMP_0], request_stamp_, sizeof(request_stamp_));
			packet_[PACKET::LI_VN_MODE] = 0b00100000 | 0b00000011;
			if (UDP_.send(esp_ip4_addr_t{.addr = ip_addr_.u_addr.ip4.addr}, NTP_PORT, packet_, PACKET::SIZE) == PACKET::SIZE)
			{
				last_millis_ = ROBO_timer::millis();
				state_ = __states::WAITING;
			}
			else
			{
				state_ = __states::ERROR;
			}
		}
		return;
	}
	if (__states::WAITING != state_)
	{
		return;
	}
	if (ROBO_timer::exceeded(ROBO_timer::millis(), last_millis_, RESPONSE_TIMEOUT))
	{
		state_ = __states::TIMEOUT;
		return;
	}
	memset(packet_, 0, PACKET::SIZE);
	const ssize_t bytes_received = UDP_.receive(packet_, sizeof(packet_));
	if (bytes_received)
	{
		if (-1 == bytes_received)
		{
			state_ = __states::ERROR;
			return;
		}
		if (UDP_.remote_IP().addr != ip_addr_.u_addr.ip4.addr || UDP_.remote_port() != NTP_PORT)
		{
			return;
		}
		if (bytes_received != PACKET::SIZE)
		{
			state_ = __states::ERROR;
			return;
		}
		if (memcmp(&packet_[PACKET::ORIGIN_TIMESTAMP_0], request_stamp_, sizeof(request_stamp_)) != 0)
		{
			return;
		}
		const uint8_t flags = packet_[PACKET::LI_VN_MODE];
		const uint8_t li = flags >> 6;
		const uint8_t vn = (flags >> 3) & 0x07;
		const uint8_t mode = flags & 0x07;
		const uint8_t stratum = packet_[PACKET::STRATUM];
		if (li == 3 || (vn != 3 && vn != 4) || mode != 4 || stratum == 0 || stratum > 15 || (packet_[40] == 0 && packet_[41] == 0 && packet_[42] == 0 && packet_[43] == 0 && packet_[44] == 0 && packet_[45] == 0 && packet_[46] == 0 && packet_[47] == 0))
		{
			state_ = __states::ERROR;
			return;
		}
		const uint32_t ntp_seconds =
			(static_cast<uint32_t>(packet_[PACKET::TRANSMIT_TIMESTAMP_0]) << 24) |
			(static_cast<uint32_t>(packet_[PACKET::TRANSMIT_TIMESTAMP_1]) << 16) |
			(static_cast<uint32_t>(packet_[PACKET::TRANSMIT_TIMESTAMP_2]) << 8) |
			static_cast<uint32_t>(packet_[PACKET::TRANSMIT_TIMESTAMP_3]);
		int64_t timestamp = static_cast<int64_t>(ntp_seconds) - SECONDS_NTP_EPOCH;
		if (timestamp < MINIMAL_VALID_TIMESTAMP)
		{
			timestamp += SECONDS_NTP_ERA;
		}
		if (timestamp < MINIMAL_VALID_TIMESTAMP || timestamp >= MAXIMAL_VALID_TIMESTAMP)
		{
			state_ = __states::ERROR;
			return;
		}
		struct timeval tv{
			.tv_sec = static_cast<time_t>(timestamp),
			.tv_usec = 0
		};
		if (settimeofday(&tv, nullptr) != 0)
		{
			state_ = __states::ERROR;
			return;
		}
		state_ = __states::SUCCESS;
	}
}

void ROBO_SNTP_protocol::request(const std::string& host_name)
{
	clear();
	if (!UDP_started_)
	{
		start(local_port_);
		if (!UDP_started_)
		{
			state_ = __states::ERROR;
			return;
		}
	}
	ROBO_DNS_.resolve(host_name);
	state_ = __states::RESOLVING;
}

void ROBO_SNTP_protocol::start(const int port)
{
	local_port_ = port;
	UDP_started_ = UDP_.start(port);
}

void ROBO_SNTP_protocol::stop()
{
	UDP_.stop();
	UDP_started_ = false;
}
