#pragma once

#include <string>
#include "lwip/ip_addr.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

class ROBO_DNS
{
	public:
		enum class e_resolve_state
		{
			PENDING,
			RESOLVED,
			FAILED
		};
	private:
		struct s_resolve_data
		{
			ip_addr_t m_ip_addr{};
			e_resolve_state m_state{e_resolve_state::FAILED};
		} m_resolve_data;
		std::string m_hostname;
		QueueHandle_t m_resolve_queue_handle{};
		static void callback(const char* name, const ip_addr_t* ip_addr, void* arg);
		static void resolve_on_tcpip(void* arg);
	public:
		ROBO_DNS(const ROBO_DNS&) = delete;
		ROBO_DNS& operator=(const ROBO_DNS&) = delete;
		ROBO_DNS();
		e_resolve_state state(ip_addr_t &ip_addr);
		void resolve(const std::string &name);
};
