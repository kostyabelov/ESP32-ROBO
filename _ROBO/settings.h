#pragma once

#include <vector>
#include <string>
#include <esp_log.h>
#include "_ROBO/base_thread.h"
#include "_ROBO/NVS_storage.h"

class ROBO_settings: public ROBO_base_thread
{
	public:
		static constexpr auto TOGGLE = 2;
		static constexpr auto MIN_PORT = 0;
		static constexpr auto MAX_PORT = 65535;
		struct NTP
		{
			static constexpr auto DEFAULT_REQUEST_INTERVAL = 720;
			static constexpr auto MAXIMAL_REQUEST_INTERVAL = 1440;
			static constexpr auto MINIMAL_RETRY_INTERVAL = 10;
			static constexpr auto MAXIMAL_RETRY_INTERVAL = 60;
		};
	protected:
		using checksum_t = uint16_t;
		struct __data_item
		{
			int m_size;
			uint8_t* m_data;
		};
		void set_changed(const bool changed);
		void set_changed(const bool changed, ROBO_flag& flag);
		bool toggle(const int state, const bool current);
		void zero_strncpy(const std::string& source, char* buffer, const uint32_t size);
		void add_data_item(const __data_item& data_item)
		{
			m_data_items.push_back(data_item);
		}
		virtual void correct_data();
	private:
		static constexpr auto TAG = "ROBO_settings";
		static constexpr auto NVRAM_OFFSET = 0;
		static constexpr auto RETRY_TIMEOUT = 1000;
		ROBO_NVS_storage& m_NVS_storage;
		std::vector<__data_item> m_data_items;
		size_t m_bank_size{0};
		std::vector<uint8_t> m_bank;
		bool m_write_started{false};
		ROBO_timer::tick_t m_write_retry_at{};
		enum class __tasks
		{
			IDLE,
			BANK_1,
			BANK_2
		};
		__tasks m_task{__tasks::IDLE};
		bool m_RESET{false};
		checksum_t calculate_checksum(const uint8_t* bank) const;
		void clear();
		struct __data
		{
			struct DEFAULTS
			{
				static constexpr auto DEVICE_NAME = "ROBOINIT";
				static constexpr auto WIFI_SSID = "ROBOINIT";
				static constexpr auto WIFI_PASSWORD = "12345678";
				static constexpr auto UPDATE_HOST = "";
				static constexpr auto UPDATE_PORT = 80;
				static constexpr auto UPDATE_BINARY = "";
				static constexpr auto MQTT_HOST = "";
				static constexpr auto MQTT_PORT = 1883;
				static constexpr auto NTP_HOST = "ru.pool.ntp.org";
				static constexpr auto NTP_SECONDARY_HOST = "time.google.com";
				static constexpr auto TZ = "MSK-3";
			};
			struct SIZES
			{
				static constexpr auto DEVICE_NAME = 32;
				static constexpr auto DEVICE_PASSWORD = 16;
				static constexpr auto WIFI_SSID = 32;
				static constexpr auto WIFI_PASSWORD = 16;
				static constexpr auto UPDATE_HOST = 64;
				static constexpr auto UPDATE_BINARY = 32;
				static constexpr auto MQTT_HOST = 64;
				static constexpr auto MQTT_LOGIN = 16;
				static constexpr auto MQTT_PASSWORD = 16;
				static constexpr auto MQTT_ID = 16;
				static constexpr auto MQTT_SITE = 16;
				static constexpr auto MQTT_UNIT = 16;
				static constexpr auto NTP_HOST = 64;
				static constexpr auto TZ = 32;
			};
			char m_device_name[SIZES::DEVICE_NAME];
			char m_device_password[SIZES::DEVICE_PASSWORD];
			char m_WIFI_SSID[SIZES::WIFI_SSID];
			char m_WIFI_password[SIZES::WIFI_PASSWORD];
			char m_update_host[SIZES::UPDATE_HOST];
			uint16_t m_update_port;
			char m_update_binary[SIZES::UPDATE_BINARY];
			char m_MQTT_host[SIZES::MQTT_HOST];
			uint16_t m_MQTT_port;
			char m_MQTT_login[SIZES::MQTT_LOGIN];
			char m_MQTT_password[SIZES::MQTT_PASSWORD];
			char m_MQTT_ID[SIZES::MQTT_ID];
			char m_MQTT_site[SIZES::MQTT_SITE];
			char m_MQTT_unit[SIZES::MQTT_UNIT];
			char m_NTP_host[SIZES::NTP_HOST];
			char m_NTP_secondary_host[SIZES::NTP_HOST];
			char m_TZ[SIZES::TZ];
			uint16_t m_NTP_request_interval;
			uint8_t m_NTP_retry_interval;
			bool m_tabulation;
		} m_data{};
		void correct_device_name();
		void correct_WIFI_SSID();
		void correct_WIFI_password();
		void correct_update_host();
		void correct_update_port();
		void correct_update_binary();
		void correct_MQTT_host();
		void correct_MQTT_port();
		void correct_NTP_host();
		void correct_NTP_secondary_host();
		void correct_NTP_request_interval();
		void correct_NTP_retry_interval();
		void correct_TZ();
		esp_err_t read_bank(const int bank, uint8_t* data);
	public:
		std::string device_name();
		void set_device_name(const std::string& device_name);
		static constexpr auto DEVICE_PASSWORD_MAX_LENGTH = __data::SIZES::DEVICE_PASSWORD - 1;
		std::string device_password();
		void set_device_password(const std::string& device_password);
		static constexpr auto WIFI_SSID_MAX_LENGTH = __data::SIZES::WIFI_SSID - 1;
		static constexpr auto WIFI_PASSWORD_MIN_LENGTH = 8;
		static constexpr auto WIFI_PASSWORD_MAX_LENGTH = __data::SIZES::WIFI_PASSWORD - 1;
		std::string WIFI_SSID();
		void set_WIFI_SSID(const std::string& WIFI_SSID);
		std::string WIFI_password();
		void set_WIFI_password(const std::string& WIFI_password);
		std::string update_host();
		void set_update_host(const std::string& update_host);
		uint16_t update_port();
		void set_update_port(const uint16_t update_port);
		std::string update_binary();
		void set_update_binary(const std::string& update_binary);
		static constexpr auto MQTT_ID_MAX_LENGTH = __data::SIZES::MQTT_ID - 1;
		static constexpr auto MQTT_SITE_MAX_LENGTH = __data::SIZES::MQTT_SITE - 1;
		static constexpr auto MQTT_UNIT_MAX_LENGTH = __data::SIZES::MQTT_UNIT - 1;
		static constexpr auto MQTT_PASSWORD_MAX_LENGTH = __data::SIZES::MQTT_PASSWORD - 1;
		static constexpr auto MQTT_LOGIN_MAX_LENGTH = __data::SIZES::MQTT_LOGIN - 1;
		const char* MQTT_host();
		void set_MQTT_host(const std::string& MQTT_host);
		uint16_t MQTT_port();
		void set_MQTT_port(const uint16_t MQTT_port);
		const char* MQTT_login();
		void set_MQTT_login(const std::string& MQTT_login);
		const char* MQTT_password();
		void set_MQTT_password(const std::string& MQTT_password);
		const char* MQTT_ID();
		void set_MQTT_ID(const std::string& MQTT_ID);
		std::string MQTT_site();
		void set_MQTT_site(const std::string& MQTT_site);
		std::string MQTT_unit();
		void set_MQTT_unit(const std::string& MQTT_unit);
		std::string NTP_host();
		void set_NTP_host(const std::string& NTP_host);
		std::string NTP_secondary_host();
		void set_NTP_secondary_host(const std::string& NTP_host);
		uint16_t NTP_request_interval();
		void set_NTP_request_interval(const uint16_t NTP_request_interval);
		uint8_t NTP_retry_interval();
		void set_NTP_retry_interval(const uint8_t NTP_retry_interval);
		std::string TZ();
		void set_TZ(const std::string& TZ);
		bool tabulation();
		void set_tabulation(const bool tabulation);
		inline bool idle() const
		{
			return __tasks::IDLE == m_task;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		void set_RESET(const bool RESET);
		esp_err_t read();
		void write();
		ROBO_settings(ROBO_NVS_storage& NVS_storage):
			ROBO_base_thread(),
			m_NVS_storage(NVS_storage)
		{
			add_data_item({sizeof(m_data), reinterpret_cast<uint8_t*>(&m_data)});
		}
};
