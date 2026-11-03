#pragma once

#include <string>
#include <esp_netif.h>
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include "thread.h"
#include "settings.h"

namespace ROBO_WIFI_device
{
	static constexpr auto __TAG = "ROBO_WIFI_device";
	static constexpr EventBits_t __BIT_connected = BIT0;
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

class ROBO_WIFI: public ROBO_thread
{
	private:
		bool _connected = {false};
		void set_connected(const bool connected);
	public:
		bool get_connected() const
		{
			return _connected;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_WIFI(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
