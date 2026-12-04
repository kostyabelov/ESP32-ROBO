#include "DNS.h"
#include "lwip/dns.h"
#include "lwip/tcpip.h"

ROBO_DNS::ROBO_DNS()
{
	resolve_queue_handle_ = xQueueCreate(1, sizeof(__resolve_data));
}

void ROBO_DNS::callback(const char*, const ip_addr_t* ip_addr, void* arg)
{
	auto* const DNS = static_cast<ROBO_DNS*>(arg);
	if (DNS->resolve_queue_handle_ == nullptr)
	{
		return;
	}
	__resolve_data resolve_data{};
	resolve_data.state_ = __resolve_state::FAILED;
	if (ip_addr != nullptr)
	{
		resolve_data.ip_addr_ = *ip_addr;
		resolve_data.state_ = __resolve_state::RESOLVED;
	}
	xQueueOverwrite(DNS->resolve_queue_handle_, &resolve_data);
}

void ROBO_DNS::resolve_on_tcpip(void* arg)
{
	auto* const dns = static_cast<ROBO_DNS*>(arg);
	ip_addr_t ip_addr{};
	const err_t err = dns_gethostbyname_addrtype(dns->hostname_.c_str(), &ip_addr, callback, dns, LWIP_DNS_ADDRTYPE_IPV4);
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
	if (resolve_queue_handle_ == nullptr)
	{
		return;
	}
	hostname_ = name;
	if (tcpip_try_callback(resolve_on_tcpip, this) != ERR_OK)
	{
		callback(nullptr, nullptr, this);
	}
}

ROBO_DNS::__resolve_state ROBO_DNS::state(ip_addr_t &ip_addr)
{
	if (resolve_queue_handle_ == nullptr)
	{
		return __resolve_state::FAILED;
	}
	if (xQueueReceive(resolve_queue_handle_, &resolve_data_, 0) != pdTRUE)
	{
		return __resolve_state::PENDING;
	}
	if (resolve_data_.state_ == __resolve_state::RESOLVED)
	{
		ip_addr = resolve_data_.ip_addr_;
	}
	return resolve_data_.state_;
}
