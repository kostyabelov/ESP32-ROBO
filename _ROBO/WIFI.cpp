#include "WIFI.h"
#include <algorithm>
#include <cstring>
#include <esp_wifi.h>
#include "lwip/dns.h"
#include <mdns.h>
#include <esp_log.h>

namespace ROBO_WIFI_device
{
	static esp_event_handler_instance_t _instance_any_id = {};
	static esp_event_handler_instance_t _instance_got_ip = {};
	static esp_netif_t* _esp_netif{};
	static EventGroupHandle_t _event_group{};
	static void event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
	{
		if (WIFI_EVENT == event_base)
		{
			if (WIFI_EVENT_STA_START == event_id)
			{
				if (const esp_err_t err = esp_wifi_connect(); err != ESP_OK)
				{
					ESP_LOGW(__TAG, "Connect failed: %s", esp_err_to_name(err));
				}
				return;
			}
			if (WIFI_EVENT_STA_CONNECTED == event_id)
			{
				return;
			}
			if (WIFI_EVENT_STA_DISCONNECTED == event_id)
			{
				xEventGroupClearBits(_event_group, __BIT_connected);
				if (const esp_err_t err = esp_wifi_connect(); err != ESP_OK)
				{
					ESP_LOGW(__TAG, "Connect failed: %s", esp_err_to_name(err));
				}
				return;
			}
			return;
		}
		if (IP_EVENT == event_base)
		{
			if (IP_EVENT_STA_GOT_IP == event_id)
			{
				xEventGroupSetBits(_event_group, __BIT_connected);
				return;
			}
			return;
		}
	}
	void connect(const std::string& SSID, const std::string& password, const std::string& hostname)
	{
		_event_group = xEventGroupCreate();
		ESP_ERROR_CHECK(_event_group != nullptr ? ESP_OK : ESP_ERR_NO_MEM);
		ESP_ERROR_CHECK(esp_netif_init());
		ESP_ERROR_CHECK(esp_event_loop_create_default());
		// mDNS
		ESP_ERROR_CHECK(mdns_init());
		ESP_ERROR_CHECK(mdns_hostname_set(hostname.c_str()));
		_esp_netif = esp_netif_create_default_wifi_sta();
		ESP_ERROR_CHECK(_esp_netif != nullptr ? ESP_OK : ESP_ERR_NO_MEM);
		wifi_init_config_t wifi_init_config = WIFI_INIT_CONFIG_DEFAULT();
		ESP_ERROR_CHECK(esp_wifi_init(&wifi_init_config));
		ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
		ESP_ERROR_CHECK(esp_wifi_set_ps(WIFI_PS_NONE));
		ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL, &_instance_any_id));
		ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL, &_instance_got_ip));
		wifi_config_t wifi_config{};
		std::memcpy(wifi_config.sta.ssid, SSID.data(),
			std::min(SSID.size(), sizeof(wifi_config.sta.ssid) - 1));
		std::memcpy(wifi_config.sta.password, password.data(),
			std::min(password.size(), sizeof(wifi_config.sta.password) - 1));
		wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA_WPA2_PSK;
		ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
		ESP_ERROR_CHECK(esp_wifi_start());
	}
	void reconnect()
	{
		ESP_ERROR_CHECK(esp_wifi_disconnect());
		ESP_ERROR_CHECK(esp_wifi_connect());
	}
	bool connected()
	{
		return (xEventGroupGetBits(_event_group) & __BIT_connected) != 0;
	}
	esp_ip4_addr_t DNSIP()
	{
		static constexpr auto __DNS_no = 0;
		const ip_addr_t* ip_addr = dns_getserver(__DNS_no);
		return { .addr = ip_addr->u_addr.ip4.addr };
	}
	esp_ip4_addr_t gatewayIP()
	{
		esp_netif_ip_info_t esp_netif_ip_info;
		memset(&esp_netif_ip_info, 0, sizeof(esp_netif_ip_info));
		if (esp_netif_get_ip_info(_esp_netif, &esp_netif_ip_info) == ESP_OK)
		{
			return esp_netif_ip_info.gw;
		}
		return { .addr = 0 };
	}
	esp_ip4_addr_t IP()
	{
		esp_netif_ip_info_t esp_netif_ip_info;
		memset(&esp_netif_ip_info, 0, sizeof(esp_netif_ip_info));
		if (esp_netif_get_ip_info(_esp_netif, &esp_netif_ip_info) == ESP_OK)
		{
			return esp_netif_ip_info.ip;
		}
		return { .addr = 0 };
	}
	std::string MAC_address()
	{
		static constexpr auto __MAC_cstr_size = 18;
		uint8_t MAC[6] = {0};
		char MAC_cstr[__MAC_cstr_size] = {0};
		if (esp_wifi_get_mac(WIFI_IF_STA, MAC) != ESP_OK)
		{
			return std::string();
		}
		snprintf(MAC_cstr, __MAC_cstr_size, "%02X:%02X:%02X:%02X:%02X:%02X", MAC[0], MAC[1], MAC[2], MAC[3], MAC[4], MAC[5]);
		return MAC_cstr;
	}
	esp_ip4_addr_t netmask()
	{
		esp_netif_ip_info_t esp_netif_ip_info;
		memset(&esp_netif_ip_info, 0, sizeof(esp_netif_ip_info));
		if (esp_netif_get_ip_info(_esp_netif, &esp_netif_ip_info) == ESP_OK)
		{
			return esp_netif_ip_info.netmask;
		}
		return { .addr = 0 };
	}
	std::string SSID()
	{
		wifi_ap_record_t wifi_ap_record;
		if (esp_wifi_sta_get_ap_info(&wifi_ap_record) == ESP_OK)
		{
			return reinterpret_cast<const char*>(wifi_ap_record.ssid);
		}
		return std::string();
	}
	int RSSI()
	{
		wifi_ap_record_t wifi_ap_record;
		if (esp_wifi_sta_get_ap_info(&wifi_ap_record) == ESP_OK)
		{
			return wifi_ap_record.rssi;
		}
		return -127;
	}
}

void ROBO_WIFI::set_connected(const bool connected)
{
	if (_connected != connected)
	{
		set_ready();
	}
	_connected = connected;
}

esp_err_t ROBO_WIFI::initialize()
{
	ROBO_WIFI_device::connect(_settings.WIFI_SSID(), _settings.WIFI_password(), _settings.device_name());
	set_connected(ROBO_WIFI_device::connected());
	return ESP_OK;
}

void ROBO_WIFI::process_raw()
{
    set_connected(ROBO_WIFI_device::connected());
}
