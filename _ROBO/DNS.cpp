#include "DNS.h"
#include "lwip/dns.h"

void ROBO_DNS::callback(const char* name, const ip_addr_t* ip_addr, void* callback_arg)
{
	__resolve_data* p_resolve_data = (__resolve_data*)callback_arg;
	p_resolve_data->_completed = true;
	if (NULL != ip_addr)
	{
		p_resolve_data->_ip_addr = *ip_addr;
	}
}

void ROBO_DNS::clear()
{
	ip_addr_set_zero(&_resolve_data._ip_addr);
	_resolve_data._completed = false;
}

ROBO_DNS::ROBO_DNS()
{
	clear();
}

bool ROBO_DNS::state(ip_addr_t &ip_addr)
{
	if (_resolve_data._completed)
	{
		ip_addr = _resolve_data._ip_addr;
	}
	return _resolve_data._completed;
}

void ROBO_DNS::resolve(const std::string name)
{
	ip_addr_t ip_addr;
	clear();
	if (dns_gethostbyname(name.c_str(), &ip_addr, callback, &_resolve_data) == ERR_OK)
	{
		callback(name.c_str(), &ip_addr, &_resolve_data);
	}
}
