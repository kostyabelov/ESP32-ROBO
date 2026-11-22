#include "DNS.h"
#include "lwip/dns.h"

ROBO_DNS::ROBO_DNS()
{
	_resolve_queue_handle = xQueueCreate(1, sizeof(__resolve_data));
}

void ROBO_DNS::callback(const char* name, const ip_addr_t* ip_addr, void* arg)
{
	auto* DNS = static_cast<ROBO_DNS*>(arg);
	if (DNS->_resolve_queue_handle == nullptr)
	{
		return;
	}
	__resolve_data resolve_data = {};
	resolve_data._state = __resolve_state::failed;
	if (ip_addr != nullptr)
	{
		resolve_data._ip_addr = *ip_addr;
		resolve_data._state = __resolve_state::resolved;
	}
	xQueueOverwrite(DNS->_resolve_queue_handle, &resolve_data);
}

void ROBO_DNS::resolve(const std::string &name)
{
	if (_resolve_queue_handle == nullptr)
	{
		return;
	}
	ip_addr_t ip_addr;
	esp_err_t err = dns_gethostbyname(name.c_str(), &ip_addr, callback, this);
	if (err == ERR_OK)
	{
		callback(name.c_str(), &ip_addr, this);
		return;
	}
	if (err == ERR_INPROGRESS)
	{
		return;
	}
	callback(name.c_str(), nullptr, this);
}

ROBO_DNS::__resolve_state ROBO_DNS::state(ip_addr_t &ip_addr)
{
	if (_resolve_queue_handle == nullptr)
	{
		return __resolve_state::failed;
	}
	if (xQueueReceive(_resolve_queue_handle, &_resolve_data, 0) != pdTRUE)
	{
		return __resolve_state::pending;
	}
	if (_resolve_data._state == __resolve_state::resolved)
	{
		ip_addr = _resolve_data._ip_addr;
	}
	return _resolve_data._state;
}
