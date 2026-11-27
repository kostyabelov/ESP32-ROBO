#pragma once

#include <esp_netif.h>
#include <lwip/sockets.h>
#include <esp_err.h>

class ROBO_server
{
	private:
		static constexpr auto __TAG = "ROBO_server";
		static constexpr auto __backlog = 5;
		esp_ip4_addr_t _server_IP{.addr = INADDR_ANY};
		uint16_t _port{0};
		int _server_socket_fd{-1};
	public:
		ROBO_server() = default;
		ROBO_server(const ROBO_server&) = delete;
		ROBO_server& operator=(const ROBO_server&) = delete;
		int accept_socket();
		esp_err_t start(const uint16_t port);
		void stop();
		~ROBO_server();
};
