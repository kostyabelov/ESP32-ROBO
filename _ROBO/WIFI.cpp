#include "WIFI.h"
#include <algorithm>
#include <cstring>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include "lwip/dns.h"
#include <mdns.h>
#include "esp.h"
#include <esp_log.h>
#include <cstdio>
#include "log.h"

namespace ROBO_WIFI
{
	static constexpr auto TAG{"ROBO_WIFI"};
	static constexpr EventBits_t BIT_CONNECTED{BIT0};
	static esp_event_handler_instance_t instance_any_id{};
	static esp_event_handler_instance_t instance_any_ip{};
	static esp_netif_t* esp_netif{};
	static EventGroupHandle_t event_group{};
	static void event_handler(void*, esp_event_base_t event_base, int32_t event_id, void*)
	{
		if (WIFI_EVENT == event_base)
		{
			if (WIFI_EVENT_STA_START == event_id)
			{
				if (const esp_err_t err = esp_wifi_connect(); err != ESP_OK)
				{
					ESP_LOGW(TAG, "Connect failed: %s", esp_err_to_name(err));
				}
				return;
			}
			if (WIFI_EVENT_STA_DISCONNECTED == event_id)
			{
				if (xEventGroupClearBits(event_group, BIT_CONNECTED) & BIT_CONNECTED)
				{
					ROBO_log::write("WIFI disconnected", ROBO_log::e_level::WARNING);
				}
				if (const esp_err_t err = esp_wifi_connect(); err != ESP_OK)
				{
					ESP_LOGW(TAG, "Connect failed: %s", esp_err_to_name(err));
				}
				return;
			}
			return;
		}
		if (IP_EVENT == event_base)
		{
			if (IP_EVENT_STA_GOT_IP == event_id)
			{
				if (!(xEventGroupGetBits(event_group) & BIT_CONNECTED))
				{
					ROBO_log::write("WIFI connected");
				}
				xEventGroupSetBits(event_group, BIT_CONNECTED);
				return;
			}
			if (IP_EVENT_STA_LOST_IP == event_id)
			{
				if (xEventGroupClearBits(event_group, BIT_CONNECTED) & BIT_CONNECTED)
				{
					ROBO_log::write("WIFI lost IP", ROBO_log::e_level::WARNING);
				}
				return;
			}
			return;
		}
	}
	void connect(const std::string& SSID, const std::string& password, const std::string& hostname)
	{
		event_group = xEventGroupCreate();
		ROBO_ERROR_CHECK(event_group != nullptr ? ESP_OK : ESP_ERR_NO_MEM);
		ROBO_ERROR_CHECK(esp_netif_init());
		ROBO_ERROR_CHECK(esp_event_loop_create_default());
		// mDNS
		ROBO_ERROR_CHECK(mdns_init());
		ROBO_ERROR_CHECK(mdns_hostname_set(hostname.c_str()));
		esp_netif = esp_netif_create_default_wifi_sta();
		ROBO_ERROR_CHECK(esp_netif != nullptr ? ESP_OK : ESP_ERR_NO_MEM);
		wifi_init_config_t wifi_init_config = WIFI_INIT_CONFIG_DEFAULT();
		ROBO_ERROR_CHECK(esp_wifi_init(&wifi_init_config));
		ROBO_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
		ROBO_ERROR_CHECK(esp_wifi_set_ps(WIFI_PS_NONE));
		ROBO_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, nullptr, &instance_any_id));
		ROBO_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, ESP_EVENT_ANY_ID, &event_handler, nullptr, &instance_any_ip));
		wifi_config_t wifi_config{};
		std::memcpy(wifi_config.sta.ssid, SSID.data(), std::min(SSID.size(), sizeof(wifi_config.sta.ssid)));
		std::memcpy(wifi_config.sta.password, password.data(), std::min(password.size(), sizeof(wifi_config.sta.password) - 1));
		wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA_WPA2_PSK;
		ROBO_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
		ROBO_ERROR_CHECK(esp_wifi_start());
	}
	void reconnect()
	{
		ROBO_ERROR_CHECK(esp_wifi_disconnect());
		ROBO_ERROR_CHECK(esp_wifi_connect());
	}
	bool connected()
	{
		return event_group != nullptr && (xEventGroupGetBits(event_group) & BIT_CONNECTED) != 0;
	}
	esp_ip4_addr_t DNSIP()
	{
		static constexpr auto DNS_NO{0};
		const ip_addr_t* ip_addr = dns_getserver(DNS_NO);

		if (ip_addr != nullptr && IP_IS_V4(ip_addr))
		{
			return { .addr = ip_2_ip4(ip_addr)->addr };
		}

		return { .addr = 0 };
	}
	esp_ip4_addr_t gatewayIP()
	{
		esp_netif_ip_info_t esp_netif_ip_info{};
		if (esp_netif_get_ip_info(esp_netif, &esp_netif_ip_info) == ESP_OK)
		{
			return esp_netif_ip_info.gw;
		}
		return { .addr = 0 };
	}
	esp_ip4_addr_t IP()
	{
		esp_netif_ip_info_t esp_netif_ip_info{};
		if (esp_netif_get_ip_info(esp_netif, &esp_netif_ip_info) == ESP_OK)
		{
			return esp_netif_ip_info.ip;
		}
		return { .addr = 0 };
	}
	std::string MAC_address()
	{
		static constexpr auto MAC_CSTR_SIZE{18};
		uint8_t MAC[6]{0};
		char MAC_cstr[MAC_CSTR_SIZE]{0};
		if (esp_wifi_get_mac(WIFI_IF_STA, MAC) != ESP_OK)
		{
			return std::string();
		}
		snprintf(MAC_cstr, MAC_CSTR_SIZE, "%02X:%02X:%02X:%02X:%02X:%02X", MAC[0], MAC[1], MAC[2], MAC[3], MAC[4], MAC[5]);
		return MAC_cstr;
	}
	esp_ip4_addr_t netmask()
	{
		esp_netif_ip_info_t esp_netif_ip_info{};
		if (esp_netif_get_ip_info(esp_netif, &esp_netif_ip_info) == ESP_OK)
		{
			return esp_netif_ip_info.netmask;
		}
		return { .addr = 0 };
	}
	std::string SSID()
	{
		wifi_ap_record_t wifi_ap_record{};
		if (esp_wifi_sta_get_ap_info(&wifi_ap_record) == ESP_OK)
		{
			return reinterpret_cast<const char*>(wifi_ap_record.ssid);
		}
		return std::string();
	}
	int RSSI()
	{
		wifi_ap_record_t wifi_ap_record{};
		if (esp_wifi_sta_get_ap_info(&wifi_ap_record) == ESP_OK)
		{
			return wifi_ap_record.rssi;
		}
		return -127;
	}
}
