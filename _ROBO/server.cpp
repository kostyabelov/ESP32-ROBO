#include "server.h"
#include <cerrno>
#include <fcntl.h>
#include <esp_log.h>

int ROBO_server::accept_socket()
{
	if (server_socket_fd_ != -1)
	{
		return accept(server_socket_fd_, nullptr, nullptr);
	}
	return -1;
}

esp_err_t ROBO_server::start(const uint16_t port)
{
	if (-1 == server_socket_fd_)
	{
		if (port)
		{
			port_ = port;
		}
		server_socket_fd_ = socket(AF_INET , SOCK_STREAM, 0);
		if (-1 == server_socket_fd_)
		{
			ESP_LOGE(TAG, "Can not create socket: %d", errno);
			return ESP_FAIL;
		}
		int one = 1;
		if (setsockopt(server_socket_fd_, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) < 0)
		{
			ESP_LOGE(TAG, "Can not set socket option SO_REUSEADDR: %d", errno);
			stop();
			return ESP_FAIL;
		}
		struct sockaddr_in server_sockaddr_in{};
		server_sockaddr_in.sin_family = AF_INET;
		server_sockaddr_in.sin_addr.s_addr = server_IP_.addr;
		server_sockaddr_in.sin_port = htons(port_);
		if (bind(server_socket_fd_, reinterpret_cast<const sockaddr*>(&server_sockaddr_in), sizeof(server_sockaddr_in)) < 0)
		{
			ESP_LOGE(TAG, "Can not bind socket: %d", errno);
			stop();
			return ESP_FAIL;
		}
		if (listen(server_socket_fd_, BACKLOG) < 0)
		{
			ESP_LOGE(TAG, "Can not listen socket: %d", errno);
			stop();
			return ESP_FAIL;
		}
		if (fcntl(server_socket_fd_, F_SETFL, O_NONBLOCK) == -1)
		{
			ESP_LOGE(TAG, "Can not set nonblocking: %d", errno);
			stop();
			return ESP_FAIL;
		}
	}
	return ESP_OK;
}

void ROBO_server::stop()
{
	if (server_socket_fd_ != -1)
	{
		close(server_socket_fd_);
		server_socket_fd_ = -1;
	}
}

ROBO_server::~ROBO_server()
{
	stop();
}
