#include "processor.h"
#include <cstring>
#include <format>
#include <esp_log.h>
#include "_ROBO/WIFI.h"
#include "_ROBO/log.h"
#include "_ROBO/esp.h"

void ROBO_MQTT_processor::log_error_if_nonzero(const char* message, int error_code)
{
	if (error_code != 0)
	{
		ESP_LOGE(TAG, "Last error %s: 0x%x", message, error_code);
	}
}

void ROBO_MQTT_processor::mqtt_event_handler(void* handler_args, esp_event_base_t, int32_t event_id, void* event_data)
{
	auto& processor = *static_cast<ROBO_MQTT_processor*>(handler_args);
	processor.handle_mqtt_event(event_id, static_cast<esp_mqtt_event_handle_t>(event_data));
}

void ROBO_MQTT_processor::handle_mqtt_event(int32_t event_id, esp_mqtt_event_handle_t event)
{
	switch (event_id)
	{
		case MQTT_EVENT_CONNECTED:
			{
				ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
				if (!m_event_connected)
				{
					m_event_connected = true;
					ROBO_log::write("MQTT connected");
				}
				bool state = true;
				xQueueOverwrite(m_state_queue_handle, &state);
				break;
			}
		case MQTT_EVENT_DISCONNECTED:
			{
				ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
				if (m_event_connected)
				{
					m_event_connected = false;
					ROBO_log::write("MQTT disconnected", ROBO_log::e_level::WARNING);
				}
				m_message_assembly.reset();
				xQueueReset(m_message_queue_handle);
				bool state = false;
				xQueueOverwrite(m_state_queue_handle, &state);
				break;
			}
		case MQTT_EVENT_DATA:
			{
				if (event->current_data_offset == 0)
				{
					m_message_assembly.reset();
					if (event->topic == nullptr || event->topic_len <= 0 || event->topic_len >= sizeof(m_message_assembly.message_queue_item.topic) || event->total_data_len < 0 || event->total_data_len >= sizeof(m_message_assembly.message_queue_item.data))
					{
						return;
					}
					m_message_assembly.total_data_len = event->total_data_len;
					memcpy(m_message_assembly.message_queue_item.topic, event->topic, event->topic_len);
					m_message_assembly.message_queue_item.topic[event->topic_len] = '\0';
					m_message_assembly.active = true;
				}
				if (!m_message_assembly.active)
				{
					return;
				}
				if (event->total_data_len != m_message_assembly.total_data_len || event->current_data_offset != m_message_assembly.received_data_len || event->data_len < 0 || event->data_len > m_message_assembly.total_data_len - m_message_assembly.received_data_len || (event->data_len > 0 && event->data == nullptr))
				{
					m_message_assembly.reset();
					return;
				}
				if (event->data_len > 0)
				{
					if (memchr(event->data, '\0', event->data_len) != nullptr)
					{
						m_message_assembly.reset();
						return;
					}
					memcpy(m_message_assembly.message_queue_item.data + m_message_assembly.received_data_len, event->data, event->data_len);
				}
				m_message_assembly.received_data_len += event->data_len;
				if (m_message_assembly.received_data_len == m_message_assembly.total_data_len)
				{
					m_message_assembly.message_queue_item.data[m_message_assembly.total_data_len] = '\0';
					if (pdPASS != xQueueSend(m_message_queue_handle, &m_message_assembly.message_queue_item, 0))
					{
						ESP_LOGW(TAG, "MQTT message queue full: %s", m_message_assembly.message_queue_item.topic);
					}
					m_message_assembly.reset();
				}
				break;
			}
		case MQTT_EVENT_BEFORE_CONNECT:
		case MQTT_EVENT_DELETED:
		case MQTT_EVENT_SUBSCRIBED:
		case MQTT_EVENT_UNSUBSCRIBED:
		case MQTT_EVENT_PUBLISHED:
			{
				break;
			}
		case MQTT_EVENT_ERROR:
			{
				ESP_LOGI(TAG, "MQTT_EVENT_ERROR");
				if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT)
				{
					log_error_if_nonzero("reported from esp-tls", event->error_handle->esp_tls_last_esp_err);
					log_error_if_nonzero("reported from tls stack", event->error_handle->esp_tls_stack_err);
					log_error_if_nonzero("captured as transport's socket errno",  event->error_handle->esp_transport_sock_errno);
					ESP_LOGI(TAG, "Last errno string (%s)", strerror(event->error_handle->esp_transport_sock_errno));
				}
				break;
			}
		default:
			{
				ESP_LOGI(TAG, "Other event ID: %d", event->event_id);
				break;
			}
	}
}

void ROBO_MQTT_processor::subscribe_topic(const std::string& topic)
{
	const int message_id = esp_mqtt_client_subscribe(m_mqtt_client_handle, topic.c_str(), 0);
	if (message_id < 0)
	{
		ESP_LOGW(TAG, "MQTT subscribe failed: %s, %d", topic.c_str(), message_id);
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const std::string& value, const bool retain)
{
	if (on_connected || flag)
	{
		const int message_id = esp_mqtt_client_enqueue(m_mqtt_client_handle, topic.c_str(), value.c_str(), 0, 1, retain ? 1 : 0, true);
		if (message_id < 0)
		{
			ESP_LOGW(TAG, "MQTT enqueue failed: %s, %d", topic.c_str(), message_id);
		}
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const float_optional_t value, const bool retain)
{
	if (on_connected || flag)
	{
		publish_topic(on_connected, flag, topic, value ? std::format("{:.1f}", *value) : NAN_TEXT, retain);
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const int value, const bool retain)
{
	if (on_connected || flag)
	{
		publish_topic(on_connected, flag, topic, std::format("{:d}", value), retain);
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const bool value, const bool retain)
{
	publish_topic(on_connected, flag, topic, int(value), retain);
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const float value, const bool retain)
{
	if (on_connected || flag)
	{
		publish_topic(on_connected, flag, topic, std::format("{:.1f}", value), retain);
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const ROBO_timer::tick_t value, const bool retain)
{
	if (on_connected || flag)
	{
		publish_topic(on_connected, flag, topic, std::format("{}", value), retain);
	}
}

void ROBO_MQTT_processor::publish(const bool on_connected)
{
	publish_topic(on_connected, false, m_ROBO_topics.SITE_UNIT_ONL(), std::string(LAST_WILL_ONLINE), true);
}

void ROBO_MQTT_processor::on_CONNECTED()
{
	subscribe();
	publish(true);
}

esp_err_t ROBO_MQTT_processor::initialize()
{
	if (m_mqtt_client_handle != nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (m_message_queue_handle = xQueueCreate(MESSAGE_QUEUE_SIZE, sizeof(s_message_queue_item)); m_message_queue_handle == nullptr)
	{
		ESP_LOGE(TAG, "Failed to create message Queue");
		return ESP_FAIL;
	}
	if (m_state_queue_handle = xQueueCreate(STATE_QUEUE_SIZE, sizeof(bool)); m_state_queue_handle == nullptr)
	{
		vQueueDelete(m_message_queue_handle);
		m_message_queue_handle = nullptr;
		ESP_LOGE(TAG, "Failed to create state Queue");
		return ESP_FAIL;
	}
	m_mqtt_client_config.broker.address.transport = MQTT_TRANSPORT_OVER_TCP;
	m_mqtt_client_config.broker.address.hostname = m_settings.MQTT_host();
	m_mqtt_client_config.broker.address.port = m_settings.MQTT_port();
	m_mqtt_client_config.credentials.client_id = m_settings.MQTT_ID();
	m_mqtt_client_config.credentials.username = m_settings.MQTT_login();
	m_mqtt_client_config.credentials.authentication.password = m_settings.MQTT_password();
	m_mqtt_client_config.session.keepalive = SESSION_KEEP_ALIVE;
	m_mqtt_client_config.session.last_will.topic = m_ROBO_topics.SITE_UNIT_ONL().c_str();
	m_mqtt_client_config.session.last_will.msg = LAST_WILL_OFFLINE;
	m_mqtt_client_config.session.last_will.msg_len = strlen(LAST_WILL_OFFLINE);
	m_mqtt_client_config.session.last_will.qos = 1;
	m_mqtt_client_config.session.last_will.retain = true;
	if (m_mqtt_client_handle = esp_mqtt_client_init(&m_mqtt_client_config); m_mqtt_client_handle == nullptr)
	{
		vQueueDelete(m_state_queue_handle);
		m_state_queue_handle = nullptr;
		vQueueDelete(m_message_queue_handle);
		m_message_queue_handle = nullptr;
		ESP_LOGE(TAG, "MQTT client initialization failed");
		return ESP_FAIL;
	}
	if (const esp_err_t err = esp_mqtt_client_register_event(m_mqtt_client_handle, static_cast<esp_mqtt_event_id_t>(ESP_EVENT_ANY_ID), mqtt_event_handler, this); err != ESP_OK)
	{
		esp_mqtt_client_destroy(m_mqtt_client_handle);
		m_mqtt_client_handle = nullptr;
		vQueueDelete(m_state_queue_handle);
		m_state_queue_handle = nullptr;
		vQueueDelete(m_message_queue_handle);
		m_message_queue_handle = nullptr;
		ESP_LOGE(TAG, "MQTT event registration failed");
		return err;
	}
	return ESP_OK;
}

void ROBO_MQTT_processor::process_raw()
{
	if (ROBO_WIFI::connected() && !m_started)
	{
		ROBO_ERROR_CHECK(esp_mqtt_client_start(m_mqtt_client_handle));
		m_started = true;
	}
	bool state{};
	if (xQueueReceive(m_state_queue_handle, &state, 0))
	{
		m_connected = state;
		if (m_connected)
		{
			on_CONNECTED();
		}
		else
		{
			on_DISCONNECTED();
		}
	}
	if (connected())
	{
		s_message_queue_item message_queue_item{};
		for (int i = 0; i < MESSAGE_QUEUE_SIZE; ++i)
		{
			if (pdPASS != xQueueReceive(m_message_queue_handle, &message_queue_item, 0))
			{
				break;
			}
			on_DATA(std::string(message_queue_item.topic), std::string(message_queue_item.data));
		}
		publish();
	}
}
