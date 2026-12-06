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
		bool m_restart_required = false;
	protected:
		struct VALUES
		{
			static constexpr std::string CONNECTED = "connected";
			static constexpr std::string NOT_CONNECTED = "not connected";
			static constexpr std::string NO_DATA = "no data";
			static constexpr std::string BOOL_TRUE = "1 (true)";
			static constexpr std::string BOOL_FALSE = "0 (false)";
		};
		ROBO_CLI_device m_CLI_device;
		inline static ROBO_server m_telnet_server{};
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
	protected:
		ROBO_CLI(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
