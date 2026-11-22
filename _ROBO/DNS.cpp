#include "DNS.h"
#include "lwip/dns.h"

void ROBO_DNS::callback(const char* name, const ip_addr_t* ip_addr, void* callback_arg)
{
	__resolve_data* p_resolve_data = (__resolve_data*)callback_arg;
	if (NULL != ip_addr)
	{
		p_resolve_data->_ip_addr = *ip_addr;
		p_resolve_data->_state = __resolve_state::failed;
		return;
	}
	p_resolve_data->_state = __resolve_state::resolved;
}

void ROBO_DNS::clear()
{
	ip_addr_set_zero(&_resolve_data._ip_addr);
	_resolve_data._state = __resolve_state::pending;
}

ROBO_DNS::ROBO_DNS()
{
	clear();
}

ROBO_DNS::__resolve_state ROBO_DNS::state(ip_addr_t &ip_addr)
{
	if (_resolve_data._state == __resolve_state::resolved)
	{
		ip_addr = _resolve_data._ip_addr;
	}
	return _resolve_data._state;
}

void ROBO_DNS::resolve(const std::string &name)
{
	ip_addr_t ip_addr;
	clear();
	esp_err_t err = dns_gethostbyname(name.c_str(), &ip_addr, callback, &_resolve_data);
	if (err == ERR_OK)
	{
		callback(name.c_str(), &ip_addr, &_resolve_data);
		_resolve_data._state = __resolve_state::resolved;
		return;
	}
	if (err == ERR_INPROGRESS)
	{
		return;
	}
	_resolve_data._state = __resolve_state::failed;
}
