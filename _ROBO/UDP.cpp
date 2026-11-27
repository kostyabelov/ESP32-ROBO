#include "UDP.h"
#include <cerrno>

#include <esp_log.h>

ROBO_UDP::ROBO_UDP()
{
	_server_socket = -1;
	_remote_IP.addr = 0;
	_remote_port = 0;
}

ssize_t ROBO_UDP::receive(uint8_t* buffer, const size_t length)
{
	struct sockaddr_in receive_sockaddr_in{};
	socklen_t receive_sockaddr_in_length = sizeof(receive_sockaddr_in);
	ssize_t bytes_received = recvfrom(_server_socket, buffer, length, MSG_DONTWAIT, reinterpret_cast<sockaddr*>(&receive_sockaddr_in), &receive_sockaddr_in_length);
	if (-1 == bytes_received)
	{
		if (EAGAIN == errno || EWOULDBLOCK == errno)
		{
			return 0;
		}
		return -1;
	}
	_remote_IP.addr = receive_sockaddr_in.sin_addr.s_addr;
	_remote_port = ntohs(receive_sockaddr_in.sin_port);
	return bytes_received;
}

esp_ip4_addr_t ROBO_UDP::remote_IP()
{
	return _remote_IP;
}

uint16_t ROBO_UDP::remote_port()
{
	return _remote_port;
}

ssize_t ROBO_UDP::send(const esp_ip4_addr_t esp_ip4_addr, const uint16_t port, const uint8_t* buffer, const size_t length)
{
	struct sockaddr_in remote_sockaddr_in{};
	remote_sockaddr_in.sin_addr.s_addr = esp_ip4_addr.addr;
	remote_sockaddr_in.sin_family = AF_INET;
	remote_sockaddr_in.sin_port = htons(port);
	return sendto(_server_socket, buffer, length, MSG_DONTWAIT, reinterpret_cast<const sockaddr*>(&remote_sockaddr_in), sizeof(remote_sockaddr_in));
}

bool ROBO_UDP::start(const esp_ip4_addr_t address, const uint16_t port)
{
	stop();
	if ((_server_socket = socket(AF_INET, SOCK_DGRAM, 0)) == -1)
	{
		ESP_LOGE(__TAG, "can not create server socket: %d", errno);
		return false;
	}
	int one = 1;
	if (setsockopt(_server_socket, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) < 0)
	{
		ESP_LOGE(__TAG, "can not set socket option: %d", errno);
		stop();
		return false;
	}
	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = address.addr;
	if (bind(_server_socket, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) == -1)
	{
		ESP_LOGE(__TAG, "can not bind socket: %d", errno);
		stop();
		return false;
	}
	return true;
}

bool ROBO_UDP::start(const uint16_t port)
{
	return start(esp_ip4_addr_t{.addr = INADDR_ANY}, port);
}

void ROBO_UDP::stop()
{
	if (_server_socket != -1)
	{
		close(_server_socket);
		_server_socket = -1;
	}
	_remote_IP.addr = 0;
	_remote_port = 0;
}

ROBO_UDP::~ROBO_UDP()
{
	stop();
}
