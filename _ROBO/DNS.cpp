#include "DNS.h"
#include "lwip/dns.h"
#include "lwip/tcpip.h"

ROBO_DNS::ROBO_DNS()
{
	m_resolve_queue_handle = xQueueCreate(1, sizeof(__resolve_data));
}

void ROBO_DNS::callback(const char*, const ip_addr_t* ip_addr, void* arg)
{
	auto* const DNS = static_cast<ROBO_DNS*>(arg);
	if (DNS->m_resolve_queue_handle == nullptr)
	{
		return;
	}
	__resolve_data resolve_data{};
	resolve_data.m_state = __resolve_state::FAILED;
	if (ip_addr != nullptr)
	{
		resolve_data.m_ip_addr = *ip_addr;
		resolve_data.m_state = __resolve_state::RESOLVED;
	}
	xQueueOverwrite(DNS->m_resolve_queue_handle, &resolve_data);
}

void ROBO_DNS::resolve_on_tcpip(void* arg)
{
	auto* const dns = static_cast<ROBO_DNS*>(arg);
	ip_addr_t ip_addr{};
	const err_t err = dns_gethostbyname_addrtype(dns->m_hostname.c_str(), &ip_addr, callback, dns, LWIP_DNS_ADDRTYPE_IPV4);
	if (err == ERR_OK)
	{
		callback(nullptr, &ip_addr, dns);
	}
	else if (err != ERR_INPROGRESS)
	{
		callback(nullptr, nullptr, dns);
	}
}

void ROBO_DNS::resolve(const std::string &name)
{
	if (m_resolve_queue_handle == nullptr)
	{
		return;
	}
	m_hostname = name;
	if (tcpip_try_callback(resolve_on_tcpip, this) != ERR_OK)
	{
		callback(nullptr, nullptr, this);
	}
}

ROBO_DNS::__resolve_state ROBO_DNS::state(ip_addr_t &ip_addr)
{
	if (m_resolve_queue_handle == nullptr)
	{
		return __resolve_state::FAILED;
	}
	if (xQueueReceive(m_resolve_queue_handle, &m_resolve_data, 0) != pdTRUE)
	{
		return __resolve_state::PENDING;
	}
	if (m_resolve_data.m_state == __resolve_state::RESOLVED)
	{
		ip_addr = m_resolve_data.m_ip_addr;
	}
	return m_resolve_data.m_state;
}
