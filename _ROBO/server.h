#pragma once

#include <esp_netif.h>
#include <lwip/sockets.h>
#include <esp_err.h>

class ROBO_server
{
	private:
		static constexpr auto TAG = "ROBO_server";
		static constexpr auto BACKLOG = 5;
		esp_ip4_addr_t server_IP_{.addr = INADDR_ANY};
		uint16_t port_{0};
		int server_socket_fd_{-1};
	public:
		ROBO_server() = default;
		ROBO_server(const ROBO_server&) = delete;
		ROBO_server& operator=(const ROBO_server&) = delete;
		int accept_socket();
		esp_err_t start(const uint16_t port);
		void stop();
		~ROBO_server();
};
