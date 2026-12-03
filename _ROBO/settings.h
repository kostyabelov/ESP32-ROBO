#pragma once

#include <vector>
#include <string>
#include <esp_log.h>
#include "_ROBO/base_thread.h"
#include "_ROBO/NVS_storage.h"

class ROBO_settings: public ROBO_base_thread
{
	public:
		static constexpr auto __toggle = 2;
		static constexpr auto __min_port = 0;
		static constexpr auto __max_port = 65535;
		struct __NTP
		{
			static constexpr auto default_request_interval = 720;
			static constexpr auto maximal_request_interval = 1440;
			static constexpr auto minimal_retry_interval = 10;
			static constexpr auto maximal_retry_interval = 60;
		};
	protected:
		using __type_checksum = uint16_t;
		struct __data_item
		{
			int _size;
			uint8_t* _data;
		};
		void set_changed(const bool changed);
		void set_changed(const bool changed, ROBO_flag& flag);
		bool toggle(const int state, const bool current);
		void zero_strncpy(const std::string& source, char* buffer, const uint32_t size);
		void add_data_item(const __data_item& data_item)
		{
			_data_items.push_back(data_item);
		}
		virtual void correct_data();
	private:
		static constexpr auto __TAG = "ROBO_settings";
		static constexpr auto __NVRAM_offset = 0;
		static constexpr auto __retry_timeout = 1000;
		ROBO_NVS_storage& _NVS_storage;
		std::vector<__data_item> _data_items;
		size_t _bank_size{0};
		std::vector<uint8_t> _bank;
		bool _write_started{false};
		ROBO_timer::__type _write_retry_at{};
		enum class __tasks
		{
			idle,
			bank_1,
			bank_2
		};
		__tasks _task{__tasks::idle};
		bool _RESET{false};
		__type_checksum calculate_checksum(const uint8_t* bank) const;
		void clear();
		struct __data
		{
			struct defaults
			{
				static constexpr auto device_name = "ROBOINIT";
				static constexpr auto WIFI_SSID = "ROBOINIT";
				static constexpr auto WIFI_password = "12345678";
				static constexpr auto update_host = "";
				static constexpr auto update_port = 80;
				static constexpr auto update_binary = "";
				static constexpr auto MQTT_host = "";
				static constexpr auto MQTT_port = 1883;
				static constexpr auto NTP_host = "ru.pool.ntp.org";
				static constexpr auto NTP_secondary_host = "time.google.com";
				static constexpr auto TZ = "MSK-3";
			};
			struct sizes
			{
				static constexpr auto device_name = 32;
				static constexpr auto device_password = 16;
				static constexpr auto WIFI_SSID = 32;
				static constexpr auto WIFI_password = 16;
				static constexpr auto update_host = 64;
				static constexpr auto update_binary = 32;
				static constexpr auto MQTT_host = 64;
				static constexpr auto MQTT_login = 16;
				static constexpr auto MQTT_password = 16;
				static constexpr auto MQTT_ID = 16;
				static constexpr auto MQTT_site = 16;
				static constexpr auto MQTT_unit = 16;
				static constexpr auto NTP_host = 64;
				static constexpr auto TZ = 32;
			};
			char _device_name[sizes::device_name];
			char _device_password[sizes::device_password];
			char _WIFI_SSID[sizes::WIFI_SSID];
			char _WIFI_password[sizes::WIFI_password];
			char _update_host[sizes::update_host];
			uint16_t _update_port;
			char _update_binary[sizes::update_binary];
			char _MQTT_host[sizes::MQTT_host];
			uint16_t _MQTT_port;
			char _MQTT_login[sizes::MQTT_login];
			char _MQTT_password[sizes::MQTT_password];
			char _MQTT_ID[sizes::MQTT_ID];
			char _MQTT_site[sizes::MQTT_site];
			char _MQTT_unit[sizes::MQTT_unit];
			char _NTP_host[sizes::NTP_host];
			char _NTP_secondary_host[sizes::NTP_host];
			char _TZ[sizes::TZ];
			uint16_t _NTP_request_interval;
			uint8_t _NTP_retry_interval;
			bool _tabulation;
		} _data{};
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
		static constexpr auto __device_password_max_length = __data::sizes::device_password - 1;
		std::string device_password();
		void set_device_password(const std::string& device_password);
		static constexpr auto __WIFI_SSID_max_length = __data::sizes::WIFI_SSID - 1;
		static constexpr auto __WIFI_password_min_length = 8;
		static constexpr auto __WIFI_password_max_length = __data::sizes::WIFI_password - 1;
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
		static constexpr auto __MQTT_ID_max_length = __data::sizes::MQTT_ID - 1;
		static constexpr auto __MQTT_site_max_length = __data::sizes::MQTT_site - 1;
		static constexpr auto __MQTT_unit_max_length = __data::sizes::MQTT_unit - 1;
		static constexpr auto __MQTT_password_max_length = __data::sizes::MQTT_password - 1;
		static constexpr auto __MQTT_login_max_length = __data::sizes::MQTT_login - 1;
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
			return __tasks::idle == _task;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		void set_RESET(const bool RESET);
		esp_err_t read();
		void write();
		ROBO_settings(ROBO_NVS_storage& NVS_storage):
			ROBO_base_thread(),
			_NVS_storage(NVS_storage)
		{
			add_data_item({sizeof(_data), reinterpret_cast<uint8_t*>(&_data)});
		}
};
