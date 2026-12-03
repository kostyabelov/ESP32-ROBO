#pragma once

#include "std.h"
#include "thread.h"
#include "date_time.h"
#include "server.h"
#include "CLI_device.h"

class ROBO_CLI: public ROBO_thread
{
	public:
		static constexpr auto TELNET_PORT = 23;
	private:
		static constexpr auto TAG = "ROBO_CLI";
		static constexpr auto TELNET_TIMEOUT = 0;
		static constexpr auto PARAMETER_TITLE_LENGTH = 30;
		struct robo_t
		{
			struct messages
			{
				static constexpr auto NEED_TO_RESTART = "Warning: need to restart for changes to take affect";
				static constexpr auto NTP_SYNCHRONIZATION_FORCED = "NTP sychronization forced";
			};
			struct commands
			{
				static constexpr auto NTP = "NTP";
				static constexpr auto RESTART = "RESTART";
				static constexpr auto SH = "SH";
				static constexpr auto SET = "SET";
				static constexpr auto UPDATE = "UPDATE";
				static constexpr auto EXIT = "EXIT";
				static constexpr auto QUIT = "QUIT";
				static constexpr auto MSC = "MSC";
			};
			struct sections
			{
				static constexpr auto SYSTEM = "SYSTEM";
				static constexpr auto MEMORY = "MEMORY";
				static constexpr auto NVRAM = "NVRAM";
				static constexpr auto WIFI = "WIFI";
				static constexpr auto DATE_TIME = "DATETIME";
				static constexpr auto RUNTIME = "RUNTIME";
			};
			struct variables
			{
				static constexpr auto DEVICE_NAME = "DEVICENAME";
				static constexpr auto DEVICE_PASSWORD = "DEVICEPASSWORD";
				static constexpr auto WIFI_SSID = "WIFISSID";
				static constexpr auto WIFI_PASSWORD = "WIFIPASSWORD";
				static constexpr auto UPDATE_HOST = "UPDATEHOST";
				static constexpr auto UPDATE_PORT = "UPDATEPORT";
				static constexpr auto UPDATE_BINARY = "UPDATEBINARY";
				static constexpr auto MQTT_HOST = "MQTTHOST";
				static constexpr auto MQTT_PORT = "MQTTPORT";
				static constexpr auto MQTT_LOGIN = "MQTTLOGIN";
				static constexpr auto MQTT_PASSWORD = "MQTTPASSWORD";
				static constexpr auto MQTT_ID = "MQTTID";
				static constexpr auto MQTT_SITE = "MQTTSITE";
				static constexpr auto MQTT_UNIT = "MQTTUNIT";
				static constexpr auto NTP_HOST = "NTPHOST";
				static constexpr auto NTP_SECONDARY_HOST = "NTPSECONDARYHOST";
				static constexpr auto NTP_REQUEST_INTERVAL = "NTPREQUESTINTERVAL";
				static constexpr auto NTP_RETRY_INTERVAL = "NTPRETRYINTERVAL";
				static constexpr auto TZ = "TZ";
				static constexpr auto TABULATION = "TABULATION";
			};
			struct titles
			{
				struct system
				{
					static constexpr auto MODEL = "Model";
					static constexpr auto REVISION = "Revision";
					static constexpr auto CORES = "Cores";
					static constexpr auto EMBEDDED_FLASH = "Embedded flash";
					static constexpr auto EMBEDDED_PSRAM = "Embedded PSRAM";
					static constexpr auto WI_FI_2_4_G_HZ = "WiFi 2.4GHz";
					static constexpr auto BT = "Bluetooth classic";
					static constexpr auto BLE = "Bluetooth LE";
					static constexpr auto IEEE_802_15_4 = "IEEE 802.15.4";
					static constexpr auto RESET_REASON = "Reset reason";
					static constexpr auto BACKTRACE = "Backtrace";
				};
				struct memory
				{
					static constexpr auto PSRAM_SIZE = "PSRAM size";
					static constexpr auto PSRAM_HEAP_SIZE = "PSRAM heap size";
					static constexpr auto DRAM_HEAP_SIZE = "DRAM heap size";
					static constexpr auto STACK_HIGH_WATER_MARK = "Stack high water mark";
				};
				struct NVRAM
				{
					static constexpr auto DEVICE_NAME = "Device name";
					static constexpr auto DEVICE_PASSWORD = "Device password";
					static constexpr auto WIFI_SSID = "WIFI SSID";
					static constexpr auto WIFI_PASSWORD = "WIFI password";
					static constexpr auto UPDATE_HOST = "Update host";
					static constexpr auto UPDATE_PORT = "Update port";
					static constexpr auto UPDATE_BINARY = "Update binary";
					static constexpr auto MQTT_HOST = "MQTT host";
					static constexpr auto MQTT_PORT = "MQTT port";
					static constexpr auto MQTT_LOGIN = "MQTT login";
					static constexpr auto MQTT_PASSWORD = "MQTT password";
					static constexpr auto MQTT_ID = "MQTT ID";
					static constexpr auto MQTT_SITE = "MQTT site";
					static constexpr auto MQTT_UNIT = "MQTT unit";
					static constexpr auto NTP_HOST = "NTP host";
					static constexpr auto NTP_SECONDARY_HOST = "NTP secondary host";
					static constexpr auto NTP_REQUEST_INTERVAL = "NTP request interval";
					static constexpr auto NTP_RETRY_INTERVAL = "NTP retry interval";
					static constexpr auto TZ = "TZ";
					static constexpr auto TABULATION = "Tabulation";
				};
				struct WIFI
				{
					static constexpr auto STATUS = "Status";
					static constexpr auto SSID = "SSID";
					static constexpr auto RSSI = "RSSI (dBm)";
					static constexpr auto MAC_ADDRESS = "MAC address";
					static constexpr auto IP_ADDRESS = "IP adrress";
					static constexpr auto NETMASK = "Netmask";
					static constexpr auto GATEWAY = "Gateway";
					static constexpr auto DNS = "DNS";
				};
				struct date_time
				{
					static constexpr auto DATE = "Date";
					static constexpr auto TIME = "Time";
				};
				struct runtime
				{
					static constexpr auto UPTIME = "Uptime (sec)";
					static constexpr auto LOOP = "Loop (us)";
					static constexpr auto DEBUG_VALUE = "Debug value #";
				};
			};
		};
		bool _restart_required = false;
	protected:
		struct values_t
		{
			static constexpr std::string CONNECTED = "connected";
			static constexpr std::string NOT_CONNECTED = "not connected";
			static constexpr std::string NO_DATA = "no data";
			static constexpr std::string BOOL_TRUE = "1 (true)";
			static constexpr std::string BOOL_FALSE = "0 (false)";
		};
		ROBO_CLI_device _CLI_device;
		static ROBO_server _telnet_server;
		void print_section(const std::string& name);
		void print_parameter(const std::string& name, const std::string& value, const bool tabulation = false);
		void print_parameter(const std::string& name, const char* value, const bool tabulation = false);
		void print_parameter(const std::string& name, const int_optional_t value, const bool tabulation = false);
		void print_parameter(const std::string& name, const float_optional_t value, const bool tabulation = false);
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
		std::string get_header_value(const std::string& line, const std::string& header) const;
		void FWOTA();
		void welcome();
	public:
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_CLI(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
