#include "processor.h"
#include <cstring>
#include <format>
#include <esp_log.h>
#include "_ROBO/WIFI.h"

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
				bool state = true;
				xQueueOverwrite(state_queue_handle_, &state);
				break;
			}
		case MQTT_EVENT_DISCONNECTED:
			{
				ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
				message_assembly_.reset();
				xQueueReset(message_queue_handle_);
				bool state = false;
				xQueueOverwrite(state_queue_handle_, &state);
				break;
			}
		case MQTT_EVENT_DATA:
			{
				if (event->current_data_offset == 0)
				{
					message_assembly_.reset();
					if (event->topic == nullptr || event->topic_len <= 0 || event->topic_len >= sizeof(message_assembly_.message_queue_item.topic) || event->total_data_len < 0 || event->total_data_len >= sizeof(message_assembly_.message_queue_item.data))
					{
						return;
					}
					message_assembly_.total_data_len = event->total_data_len;
					memcpy(message_assembly_.message_queue_item.topic, event->topic, event->topic_len);
					message_assembly_.message_queue_item.topic[event->topic_len] = '\0';
					message_assembly_.active = true;
				}
				if (!message_assembly_.active)
				{
					return;
				}
				if (event->total_data_len != message_assembly_.total_data_len || event->current_data_offset != message_assembly_.received_data_len || event->data_len < 0 || event->data_len > message_assembly_.total_data_len - message_assembly_.received_data_len || (event->data_len > 0 && event->data == nullptr))
				{
					message_assembly_.reset();
					return;
				}
				if (event->data_len > 0)
				{
					if (memchr(event->data, '\0', event->data_len) != nullptr)
					{
						message_assembly_.reset();
						return;
					}
					memcpy(message_assembly_.message_queue_item.data + message_assembly_.received_data_len, event->data, event->data_len);
				}
				message_assembly_.received_data_len += event->data_len;
				if (message_assembly_.received_data_len == message_assembly_.total_data_len)
				{
					message_assembly_.message_queue_item.data[message_assembly_.total_data_len] = '\0';
					if (pdPASS != xQueueSend(message_queue_handle_, &message_assembly_.message_queue_item, 0))
					{
						ESP_LOGW(TAG, "MQTT message queue full: %s", message_assembly_.message_queue_item.topic);
					}
					message_assembly_.reset();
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
	const int message_id = esp_mqtt_client_subscribe(mqtt_client_handle_, topic.c_str(), 0);
	if (message_id < 0)
	{
		ESP_LOGW(TAG, "MQTT subscribe failed: %s, %d", topic.c_str(), message_id);
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const std::string& value, const bool retain)
{
	if (on_connected || flag)
	{
		const int message_id = esp_mqtt_client_enqueue(mqtt_client_handle_, topic.c_str(), value.c_str(), 0, 1, retain ? 1 : 0, true);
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
	publish_topic(on_connected, false, ROBO_topics_.SITE_UNIT_ONL(), std::string(LAST_WILL_ONLINE), true);
}

void ROBO_MQTT_processor::on_CONNECTED()
{
	subscribe();
	publish(true);
}

esp_err_t ROBO_MQTT_processor::initialize()
{
	if (mqtt_client_handle_ != nullptr)
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (message_queue_handle_ = xQueueCreate(MESSAGE_QUEUE_SIZE, sizeof(__message_queue_item)); message_queue_handle_ == nullptr)
	{
		ESP_LOGE(TAG, "Failed to create message Queue");
		return ESP_FAIL;
	}
	if (state_queue_handle_ = xQueueCreate(STATE_QUEUE_SIZE, sizeof(bool)); state_queue_handle_ == nullptr)
	{
		vQueueDelete(message_queue_handle_);
		message_queue_handle_ = nullptr;
		ESP_LOGE(TAG, "Failed to create state Queue");
		return ESP_FAIL;
	}
	mqtt_client_config_.broker.address.transport = MQTT_TRANSPORT_OVER_TCP;
	mqtt_client_config_.broker.address.hostname = settings_.MQTT_host();
	mqtt_client_config_.broker.address.port = settings_.MQTT_port();
	mqtt_client_config_.credentials.client_id = settings_.MQTT_ID();
	mqtt_client_config_.credentials.username = settings_.MQTT_login();
	mqtt_client_config_.credentials.authentication.password = settings_.MQTT_password();
	mqtt_client_config_.session.keepalive = SESSION_KEEP_ALIVE;
	mqtt_client_config_.session.last_will.topic = ROBO_topics_.SITE_UNIT_ONL().c_str();
	mqtt_client_config_.session.last_will.msg = LAST_WILL_OFFLINE;
	mqtt_client_config_.session.last_will.msg_len = strlen(LAST_WILL_OFFLINE);
	mqtt_client_config_.session.last_will.qos = 1;
	mqtt_client_config_.session.last_will.retain = true;
	if (mqtt_client_handle_ = esp_mqtt_client_init(&mqtt_client_config_); mqtt_client_handle_ == nullptr)
	{
		vQueueDelete(state_queue_handle_);
		state_queue_handle_ = nullptr;
		vQueueDelete(message_queue_handle_);
		message_queue_handle_ = nullptr;
		ESP_LOGE(TAG, "MQTT client initialization failed");
		return ESP_FAIL;
	}
	if (const esp_err_t err = esp_mqtt_client_register_event(mqtt_client_handle_, static_cast<esp_mqtt_event_id_t>(ESP_EVENT_ANY_ID), mqtt_event_handler, this); err != ESP_OK)
	{
		esp_mqtt_client_destroy(mqtt_client_handle_);
		mqtt_client_handle_ = nullptr;
		vQueueDelete(state_queue_handle_);
		state_queue_handle_ = nullptr;
		vQueueDelete(message_queue_handle_);
		message_queue_handle_ = nullptr;
		ESP_LOGE(TAG, "MQTT event registration failed");
		return err;
	}
	return ESP_OK;
}

void ROBO_MQTT_processor::process_raw()
{
	if (ROBO_WIFI_device::connected() && !started_)
	{
		ESP_ERROR_CHECK(esp_mqtt_client_start(mqtt_client_handle_));
		started_ = true;
	}
	bool state{};
	if (xQueueReceive(state_queue_handle_, &state, 0))
	{
		connected_ = state;
		if (connected_)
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
		__message_queue_item message_queue_item{};
		for (int i = 0; i < MESSAGE_QUEUE_SIZE; ++i)
		{
			if (pdPASS != xQueueReceive(message_queue_handle_, &message_queue_item, 0))
			{
				break;
			}
			on_DATA(std::string(message_queue_item.topic), std::string(message_queue_item.data));
		}
		publish();
	}
}
