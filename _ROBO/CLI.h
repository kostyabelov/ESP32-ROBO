#pragma once

#include "std.h"
#include "thread.h"
#include "date_time.h"
#include "server.h"
#include "CLI_device.h"

class ROBO_CLI: public ROBO_thread
{
	public:
		static constexpr auto __telnet_port = 23;
	private:
		static constexpr auto __TAG = "ROBO_CLI";
		static constexpr auto __telnet_timeout = 0;
		static constexpr auto __parameter_title_length = 30;
		struct __ROBO
		{
			struct messages
			{
				static constexpr auto need_to_restart = "Warning: need to restart for changes to take affect";
				static constexpr auto NTP_synchronization_forced = "NTP sychronization forced";
			};
			struct commands
			{
				static constexpr auto NTP = "NTP";
				static constexpr auto restart = "RESTART";
				static constexpr auto sh = "SH";
				static constexpr auto set = "SET";
				static constexpr auto update = "UPDATE";
				static constexpr auto exit = "EXIT";
				static constexpr auto quit = "QUIT";
				static constexpr auto MSC = "MSC";
			};
			struct sections
			{
				static constexpr auto system = "SYSTEM";
				static constexpr auto memory = "MEMORY";
				static constexpr auto NVRAM = "NVRAM";
				static constexpr auto WIFI = "WIFI";
				static constexpr auto date_time = "DATETIME";
				static constexpr auto runtime = "RUNTIME";
			};
			struct variables
			{
				static constexpr auto device_name = "DEVICENAME";
				static constexpr auto device_password = "DEVICEPASSWORD";
				static constexpr auto WIFI_SSID = "WIFISSID";
				static constexpr auto WIFI_password = "WIFIPASSWORD";
				static constexpr auto update_host = "UPDATEHOST";
				static constexpr auto update_port = "UPDATEPORT";
				static constexpr auto update_binary = "UPDATEBINARY";
				static constexpr auto MQTT_host = "MQTTHOST";
				static constexpr auto MQTT_port = "MQTTPORT";
				static constexpr auto MQTT_login = "MQTTLOGIN";
				static constexpr auto MQTT_password = "MQTTPASSWORD";
				static constexpr auto MQTT_ID = "MQTTID";
				static constexpr auto MQTT_site = "MQTTSITE";
				static constexpr auto MQTT_unit = "MQTTUNIT";
				static constexpr auto NTP_host = "NTPHOST";
				static constexpr auto NTP_secondary_host = "NTPSECONDARYHOST";
				static constexpr auto NTP_request_interval = "NTPREQUESTINTERVAL";
				static constexpr auto NTP_retry_interval = "NTPRETRYINTERVAL";
				static constexpr auto TZ = "TZ";
				static constexpr auto tabulation = "TABULATION";
			};
			struct titles
			{
				struct system
				{
					static constexpr auto model = "Model";
					static constexpr auto revision = "Revision";
					static constexpr auto cores = "Cores";
					static constexpr auto embedded_flash = "Embedded flash";
					static constexpr auto embedded_PSRAM = "Embedded PSRAM";
					static constexpr auto WiFi_2_4_GHz = "WiFi 2.4GHz";
					static constexpr auto BT = "Bluetooth classic";
					static constexpr auto BLE = "Bluetooth LE";
					static constexpr auto IEEE_802_15_4 = "IEEE 802.15.4";
					static constexpr auto reset_reason = "Reset reason";
					static constexpr auto backtrace = "Backtrace";
				};
				struct memory
				{
					static constexpr auto PSRAM_size = "PSRAM size";
					static constexpr auto PSRAM_heap_size = "PSRAM heap size";
					static constexpr auto DRAM_heap_size = "DRAM heap size";
					static constexpr auto stack_high_water_mark = "Stack high water mark";
				};
				struct NVRAM
				{
					static constexpr auto device_name = "Device name";
					static constexpr auto device_password = "Device password";
					static constexpr auto WIFI_SSID = "WIFI SSID";
					static constexpr auto WIFI_password = "WIFI password";
					static constexpr auto update_host = "Update host";
					static constexpr auto update_port = "Update port";
					static constexpr auto update_binary = "Update binary";
					static constexpr auto MQTT_host = "MQTT host";
					static constexpr auto MQTT_port = "MQTT port";
					static constexpr auto MQTT_login = "MQTT login";
					static constexpr auto MQTT_password = "MQTT password";
					static constexpr auto MQTT_ID = "MQTT ID";
					static constexpr auto MQTT_site = "MQTT site";
					static constexpr auto MQTT_unit = "MQTT unit";
					static constexpr auto NTP_host = "NTP host";
					static constexpr auto NTP_secondary_host = "NTP secondary host";
					static constexpr auto NTP_request_interval = "NTP request interval";
					static constexpr auto NTP_retry_interval = "NTP retry interval";
					static constexpr auto TZ = "TZ";
					static constexpr auto tabulation = "Tabulation";
				};
				struct WIFI
				{
					static constexpr auto status = "Status";
					static constexpr auto SSID = "SSID";
					static constexpr auto RSSI = "RSSI (dBm)";
					static constexpr auto MAC_address = "MAC address";
					static constexpr auto IP_address = "IP adrress";
					static constexpr auto netmask = "Netmask";
					static constexpr auto gateway = "Gateway";
					static constexpr auto DNS = "DNS";
				};
				struct date_time
				{
					static constexpr auto date = "Date";
					static constexpr auto time = "Time";
				};
				struct runtime
				{
					static constexpr auto uptime = "Uptime (sec)";
					static constexpr auto loop = "Loop (us)";
					static constexpr auto debug_value = "Debug value #";
				};
			};
		};
		bool _restart_required = false;
	protected:
		struct __values
		{
			static constexpr std::string connected = "connected";
			static constexpr std::string not_connected = "not connected";
			static constexpr std::string no_data = "no data";
			static constexpr std::string bool_true = "1 (true)";
			static constexpr std::string bool_false = "0 (false)";
		};
		ROBO_CLI_device _CLI_device;
		static ROBO_server _telnet_server;
		void print_section(const std::string& name);
		void print_parameter(const std::string& name, const std::string& value, const bool tabulation = false);
		void print_parameter(const std::string& name, const char* value, const bool tabulation = false);
		void print_parameter(const std::string& name, const __type_int_optional value, const bool tabulation = false);
		void print_parameter(const std::string& name, const __type_float_optional value, const bool tabulation = false);
		void print_parameter(const std::string& name, const float value, const bool tabulation = false);
		void print_parameter_precision_5(const std::string& name, const float value, const bool tabulation = false);
		void print_parameter(const std::string& name, const int value, const bool tabulation = false);
		void print_parameter(const std::string& name, const unsigned int value, const bool tabulation = false);
		void print_parameter(const std::string& name, const long value, const bool tabulation = false);
		void print_parameter(const std::string& name, const unsigned long value, const bool tabulation = false);
		void print_parameter(const std::string& name, const long long value, const bool tabulation = false);
		void print_parameter(const std::string& name, const unsigned long long value, const bool tabulation = false);
		void print_parameter(const std::string& name, const bool value, const bool tabulation = false);
		virtual bool set_parameter(const std::string& name, const std::string& value);
		void message(const std::string& message);
		void message_NTP_synchronization_forced();
		void message_need_to_restart();
		virtual void sh_NVRAM();
		virtual bool sh_section(const std::string& section);
		virtual void sh_sections_override() {}
		virtual bool handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2);
		virtual void welcome_2();
	private:
		void sh_system();
		void sh_memory();
		void sh_WIFI();
		void sh_date_time();
		void sh_runtime();
		void sh_sections();
		void handler_sh();
		void handler_set();
		void set_device_name(const std::string& value);
		void set_device_password(const std::string& value);
		void set_WIFI_SSID(const std::string& value);
		void set_WIFI_password(const std::string& value);
		void set_update_host(const std::string& value);
		bool set_update_port(const std::string& value);
		void set_update_binary(const std::string& value);
		void set_MQTT_host(const std::string& value);
		bool set_MQTT_port(const std::string& value);
		void set_MQTT_login(const std::string& value);
		void set_MQTT_password(const std::string& value);
		void set_MQTT_ID(const std::string& value);
		void set_MQTT_site(const std::string& value);
		void set_MQTT_unit(const std::string& value);
		void set_NTP_host(const std::string& value);
		void set_NTP_secondary_host(const std::string& value);
		bool set_NTP_request_interval(const std::string& value);
		bool set_NTP_retry_interval(const std::string& value);
		void set_TZ(const std::string& value);
		bool set_tabulation(const std::string& value);
		const std::string get_header_value(const std::string& line, const std::string& header) const;
		void FWOTA();
		void welcome();
	public:
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_CLI(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
