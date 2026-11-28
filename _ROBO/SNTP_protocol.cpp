#include "SNTP_protocol.h"
#include <cstring>
#include <sys/time.h>
#include "esp_random.h"

void ROBO_SNTP_protocol::clear()
{
	_state = __states::none;
	_last_millis = 0;
}

esp_err_t ROBO_SNTP_protocol::initialize()
{
	return ESP_OK;
}

void ROBO_SNTP_protocol::process_raw()
{
	if (__states::resolving == _state)
	{
		const auto DNS_state = _ROBO_DNS.state(_ip_addr);
		if (DNS_state == ROBO_DNS::__resolve_state::failed)
		{
			_state = __states::error;
			return;
		}
		if (DNS_state == ROBO_DNS::__resolve_state::resolved)
		{
			memset(_packet, 0, __packet::size);
			esp_fill_random(_request_stamp, sizeof(_request_stamp));
			_request_stamp[0] |= 0x01;
			memcpy(&_packet[__packet::transmit_timestamp_0], _request_stamp, sizeof(_request_stamp));
			_packet[__packet::LI_VN_mode] = 0b00100000 | 0b00000011;
			if (_UDP.send(esp_ip4_addr_t{.addr = _ip_addr.u_addr.ip4.addr}, __NTP_port, _packet, __packet::size) == __packet::size)
			{
				_last_millis = ROBO_timer::millis();
				_state = __states::waiting;
			}
			else
			{
				_state = __states::error;
			}
		}
		return;
	}
	if (__states::waiting != _state)
	{
		return;
	}
	if (ROBO_timer::exceeded(ROBO_timer::millis(), _last_millis, __response_timeout))
	{
		_state = __states::timeout;
		return;
	}
	memset(_packet, 0, __packet::size);
	const ssize_t bytes_received = _UDP.receive(_packet, sizeof(_packet));
	if (bytes_received)
	{
		if (-1 == bytes_received)
		{
			_state = __states::error;
			return;
		}
		if (_UDP.remote_IP().addr != _ip_addr.u_addr.ip4.addr || _UDP.remote_port() != __NTP_port)
		{
			return;
		}
		if (bytes_received != __packet::size)
		{
			_state = __states::error;
			return;
		}
		if (memcmp(&_packet[__packet::origin_timestamp_0], _request_stamp, sizeof(_request_stamp)) != 0)
		{
			return;
		}
		const uint8_t flags = _packet[__packet::LI_VN_mode];
		const uint8_t li = flags >> 6;
		const uint8_t vn = (flags >> 3) & 0x07;
		const uint8_t mode = flags & 0x07;
		const uint8_t stratum = _packet[__packet::stratum];
		if (li == 3 || (vn != 3 && vn != 4) || mode != 4 || stratum == 0 || stratum > 15 || (_packet[40] == 0 && _packet[41] == 0 && _packet[42] == 0 && _packet[43] == 0 && _packet[44] == 0 && _packet[45] == 0 && _packet[46] == 0 && _packet[47] == 0))
		{
			_state = __states::error;
			return;
		}
		const uint32_t ntp_seconds =
			(static_cast<uint32_t>(_packet[__packet::transmit_timestamp_0]) << 24) |
			(static_cast<uint32_t>(_packet[__packet::transmit_timestamp_1]) << 16) |
			(static_cast<uint32_t>(_packet[__packet::transmit_timestamp_2]) << 8) |
			static_cast<uint32_t>(_packet[__packet::transmit_timestamp_3]);
		int64_t timestamp = static_cast<int64_t>(ntp_seconds) - __seconds_NTP_epoch;
		if (timestamp < __minimal_valid_timestamp)
		{
			timestamp += __seconds_NTP_era;
		}
		if (timestamp < __minimal_valid_timestamp || timestamp >= __maximal_valid_timestamp)
		{
			_state = __states::error;
			return;
		}
		struct timeval tv{
			.tv_sec = static_cast<time_t>(timestamp),
			.tv_usec = 0
		};
		if (settimeofday(&tv, nullptr) != 0)
		{
			_state = __states::error;
			return;
		}
		_state = __states::success;
	}
}

void ROBO_SNTP_protocol::request(const std::string& host_name)
{
	clear();
	if (!_UDP_started)
	{
		start(_local_port);
		if (!_UDP_started)
		{
			_state = __states::error;
			return;
		}
	}
	_ROBO_DNS.resolve(host_name);
	_state = __states::resolving;
}

void ROBO_SNTP_protocol::start(const int port)
{
	_local_port = port;
	_UDP_started = _UDP.start(port);
}

void ROBO_SNTP_protocol::stop()
{
	_UDP.stop();
	_UDP_started = false;
}
