#pragma once

#include <esp_netif.h>
#include <lwip/sockets.h>

class ROBO_UDP
{
	private:
		static constexpr auto TAG = "ROBO_UDP";
		int m_server_socket{-1};
		esp_ip4_addr_t m_remote_IP{};
		uint16_t m_remote_port{};
	public:
		ROBO_UDP(const ROBO_UDP&) = delete;
		ROBO_UDP& operator=(const ROBO_UDP&) = delete;
		ROBO_UDP() = default;
		ssize_t receive(uint8_t* buffer, const size_t size);
		esp_ip4_addr_t remote_IP() const;
		uint16_t remote_port() const;
		ssize_t send(const esp_ip4_addr_t esp_ip4_addr, const uint16_t port, const uint8_t* buffer, const size_t length);
		bool start(const esp_ip4_addr_t esp_ip4_addr, const uint16_t port);
		bool start(const uint16_t port);
		void stop();
		~ROBO_UDP();
};
