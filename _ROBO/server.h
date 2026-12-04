#pragma once

#include <esp_netif.h>
#include <lwip/sockets.h>
#include <esp_err.h>

class ROBO_server
{
	private:
		static constexpr auto TAG = "ROBO_server";
		static constexpr auto BACKLOG = 5;
		esp_ip4_addr_t m_server_IP{.addr = INADDR_ANY};
		uint16_t m_port{0};
		int m_server_socket_fd{-1};
	public:
		ROBO_server() = default;
		ROBO_server(const ROBO_server&) = delete;
		ROBO_server& operator=(const ROBO_server&) = delete;
		int accept_socket();
		esp_err_t start(const uint16_t port);
		void stop();
		~ROBO_server();
};
