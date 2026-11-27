#include "server.h"
#include <cerrno>
#include <fcntl.h>
#include <esp_log.h>

int ROBO_server::accept_socket()
{
	if (_server_socket_fd != -1)
	{
		struct sockaddr_in client_sockaddr_in;
		socklen_t client_sockaddr_in_length = sizeof(client_sockaddr_in);
		const int client_socket = accept(_server_socket_fd, reinterpret_cast<sockaddr*>(&client_sockaddr_in), &client_sockaddr_in_length);
		return client_socket;
	}
	return -1;
}

esp_err_t ROBO_server::start(const uint16_t port)
{
	if (-1 == _server_socket_fd)
	{
		if (port)
		{
			_port = port;
		}
		_server_socket_fd = socket(AF_INET , SOCK_STREAM, 0);
		if (-1 == _server_socket_fd)
		{
			ESP_LOGE(__TAG, "Can not create socket: %d", errno);
			return ESP_FAIL;
		}
		int one = 1;
		if (setsockopt(_server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) < 0)
		{
			ESP_LOGE(__TAG, "Can not set socket option SO_REUSEADDR: %d", errno);
			stop();
			return ESP_FAIL;
		}
		struct sockaddr_in server_sockaddr_in{};
		server_sockaddr_in.sin_family = AF_INET;
		server_sockaddr_in.sin_addr.s_addr = _server_IP.addr;
		server_sockaddr_in.sin_port = htons(_port);
		if (bind(_server_socket_fd, reinterpret_cast<const sockaddr*>(&server_sockaddr_in), sizeof(server_sockaddr_in)) < 0)
		{
			ESP_LOGE(__TAG, "Can not bind socket: %d", errno);
			stop();
			return ESP_FAIL;
		}
		if (listen(_server_socket_fd, __backlog) < 0)
		{
			ESP_LOGE(__TAG, "Can not listen socket: %d", errno);
			stop();
			return ESP_FAIL;
		}
		if (fcntl(_server_socket_fd, F_SETFL, O_NONBLOCK) == -1)
		{
			ESP_LOGE(__TAG, "Can not set nonblocking: %d", errno);
			stop();
			return ESP_FAIL;
		}
	}
	return ESP_OK;
}

void ROBO_server::stop()
{
	if (_server_socket_fd != -1)
	{
		close(_server_socket_fd);
		_server_socket_fd = -1;
	}
}

ROBO_server::~ROBO_server()
{
	stop();
}
