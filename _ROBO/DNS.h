#pragma once

#include <string>
#include "lwip/ip_addr.h"

class ROBO_DNS
{
	private:
		struct __resolve_data
		{
			ip_addr_t _ip_addr;
			bool _completed;
		} _resolve_data;
		static void callback(const char* name, const ip_addr_t* ip_addr, void* callback_arg);
		void clear();
	public:
		ROBO_DNS();
		bool state(ip_addr_t &ip_addr);
		void resolve(const std::string name);
};
