#pragma once

#include <string>
#include <esp_netif.h>

namespace ROBO_WIFI
{
	void connect(const std::string& SSID, const std::string& password, const std::string& hostname);
	void reconnect();
	bool connected();
	esp_ip4_addr_t DNSIP();
	esp_ip4_addr_t gatewayIP();
	esp_ip4_addr_t IP();
	std::string MAC_address(); 
	esp_ip4_addr_t netmask();
	int RSSI();
	std::string SSID();
}
