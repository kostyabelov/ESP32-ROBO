#pragma once

#include <mqtt_client.h>
#include "_ROBO/thread.h"
#include "_ROBO/std.h"
#include "_ROBO/_MQTT/topics.h"

class ROBO_MQTT_processor: public ROBO_thread
{
	private:
		static constexpr auto TAG{"ROBO_MQTT_processor"};
		static constexpr auto SESSION_KEEP_ALIVE{15};
		static constexpr auto LAST_WILL_ONLINE{"1"};
		static constexpr auto LAST_WILL_OFFLINE{"0"};
		static constexpr auto NAN_TEXT{"nan"};
		static constexpr auto MESSAGE_QUEUE_SIZE{8};
		static constexpr auto STATE_QUEUE_SIZE{1};
		ROBO_MQTT_topics& m_ROBO_topics;
		struct s_message_queue_item
		{
			struct SIZES
			{
				static constexpr auto TOPIC{64};
				static constexpr auto DATA{256};
			};
			char topic[SIZES::TOPIC]{};
			char data[SIZES::DATA]{};
		};
		struct s_message_assembly
		{
			s_message_queue_item message_queue_item{};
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
		esp_mqtt_client_config_t m_mqtt_client_config{};
		esp_mqtt_client_handle_t m_mqtt_client_handle{};
		QueueHandle_t m_state_queue_handle{};
		QueueHandle_t m_message_queue_handle{};
		s_message_assembly m_message_assembly{};
		bool m_event_connected{false};
		bool m_connected{false};
		bool m_started{false};
		static void log_error_if_nonzero(const char* message, int error_code);
		static void mqtt_event_handler(void* handler_args, esp_event_base_t base, int32_t event_id, void* event_data);
		void handle_mqtt_event(int32_t event_id, esp_mqtt_event_handle_t event);
	protected:
		void subscribe_topic(const std::string& topic);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const std::string& value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const float_optional_t, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const int value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const bool value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const float value, const bool retain = false);
		void publish_topic(const bool on_connected, const bool flag, const std::string& topic, const ROBO_timer::tick_t value, const bool retain = false);
		virtual void subscribe() {}
		virtual void publish(const bool on_connected = false);
		virtual void on_CONNECTED();
		virtual void on_DISCONNECTED() {}
		virtual void on_DATA(const std::string& topic, const std::string& payload) {}
		ROBO_MQTT_processor(ROBO_settings& settings, ROBO_MQTT_topics& MQTT_topics):
			ROBO_thread(settings),
			m_ROBO_topics(MQTT_topics)
		{}

	public:
		bool connected() const
		{
			return m_connected;
		}
		esp_err_t initialize() override;
		void process_raw() override;
		ROBO_MQTT_processor(const ROBO_MQTT_processor&) = delete;
		ROBO_MQTT_processor& operator=(const ROBO_MQTT_processor&) = delete;
		ROBO_MQTT_processor(ROBO_MQTT_processor&&) = delete;
		ROBO_MQTT_processor& operator=(ROBO_MQTT_processor&&) = delete;
};
