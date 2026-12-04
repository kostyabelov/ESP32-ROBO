#include "server.h"
#include <cerrno>
#include <fcntl.h>
#include <esp_log.h>

int ROBO_server::accept_socket()
{
	if (m_server_socket_fd != -1)
	{
		return accept(m_server_socket_fd, nullptr, nullptr);
	}
	return -1;
}

esp_err_t ROBO_server::start(const uint16_t port)
{
	if (-1 == m_server_socket_fd)
	{
		if (port)
		{
			m_port = port;
		}
		m_server_socket_fd = socket(AF_INET , SOCK_STREAM, 0);
		if (-1 == m_server_socket_fd)
		{
			ESP_LOGE(TAG, "Can not create socket: %d", errno);
			return ESP_FAIL;
		}
		int one = 1;
		if (setsockopt(m_server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) < 0)
		{
			ESP_LOGE(TAG, "Can not set socket option SO_REUSEADDR: %d", errno);
			stop();
			return ESP_FAIL;
		}
		struct sockaddr_in server_sockaddr_in{};
		server_sockaddr_in.sin_family = AF_INET;
		server_sockaddr_in.sin_addr.s_addr = m_server_IP.addr;
		server_sockaddr_in.sin_port = htons(m_port);
		if (bind(m_server_socket_fd, reinterpret_cast<const sockaddr*>(&server_sockaddr_in), sizeof(server_sockaddr_in)) < 0)
		{
			ESP_LOGE(TAG, "Can not bind socket: %d", errno);
			stop();
			return ESP_FAIL;
		}
		if (listen(m_server_socket_fd, BACKLOG) < 0)
		{
			ESP_LOGE(TAG, "Can not listen socket: %d", errno);
			stop();
			return ESP_FAIL;
		}
		if (fcntl(m_server_socket_fd, F_SETFL, O_NONBLOCK) == -1)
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
	if (m_server_socket_fd != -1)
	{
		close(m_server_socket_fd);
		m_server_socket_fd = -1;
	}
}

ROBO_server::~ROBO_server()
{
	stop();
}
