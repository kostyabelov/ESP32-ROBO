#include "processor.h"
#include <cstring>
#include <format>
#include <esp_log.h>
#include "_ROBO/WIFI.h"

ROBO_MQTT_topics* ROBO_MQTT_processor::_ROBO_topics{nullptr};
esp_mqtt_client_config_t ROBO_MQTT_processor::_mqtt_client_config{};
esp_mqtt_client_handle_t ROBO_MQTT_processor::_mqtt_client_handle{};
QueueHandle_t ROBO_MQTT_processor::_state_queue_handle{};
QueueHandle_t ROBO_MQTT_processor::_message_queue_handle{};
ROBO_MQTT_processor::__message_assembly ROBO_MQTT_processor::_message_assembly{};

void ROBO_MQTT_processor::log_error_if_nonzero(const char* message, int error_code)
{
	if (error_code != 0)
	{
		ESP_LOGE(__TAG, "Last error %s: 0x%x", message, error_code);
	}
}

void ROBO_MQTT_processor::mqtt_event_handler(void*, esp_event_base_t, int32_t event_id, void* event_data)
{
	const auto event = static_cast<esp_mqtt_event_handle_t>(event_data);
	switch (event_id)
	{
		case MQTT_EVENT_CONNECTED:
			{
				ESP_LOGI(__TAG, "MQTT_EVENT_CONNECTED");
				bool state = true;
				xQueueOverwrite(_state_queue_handle, &state);
				break;
			}
		case MQTT_EVENT_DISCONNECTED:
			{
				ESP_LOGI(__TAG, "MQTT_EVENT_DISCONNECTED");
				_message_assembly.reset();
				bool state = false;
				xQueueOverwrite(_state_queue_handle, &state);
				break;
			}
		case MQTT_EVENT_DATA:
			{
				if (event->current_data_offset == 0)
				{
					_message_assembly.reset();
				}
				if (event->current_data_offset == 0)
				{
					if (event->topic == nullptr || event->topic_len <= 0 || event->topic_len >= sizeof(_message_assembly.message_queue_item.topic) || event->total_data_len < 0 || event->total_data_len >= sizeof(_message_assembly.message_queue_item.data))
					{
						return;
					}
					_message_assembly.total_data_len = event->total_data_len;
					memcpy(_message_assembly.message_queue_item.topic, event->topic, event->topic_len);
					_message_assembly.message_queue_item.topic[event->topic_len] = '\0';
					_message_assembly.active = true;
				}
				if (!_message_assembly.active)
				{
					return;
				}
				if (event->total_data_len != _message_assembly.total_data_len || event->current_data_offset != _message_assembly.received_data_len || event->data_len < 0 || event->data_len > _message_assembly.total_data_len - _message_assembly.received_data_len || (event->data_len > 0 && event->data == nullptr))
				{
					_message_assembly.reset();
					return;
				}
				if (event->data_len > 0)
				{
					if (memchr(event->data, '\0', event->data_len) != nullptr)
					{
						_message_assembly.reset();
						return;
					}
					memcpy(_message_assembly.message_queue_item.data + _message_assembly.received_data_len, event->data, event->data_len);
				}
				_message_assembly.received_data_len += event->data_len;
				if (_message_assembly.received_data_len == _message_assembly.total_data_len)
				{
					_message_assembly.message_queue_item.data[_message_assembly.total_data_len] = '\0';
					if (pdPASS != xQueueSend(_message_queue_handle, &_message_assembly.message_queue_item, 0))
					{
						ESP_LOGW(__TAG, "MQTT message queue full: %s", _message_assembly.message_queue_item.topic);
					}
					_message_assembly.reset();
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
				ESP_LOGI(__TAG, "MQTT_EVENT_ERROR");
				if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT)
				{
					log_error_if_nonzero("reported from esp-tls", event->error_handle->esp_tls_last_esp_err);
					log_error_if_nonzero("reported from tls stack", event->error_handle->esp_tls_stack_err);
					log_error_if_nonzero("captured as transport's socket errno",  event->error_handle->esp_transport_sock_errno);
					ESP_LOGI(__TAG, "Last errno string (%s)", strerror(event->error_handle->esp_transport_sock_errno));
				}
				break;
			}
		default:
			{
				ESP_LOGI(__TAG, "Other event ID: %d", event->event_id);
				break;
			}
	}
}

void ROBO_MQTT_processor::subscribe_topic(const std::string& topic)
{
	const int message_id = esp_mqtt_client_subscribe(_mqtt_client_handle, topic.c_str(), 0);
	if (message_id < 0)
	{
		ESP_LOGW(__TAG, "MQTT subscribe failed: %s, %d", topic.c_str(), message_id);
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const std::string& value, const bool retain)
{
	if (on_connected || flag)
	{
		const int message_id = esp_mqtt_client_enqueue(_mqtt_client_handle, topic.c_str(), value.c_str(), 0, 1, retain ? 1 : 0, true);
		if (message_id < 0)
		{
			ESP_LOGW(__TAG, "MQTT enqueue failed: %s, %d", topic.c_str(), message_id);
		}
	}
}

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const __type_float_optional value, const bool retain)
{
	if (on_connected || flag)
	{
		publish_topic(on_connected, flag, topic, value ? std::format("{:.1f}", *value) : __nan, retain);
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

void ROBO_MQTT_processor::publish_topic(const bool on_connected, const bool flag, const std::string& topic, const ROBO_timer::__type value, const bool retain)
{
	if (on_connected || flag)
	{
		publish_topic(on_connected, flag, topic, std::format("{}", value), retain);
	}
}

void ROBO_MQTT_processor::publish(const bool on_connected)
{
	publish_topic(on_connected, false, _ROBO_topics->SITE_UNIT_ONL(), __last_will_online, true);
}

void ROBO_MQTT_processor::on_CONNECTED()
{
	subscribe();
	publish(true);
}

esp_err_t ROBO_MQTT_processor::initialize()
{
	if (_message_queue_handle = xQueueCreate(__message_queue_size, sizeof(__message_queue_item)); _message_queue_handle == nullptr)
	{
		ESP_LOGE(__TAG, "Failed to create message Queue");
		return ESP_FAIL;
	}
	if (_state_queue_handle = xQueueCreate(__state_queue_size, sizeof(bool)); _state_queue_handle == nullptr)
	{
		vQueueDelete(_message_queue_handle);
		_message_queue_handle = nullptr;
		ESP_LOGE(__TAG, "Failed to create state Queue");
		return ESP_FAIL;
	}
	_mqtt_client_config.broker.address.transport = MQTT_TRANSPORT_OVER_TCP;
	_mqtt_client_config.broker.address.hostname = _settings.MQTT_host();
	_mqtt_client_config.broker.address.port = _settings.MQTT_port();
	_mqtt_client_config.credentials.client_id = _settings.MQTT_ID();
	_mqtt_client_config.credentials.username = _settings.MQTT_login();
	_mqtt_client_config.credentials.authentication.password = _settings.MQTT_password();
	_mqtt_client_config.session.keepalive = __session_keep_alive;
	_mqtt_client_config.session.last_will.topic = _ROBO_topics->SITE_UNIT_ONL().c_str();
	_mqtt_client_config.session.last_will.msg = __last_will_offline;
	_mqtt_client_config.session.last_will.msg_len = strlen(__last_will_offline);
	_mqtt_client_config.session.last_will.qos = 1;
	_mqtt_client_config.session.last_will.retain = true;
	if (_mqtt_client_handle = esp_mqtt_client_init(&_mqtt_client_config); _mqtt_client_handle == nullptr)
	{
		vQueueDelete(_state_queue_handle);
		_state_queue_handle = nullptr;
		vQueueDelete(_message_queue_handle);
		_message_queue_handle = nullptr;
		ESP_LOGE(__TAG, "MQTT client initialization failed");
		return ESP_FAIL;
	}
	if (const esp_err_t err = esp_mqtt_client_register_event(_mqtt_client_handle, static_cast<esp_mqtt_event_id_t>(ESP_EVENT_ANY_ID), mqtt_event_handler, nullptr); err != ESP_OK)
	{
		esp_mqtt_client_destroy(_mqtt_client_handle);
		_mqtt_client_handle = nullptr;
		vQueueDelete(_state_queue_handle);
		_state_queue_handle = nullptr;
		vQueueDelete(_message_queue_handle);
		_message_queue_handle = nullptr;
		ESP_LOGE(__TAG, "MQTT event registration failed");
		return err;
	}
	return ESP_OK;
}

void ROBO_MQTT_processor::process_raw()
{
	if (ROBO_WIFI_device::connected() && !_started)
	{
		ESP_ERROR_CHECK(esp_mqtt_client_start(_mqtt_client_handle));
		_started = true;
	}
	bool state{};
	if (xQueueReceive(_state_queue_handle, &state, 0))
	{
		_connected = state;
		if (_connected)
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
		for (int i = 0; i < __message_queue_size; ++i)
		{
			if (pdPASS != xQueueReceive(_message_queue_handle, &message_queue_item, 0))
			{
				break;
			}
			on_DATA(std::string(message_queue_item.topic), std::string(message_queue_item.data));
		}
		publish();
	}
}
