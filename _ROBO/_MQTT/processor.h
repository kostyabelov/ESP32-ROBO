#pragma once

#include <mqtt_client.h>
#include "_ROBO/thread.h"
#include "_ROBO/std.h"
#include "_ROBO/_MQTT/topics.h"

class ROBO_MQTT_processor: public ROBO_thread
{
	private:
		static constexpr auto __TAG = "ROBO_MQTT_processor";
		static constexpr auto __session_keep_alive = 15;
		static constexpr auto __last_will_online = "1";
		static constexpr auto __last_will_offline = "0";
		static constexpr auto __nan = "nan";
		static constexpr auto __message_queue_size = 8;
		static constexpr auto __state_queue_size = 1;
		ROBO_MQTT_topics& _ROBO_topics;
		struct __message_queue_item
		{
			struct sizes
			{
				static constexpr auto topic = 64;
				static constexpr auto data = 256;
			};
			char topic[sizes::topic]{};
			char data[sizes::data]{};
		};
		struct __message_assembly
		{
			__message_queue_item message_queue_item{};
			size_t total_data_len{0};
			size_t received_data_len{0};
			bool active{false};
			void reset()
			{
				message_queue_item.topic[0] = '\0';
				message_queue_item.data[0] = '\0';
				total_data_len = 0;
				received_data_len = 0;
				active = false;
			}
		};
		esp_mqtt_client_config_t _mqtt_client_config{};
		esp_mqtt_client_handle_t _mqtt_client_handle{};
		QueueHandle_t _state_queue_handle{};
		QueueHandle_t _message_queue_handle{};
		__message_assembly _message_assembly{};
		bool _connected{false};
		bool _started{false};
		static void log_error_if_nonzero(const char* message, int error_code);
		static void mqtt_event_handler(void* handler_args, esp_event_base_t base, int32_t event_id, void* event_data);
		void handle_mqtt_event(int32_t event_id, esp_mqtt_event_handle_t event);
	protected:
		void subscribe_topic(const std::string& topic);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const std::string& value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const __type_float_optional, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const int value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const bool value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const float value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const ROBO_timer::__type value, const bool retain = false);
		virtual void subscribe() {}
		virtual void publish(const bool on_connected = false);
		virtual void on_CONNECTED();
		virtual void on_DISCONNECTED() {}
		virtual void on_DATA(const std::string& topic, const std::string& payload) {}
		ROBO_MQTT_processor(ROBO_settings& settings, ROBO_MQTT_topics& MQTT_topics):
			ROBO_thread(settings),
			_ROBO_topics(MQTT_topics)
		{}

	public:
		bool connected() const
		{
			return _connected;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_MQTT_processor(const ROBO_MQTT_processor&) = delete;
		ROBO_MQTT_processor& operator=(const ROBO_MQTT_processor&) = delete;
		ROBO_MQTT_processor(ROBO_MQTT_processor&&) = delete;
		ROBO_MQTT_processor& operator=(ROBO_MQTT_processor&&) = delete;
};
