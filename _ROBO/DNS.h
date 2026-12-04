#pragma once

#include <string>
#include "lwip/ip_addr.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

class ROBO_DNS
{
	public:
		enum class resolve_state
		{
			PENDING,
			RESOLVED,
			FAILED
		};
	private:
		struct __resolve_data
		{
			ip_addr_t m_ip_addr{};
			resolve_state m_state{resolve_state::FAILED};
		} m_resolve_data;
		std::string m_hostname;
		QueueHandle_t m_resolve_queue_handle{};
		static void callback(const char* name, const ip_addr_t* ip_addr, void* arg);
		static void resolve_on_tcpip(void* arg);
	public:
		ROBO_DNS(const ROBO_DNS&) = delete;
		ROBO_DNS& operator=(const ROBO_DNS&) = delete;
		ROBO_DNS();
		resolve_state state(ip_addr_t &ip_addr);
		void resolve(const std::string &name);
};
