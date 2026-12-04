#pragma once

#include <string>
#include "lwip/ip_addr.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

class ROBO_DNS
{
	public:
		enum class __resolve_state
		{
			PENDING,
			RESOLVED,
			FAILED
		};
	private:
		struct __resolve_data
		{
			ip_addr_t ip_addr_{};
			__resolve_state state_{__resolve_state::FAILED};
		} resolve_data_;
		std::string hostname_;
		QueueHandle_t resolve_queue_handle_{};
		static void callback(const char* name, const ip_addr_t* ip_addr, void* arg);
		static void resolve_on_tcpip(void* arg);
	public:
		ROBO_DNS(const ROBO_DNS&) = delete;
		ROBO_DNS& operator=(const ROBO_DNS&) = delete;
		ROBO_DNS();
		__resolve_state state(ip_addr_t &ip_addr);
		void resolve(const std::string &name);
};
