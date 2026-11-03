#include <Arduino.h>
#include <WiFi.h>
#include <lwip/sockets.h>
#include <freertos/portmacro.h>
#include <stdio.h>
#include <iostream>
#include <mqtt_client.h>
#include <driver/adc.h>
#include <esp_adc_cal.h>
#include <Update.h>
#include "ROBO_common.h"
#include "ROBO_home.h"
#include "ROBO_I2C.h"
#include "ROBO_settings.h"
#include "ROBO_storage.h"
#include "ROBO_DNS.h"
#include "ROBO_SNTP.h"
#include "ROBO_CLI.h"
#include "ROBO_ST7789.h"
#include "ROBO_DS3231.h"
#include "ROBO_SIM800L.h"
#include "ROBO_Oregon.h"

namespace ROBOHOME
{
	// Globals
	static constexpr auto __device_name = "ROBOHOME CONTROL";
	static constexpr auto __firmware_version = "2.1.0";
	static constexpr auto __SERIAL_2_speed = 115200;

	// Events
	struct events: public ROBOHOME_events
	{
		public:
			// display
			ROBO_event _display_GSM;
			// display_sensors
			ROBO_event _display_sensors_battery_low;
			// MQTT_sensors
			ROBO_event _MQTT_sensors_battery_low;
	} _events;

	// Settings
	class settings: public ROBOHOME_settings
	{
		public:
			void correct_data_2() override {}
			uint8_t* get_data_2() override
			{
				return NULL;
			}
			uint16_t get_size_2() const override
			{
				return 0;
			}
			settings(ROBO_event& _event): ROBOHOME_settings(_event) {}

	} _settings(_events._system_settings);
	ROBO_storage _storage(&_settings);

	// SYSTEM
	namespace SYSTEM
	{
		// SYSTEM::WIFI
		class WIFI: public ROBO_thread
		{
			private:
				static constexpr auto __reconnect_timeout = 5000;
				static constexpr auto __display_update_interval = 1000;
				unsigned long _last_display_updated = 0;
				unsigned long _last_connect_attempt = 0;
				bool _state = false;
			public:
				bool connected() const
				{
					return WiFi.status() == WL_CONNECTED;
				}
				int8_t get_RSSI() const
				{
					return WiFi.RSSI();
				}
				String get_SSID() const
				{
					return WiFi.SSID();
				}
				void initialize() override
				{
					unsigned long current_millis = millis();
					WiFi.mode(WIFI_STA);
					WiFi.begin(_settings.get_WIFI_SSID(), _settings.get_WIFI_password());
					WiFi.setSleep(false);
					_state = connected();
					_last_display_updated = current_millis;
					_last_connect_attempt = current_millis;
					_events._display_WiFi.set();
				}
				void process() override
				{
					unsigned long current_millis = millis();
					bool last_state = _state;
					_state = connected();
					if (last_state != _state || current_millis - _last_display_updated >= __display_update_interval)
					{
						_last_display_updated = current_millis;
						_events._display_WiFi.set();
					}
					if (__states::disconnected == _state && current_millis - _last_connect_attempt >= __reconnect_timeout)
					{
						_last_connect_attempt = current_millis;
						WiFi.reconnect();
					}
				}
		} _WIFI;
		// GSM
		class GSM: public ROBO_thread
		{
			private:
				ROBO_SIM800L _ROBO_SIM800L;
				static constexpr auto __display_update_interval = 1000;
				unsigned long _last_display_updated = 0;
			public:
				bool connected() const
				{
					return _ROBO_SIM800L.connected();
				}
				int get_RSSI() const
				{
					return _ROBO_SIM800L.get_RSSI_dBm();
				}
				void initialize() override
				{
					_ROBO_SIM800L.initialize();
				}
				void process() override
				{
					unsigned long current_millis = millis();
					_ROBO_SIM800L.process();
					if (current_millis - _last_display_updated >= __display_update_interval)
					{
						_last_display_updated = current_millis;
						_events._display_GSM.set();
					}
				}
		} _GSM;
		// DATE_TiME
		namespace DATE_TIME
		{
			// SYSTEM::DATE_TIME::common
			ROBO_DS3231 _DS3231;
			// SYSTEM::DATE_TIME::SNTP
			class SNTP: public ROBO_thread
			{
				public:
					enum state
					{
						__state_none,
						__state_processing,
						__state_failed
					};
				private:
					ROBO_SNTP _SNTP;
					unsigned long _last_request_millis = 0;
					unsigned long _next_request_interval_millis = 0;
					state _state = __state_none;
				public:
					void initialize() override
					{
						_SNTP.begin();
						_events._system_SNTP.set();
					}
					state get_state() const
					{
						return _state;
					}
					void process() override
					{
						if (_WIFI.connected())
						{
							unsigned long current_millis = millis();
							switch (_SNTP.get_state())
							{
								case ROBO_SNTP::__state_none:
									if (_events._system_SNTP.get())
									{
										_next_request_interval_millis = 0;
									}
									if (_last_request_millis == 0 || (current_millis - _last_request_millis) > _next_request_interval_millis)
									{
										_state = __state_processing;
										_SNTP.set_host_name(_settings.get_NTP_host());
										_SNTP.set_TZ(_settings.get_TZ());
										_SNTP.request();
										_events._display_SNTP.set();
									}
									break;
								case ROBO_SNTP::__state_success:
									{
										_state = __state_none;
										_SNTP.clear();
										_last_request_millis = current_millis;
										_next_request_interval_millis = _settings.get_NTP_request_interval() * __one_second_millis;
										_DS3231.set_year(_SNTP.get_year());
										_DS3231.set_month(_SNTP.get_month());
										_DS3231.set_date(_SNTP.get_date());
										_DS3231.set_day(_SNTP.get_day());
										_DS3231.set_AM_PM_flag(false);
										_DS3231.set_PM_flag(false);
										_DS3231.set_hour(_SNTP.get_hour());
										_DS3231.set_minutes(_SNTP.get_minutes());
										_DS3231.set_seconds(_SNTP.get_seconds());
										_DS3231.write_date_time();
										_events._display_date_time_date.set();
										_events._display_date_time_minutes.set();
										_events._display_date_time_seconds.set();
										_events._display_SNTP.set();
										break;
									}
								case ROBO_SNTP::__state_timeout:
								case ROBO_SNTP::__state_error:
									{
										_state = __state_failed;
										_SNTP.clear();
										_last_request_millis = current_millis;
										_next_request_interval_millis = _settings.get_NTP_retry_interval() * __one_second_millis;
										_events._display_SNTP.set();
										break;
									}
								case ROBO_SNTP::__state_resolving:
								case ROBO_SNTP::__state_waiting:
									{
										_SNTP.process();
										break;
									}
							}
						}
					}
					void set_TZ(const int8_t TZ)
					{
						_SNTP.set_TZ(TZ);
						_events._system_SNTP.set();
					}
			} _SNTP;
			// SYSTEM::DATE_TIME::RTC
			class RTC: public ROBO_thread
			{
				public:
					static constexpr auto __days = "Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0Sun\0";
					static constexpr auto __days_length = 4;
					static constexpr auto __max_day = 7;
					static constexpr auto __request_interval = 50;
				private:
					unsigned long _last_request = 0;
					uint8_t _last_seconds = 0;
					uint8_t _last_minutes = 0;
					uint8_t _last_hour = 0;
					uint8_t _last_date = 0;
				public:
					void initialize() override
					{
						_DS3231.initialize();
					}
					uint8_t get_date() const
					{
						return _DS3231.get_date();
					}
					uint8_t get_month() const
					{
						return _DS3231.get_month();
					}
					uint8_t get_year() const
					{
						return _DS3231.get_year();
					}
					uint8_t get_day() const
					{
						return _DS3231.get_day();
					}
					const char* get_day_cstr()
					{
						return __days + (((_DS3231.get_day() > __max_day) | (_DS3231.get_day() == 0) ? __max_day : _DS3231.get_day()) - 1) * __days_length;
					}
					uint8_t get_hour() const
					{
						return _DS3231.get_hour();
					}
					uint8_t get_minutes() const
					{
						return _DS3231.get_minutes();
					}
					uint8_t get_seconds() const
					{
						return _DS3231.get_seconds();
					}
					void process() override
					{
						unsigned long current_millis = millis();
						if (0 == _last_request || current_millis - _last_request >= __request_interval)
						{
							_DS3231.read_date_time();
							_last_request = current_millis;
							uint8_t current_date = _DS3231.get_date();
							uint8_t current_minutes = _DS3231.get_minutes();
							uint8_t current_seconds = _DS3231.get_seconds();
							if (current_date != _last_date)
							{
								_last_date = current_date;
								_events._display_date_time_date.set();
							}
							if (current_minutes != _last_minutes)
							{
								_last_minutes = current_minutes;
								_events._display_date_time_minutes.set();
							}
							if (current_seconds != _last_seconds)
							{
								_last_seconds = current_seconds;
								_events._display_date_time_seconds.set();
							}
						}
					}
			} _RTC;
			void initialize()
			{
				_RTC.initialize();
				_SNTP.initialize();
			}
			void process()
			{
				_RTC.process();
				_SNTP.process();
			}
		}
		/*
		// SYSTEM::sensors
		class sensors: public ROBO_thread
		{
		private:
		double _humidity = NAN;
		double _temperature = NAN;
		public:
		// Humidity
		double get_humidity() const
		{
		return _humidity;
		}
		void set_humidity(const double humidity)
		{
		_humidity = humidity;
		_events._display_sensors_humidity.set();
		_events._MQTT_sensors_humidity.set();
		}
		// Temperature
		double get_temperature() const
		{
		return _temperature;
		}
		void set_temperature(const double temperature)
		{
		_temperature = temperature;
		_events._display_sensors_temperature.set();
		_events._MQTT_sensors_temperature.set();
		}
		} _sensors;
		*/
		// SYSTEM::Oregon
		class Oregon: public ROBO_thread
		{
			private:
				static constexpr auto __RF433_pin = 4;
				static constexpr auto __update_interval = 10000;
				ROBO_Oregon _Oregon;
				ROBO_Oregon::sensor_data _sensor_data;
				unsigned long _last_update = 0;
				bool waiting_ready = false;
			public:
				// Sensor id
				uint16_t get_id() const
				{
					return _sensor_data._id;
				}
				// Channel
				uint8_t get_channel() const
				{
					return _sensor_data._channel;
				}
				// Rolling code
				uint8_t get_rolling_code() const
				{
					return _sensor_data._rolling_code;
				}
				// Battery low 
				bool get_battery_low() const
				{
					return _sensor_data._battery_low;
				}
				// Humidity
				double get_humidity() const
				{
					return _sensor_data._humidity;
				}
				// Temperature
				double get_temperature() const
				{
					return _sensor_data._temperature;
				}
				void initialize() override
				{
					_Oregon.initialize(__RF433_pin);
				}
				void process() override
				{
					unsigned long current_millis = millis();
					if (0 == _last_update || current_millis - _last_update >= __update_interval)
					{
						_sensor_data = _Oregon.get_sensor_data();
						_events._display_sensors_humidity.set();
						_events._display_sensors_temperature.set();
						_events._display_sensors_battery_low.set();
						_events._MQTT_sensors_humidity.set();
						_events._MQTT_sensors_temperature.set();
						_events._MQTT_sensors_battery_low.set();
						_last_update = current_millis;
					}
				}
		} _Oregon;
		// SYSTEM::MQTT
		namespace MQTT
		{
			// SYSTEM::MQTT::topics
			class topics: public ROBO_thread
			{
				private:
					static constexpr auto __divider = '/';
					static constexpr auto __humidity = 'H';
					static constexpr auto __temperature = 'T';
					static constexpr auto __battery_low = 'B';
					String _humidity;
					String _temperature;
					String _battery_low;
				public:
					void initialize() override
					{
						// Common prefix
						String prefix = String() + _settings.get_MQTT_site() + __divider + _settings.get_MQTT_unit() + __divider;
						// Climate
						_humidity = prefix + __humidity;
						_temperature = prefix + __temperature;
						_battery_low = prefix + __battery_low;
					}
					// Humidity
					const String& get_humidity() const
					{
						return _humidity;
					}
					// Temperature
					const String& get_temperature() const
					{
						return _temperature;
					}
					// Battery low
					const String& get_battery_low() const
					{
						return _battery_low;
					}
			} _topics;
			// SYSTEM::MQTT::client
			class client: public ROBO_thread
			{
				private:
					static constexpr auto __heater_off = 0;
					static constexpr auto __heater_on = 1;
					static constexpr auto __text_size = 32;
					static constexpr auto TAG = "MQTT";
					static esp_mqtt_client_config_t _mqtt_client_config;
					static esp_mqtt_client_handle_t _mqtt_client;
					static char _text[__text_size];
					static bool _is_connected;
					bool _is_started = false;
					static void subscribe_topic(const String& topic)
					{
						esp_mqtt_client_subscribe(_mqtt_client, topic.c_str(), 0);
					}
					static void subscribe()
					{
						/* ---
						   subscribe_topic(_topics.());
						   */
					}
					// Publish
					static void publish(const String& topic, const char* value)
					{
						esp_mqtt_client_publish(_mqtt_client, topic.c_str(), value, 0, 1, 1);
					}
					static void publish_bool(const String& topic, const bool value)
					{
						snprintf(_text, __text_size, "%d", value);
						publish(topic, _text);
					}
					static void publish_int(const String& topic, const int value)
					{
						snprintf(_text, __text_size, "%d", value);
						publish(topic, _text);
					}
					static void publish_float(const String& topic, const double value)
					{
						snprintf(_text, __text_size, "%.1f", value);
						publish(topic, _text);
					}
					// Humidity
					static void publish_humidity()
					{
						publish_float(_topics.get_humidity(), SYSTEM::_Oregon.get_humidity());
					}
					// Temperature
					static void publish_temperature()
					{
						publish_float(_topics.get_temperature(), SYSTEM::_Oregon.get_temperature());
					}
					// Battery low
					static void publish_battery_low()
					{
						publish_bool(_topics.get_battery_low(), SYSTEM::_Oregon.get_battery_low());
					}
					static void publish_all(const bool is_unconditionally = false)
					{
						// Humidity
						if (_events._MQTT_sensors_humidity.get(is_unconditionally))
						{
							publish_humidity();
						}
						// Temperature
						if (_events._MQTT_sensors_temperature.get(is_unconditionally))
						{
							publish_temperature();
						}
						// Battery low
						if (_events._MQTT_sensors_battery_low.get(is_unconditionally))
						{
							publish_battery_low();
						}
					}
					static void log_error_if_nonzero(const char *message, int error_code)
					{
						if (error_code != 0)
						{
							ESP_LOGE(TAG, "Last error %s: 0x%x", message, error_code);
						}
					}
					static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
					{
						esp_mqtt_event_handle_t event = (esp_mqtt_event_handle_t)event_data;
						switch (event_id)
						{
							case MQTT_EVENT_CONNECTED:
								ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
								subscribe();
								publish_all(__unconditionally);
								_is_connected = true;
								_events._display_MQTT.set();
								break;
							case MQTT_EVENT_DISCONNECTED:
								ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
								_is_connected = false;
								_events._display_MQTT.set();
								break;
							case MQTT_EVENT_DATA:
								{
									char topic[event->topic_len + 1];
									char data[event->data_len + 1];
									topic[event->topic_len] = '\0';
									data[event->data_len] = '\0';
									strncpy(topic, event->topic, event->topic_len);
									strncpy(data, event->data, event->data_len);
									/* ---
									long value = String(data).toInt();
									*/
									break;
								}
							case MQTT_EVENT_BEFORE_CONNECT:
							case MQTT_EVENT_DELETED:
							case MQTT_EVENT_SUBSCRIBED:
							case MQTT_EVENT_UNSUBSCRIBED:
							case MQTT_EVENT_PUBLISHED:
								break;
							case MQTT_EVENT_ERROR:
								ESP_LOGI(TAG, "MQTT_EVENT_ERROR");
								if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT)
								{
									log_error_if_nonzero("reported from esp-tls", event->error_handle->esp_tls_last_esp_err);
									log_error_if_nonzero("reported from tls stack", event->error_handle->esp_tls_stack_err);
									log_error_if_nonzero("captured as transport's socket errno",  event->error_handle->esp_transport_sock_errno);
									ESP_LOGI(TAG, "Last errno string (%s)", strerror(event->error_handle->esp_transport_sock_errno));
								}
								break;
							default:
								ESP_LOGI(TAG, "Other event ID: %d", event->event_id);
								break;
						}
					}
				public:
					bool connected() const
					{
						return _is_connected;
					}
					void initialize() override
					{
						_mqtt_client_config.host = _settings.get_MQTT_host();
						_mqtt_client_config.port = _settings.get_MQTT_port();
						_mqtt_client_config.client_id = _settings.get_MQTT_ID();
						_mqtt_client_config.username = _settings.get_MQTT_login();
						_mqtt_client_config.password = _settings.get_MQTT_password();
						_mqtt_client = esp_mqtt_client_init(&_mqtt_client_config);
						esp_mqtt_client_register_event(_mqtt_client, (esp_mqtt_event_id_t)ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
					}
					void process() override
					{
						if (_WIFI.connected() && !_is_started)
						{
							esp_mqtt_client_start(_mqtt_client);
							_is_started = true;
						}
						if (connected())
						{
							_topics.process();
							publish_all();
						}
					}
			} _client;
			esp_mqtt_client_config_t client::_mqtt_client_config;
			esp_mqtt_client_handle_t client::_mqtt_client;
			char client::_text[client::__text_size];
			bool client::_is_connected = false;
			// MQTT::initialize()
			void initialize()
			{
				_topics.initialize();
				_client.initialize();
			}
			// MQTT::process()
			void process()
			{
				_topics.process();
				_client.process();
			}
		}
		// SYSTEM::timer
		class timer: public ROBO_thread
		{
			public:
				static constexpr const auto __timer_id = 0;
				static constexpr const auto __timer_prescaler = 80;
				static constexpr const auto __timer_counter = 1000;
			private:
				static hw_timer_t* _timer;
				static portMUX_TYPE _mutex;
				static void IRAM_ATTR ISR();
			public:
				void initialize() override
				{
					if (NULL == _timer)
					{
						_timer = timerBegin(__timer_id, __timer_prescaler, true);
						timerAttachInterrupt(_timer, &ISR, true);
						timerAlarmWrite(_timer, __timer_counter, true);
						timerAlarmEnable(_timer);
					}
				}
		} _timer;
		void IRAM_ATTR timer::ISR()
		{
			// Timer ISR
			/*
			   portENTER_CRITICAL_ISR(&_mutex);
			   portEXIT_CRITICAL_ISR(&_mutex);
			   */
		}
		hw_timer_t* timer::_timer = NULL;
		portMUX_TYPE timer::_mutex = portMUX_INITIALIZER_UNLOCKED;
		// SYSTEM::initialize()
		void initialize()
		{
			_WIFI.initialize();
			_GSM.initialize();
			DATE_TIME::initialize();
			_Oregon.initialize();
			MQTT::initialize();
			_timer.initialize();
		}
		// SYSTEM::process()
		void process()
		{
			_WIFI.process();
			_GSM.process();
			DATE_TIME::process();
			_Oregon.process();
			MQTT::process();
		}
	};

	// DISPLAY13
	namespace DISPLAY13
	{
		// DISPLAY13::globals
		ROBO_ST7789 _ST7789;
		static constexpr auto __space = ' ';
		struct __specials
		{
			static constexpr auto space = '\x01';
			static constexpr auto disconnected = '\x02';
			static constexpr auto connected = '\x03';
			static constexpr auto paused = '\x04';
			static constexpr auto on = '\x05';
			static constexpr auto off = '\x06';
			static constexpr auto stop = '\x07';
			static constexpr auto on_off = '\x08';
		};
		// DISPLAY13::area
		class area
		{
			public:
				virtual void initialize() = 0;
				virtual void process(const bool is_unconditionally = false) = 0;
		};
		// DISPLAY13::WIFI
		class WIFI: public area
		{
			private:
				static constexpr auto __header = "WiFi";
				static constexpr auto __scale_size = 6;
				struct __cursors
				{
					static constexpr auto X = 0;
					static constexpr auto Y = 0;
					static constexpr auto scale_X = 9;
				};
				struct __characters
				{
					static constexpr auto empty = 1;
					static constexpr auto scale = 2;
					static constexpr auto not_connected = 8;
				};
				struct __RSSI
				{
					static constexpr auto level_1 = -85;
					static constexpr auto level_2 = -80;
					static constexpr auto level_3 = -75;
					static constexpr auto level_4 = -70;
					static constexpr auto level_5 = -60;
					static constexpr auto level_6 = -50;
				};
				static constexpr auto __text_size = 7;
				char _text[__text_size];
			public:
				void initialize() override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(_text, __text_size, __header);
					_ST7789.print(_text);
					process(__unconditionally);
				}
				void process(const bool is_unconditionally = false) override
				{
					if (_events._display_WiFi.get(is_unconditionally))
					{
						_ST7789.set_font(ROBO_ST7789::_font_3x8_RSSI);
						_ST7789.set_cursor(__cursors::scale_X, __cursors::Y);
						_ST7789.set_color(ROBO_ST7789::__color_WHITE);
						uint8_t scale_level = 0;
						if (SYSTEM::_WIFI.connected())
						{
							long RSSI = SYSTEM::_WIFI.get_RSSI();
							scale_level += RSSI >= __RSSI::level_1;
							scale_level += RSSI >= __RSSI::level_2;
							scale_level += RSSI >= __RSSI::level_3;
							scale_level += RSSI >= __RSSI::level_4;
							scale_level += RSSI >= __RSSI::level_5;
							scale_level += RSSI >= __RSSI::level_6;
							_ST7789.set_color(ROBO_ST7789::__color_GREEN);
						}
						else
						{
							_ST7789.set_color(ROBO_ST7789::__color_RED);
						}
						for (uint8_t i = 0; i < __scale_size; ++i)
						{
							_text[i] = SYSTEM::_WIFI.connected() ? (i < scale_level ? char(__characters::scale + i) : __characters::empty) : char(__characters::not_connected + i);
						}
						_text[__scale_size] = '\0';
						_ST7789.print(_text);
					}
				}
		} _WIFI;
		// DISPLAY13::GSM
		class GSM: public area
		{
			private:
				static constexpr auto __header = "GSM";
				static constexpr auto __scale_size = 6;
				struct __cursors
				{
					static constexpr auto X = 8;
					static constexpr auto Y = 0;
					static constexpr auto scale_X = 23;
				};
				struct __characters
				{
					static constexpr auto empty = 1;
					static constexpr auto scale = 2;
					static constexpr auto not_connected = 8;
				};
				struct __RSSI
				{
					static constexpr auto level_1 = -110;
					static constexpr auto level_2 = -100;
					static constexpr auto level_3 = -90;
					static constexpr auto level_4 = -80;
					static constexpr auto level_5 = -70;
					static constexpr auto level_6 = -60;
				};
				static constexpr auto __text_size = 7;
				char _text[__text_size];
			public:
				void initialize() override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(_text, __text_size, __header);
					_ST7789.print(_text);
					process(__unconditionally);
				}
				void process(const bool is_unconditionally = false) override
				{
					if (_events._display_GSM.get(is_unconditionally))
					{
						_ST7789.set_font(ROBO_ST7789::_font_3x8_RSSI);
						_ST7789.set_cursor(__cursors::scale_X, __cursors::Y);
						_ST7789.set_color(ROBO_ST7789::__color_WHITE);
						uint8_t scale_level = 0;
						if (SYSTEM::_GSM.connected())
						{
							long RSSI = SYSTEM::_GSM.get_RSSI();
							scale_level += RSSI >= __RSSI::level_1;
							scale_level += RSSI >= __RSSI::level_2;
							scale_level += RSSI >= __RSSI::level_3;
							scale_level += RSSI >= __RSSI::level_4;
							scale_level += RSSI >= __RSSI::level_5;
							scale_level += RSSI >= __RSSI::level_6;
							_ST7789.set_color(ROBO_ST7789::__color_GREEN);
						}
						else
						{
							_ST7789.set_color(ROBO_ST7789::__color_RED);
						}
						for (uint8_t i = 0; i < __scale_size; ++i)
						{
							_text[i] = SYSTEM::_GSM.connected() ? (i < scale_level ? char(__characters::scale + i) : __characters::empty) : char(__characters::not_connected + i);
						}
						_text[__scale_size] = '\0';
						_ST7789.print(_text);
					}
				}
		} _GSM;
		// DISPLAY13::MQTT
		class MQTT: public area
		{
			private:
				static constexpr auto __header = "MQTT";
				struct __cursors
				{
					static constexpr auto X = 15;
					static constexpr auto state_X = 19;
					static constexpr auto Y = 0;
				};
				static constexpr auto __text_size = 5;
				char _text[__text_size];
			public:
				void initialize() override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(_text, __text_size, __header);
					_ST7789.print(_text);
					process(__unconditionally);
				};
				void process(const bool is_unconditionally = false) override
				{
					if (_events._display_MQTT.get(is_unconditionally))
					{
						_ST7789.set_font(ROBO_ST7789::_font_6x8_special);
						_ST7789.set_cursor(__cursors::state_X, __cursors::Y);
						_ST7789.set_color(ROBO_ST7789::__color_WHITE);
						if (SYSTEM::MQTT::_client.connected())
						{
							_ST7789.set_color(ROBO_ST7789::__color_GREEN);
							_ST7789.print(__specials::connected);
						}
						else
						{
							_ST7789.set_color(ROBO_ST7789::__color_RED);
							_ST7789.print(__specials::disconnected);
						}
					}
				}
		} _MQTT;
		// DISPLAY13::SNTP
		class SNTP: public area
		{
			private:
				struct __cursors
				{
					static constexpr auto X = 10;
					static constexpr auto Y = 3;
				};
			public:
				void initialize() override
				{
					process(__unconditionally);
				}
				void process(const bool is_unconditionally = false) override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8_special);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					if (_events._display_SNTP.get(is_unconditionally))
					{
						switch (SYSTEM::DATE_TIME::_SNTP.get_state())
						{
							case SYSTEM::DATE_TIME::SNTP::__state_processing:
								{
									_ST7789.set_color(ROBO_ST7789::__color_GREEN);
									_ST7789.print(__specials::connected);
									_ST7789.print(__specials::connected);
									break;
								}
							case SYSTEM::DATE_TIME::SNTP::__state_failed:
								{
									_ST7789.set_color(ROBO_ST7789::__color_RED);
									_ST7789.print(__specials::disconnected);
									_ST7789.print(__specials::disconnected);
									break;
								}
							case SYSTEM::DATE_TIME::SNTP::__state_none:
								{
									_ST7789.print(__specials::space);
									_ST7789.print(__specials::space);
									break;
								}
						}
					}
				}
		} _SNTP;
		/* ---
		// DISPLAY13::sensors
		class sensors: public area
		{
		private:
		struct __headers
		{
		static constexpr auto temperature = 'T';
		static constexpr auto humidity = 'H';
		static constexpr auto pressure = 'P';
		};
		struct __cursors
		{
		static constexpr auto header_X = 14;
		static constexpr auto value_X = 16;
		static constexpr auto temperature_Y = 2;
		static constexpr auto humidity_Y = 3;
		static constexpr auto pressure_Y = 4;
		};
		static constexpr auto __text_size = 9;
		char _text[__text_size];
		public:
		void initialize() override
		{
		_ST7789.set_font(ROBO_ST7789::_font_6x8);
		_ST7789.set_cursor(__cursors::header_X, __cursors::temperature_Y);
		_ST7789.print(__headers::temperature);
		_ST7789.set_cursor(__cursors::header_X, __cursors::humidity_Y);
		_ST7789.print(__headers::humidity);
		_ST7789.set_cursor(__cursors::header_X, __cursors::pressure_Y);
		_ST7789.print(__headers::pressure);
		process(__unconditionally);
		}
		void process(const bool is_unconditionally = false) override
		{
		_ST7789.set_font(ROBO_ST7789::_font_6x8);
		if (_events._display._sensors._temperature.get(is_unconditionally))
		{
		double temperature = SYSTEM::_sensors.get_temperature();
		_ST7789.set_cursor(__cursors::value_X, __cursors::temperature_Y);
		if (isnan(temperature))
		{
		snprintf(_text, __text_size, "-----");
		}
		else
		{
		snprintf(_text, __text_size, "%c%4.1f", temperature < 0 ? '-' : '+', abs(temperature));
		}
		_ST7789.print(_text);
		}
		if (_events._display._sensors._humidity.get(is_unconditionally))
		{
		double humidity = SYSTEM::_sensors.get_humidity();
		_ST7789.set_cursor(__cursors::value_X, __cursors::humidity_Y);
		if (isnan(humidity))
		{
		snprintf(_text, __text_size, "-----");
		}
		else
		{
		snprintf(_text, __text_size, "%5.1f", humidity);
		}
		_ST7789.print(_text);
		}
		if (_events._display._sensors._pressure.get(is_unconditionally))
		{
		double pressure = SYSTEM::_sensors.get_pressure();
		_ST7789.set_cursor(__cursors::value_X, __cursors::pressure_Y);
		if (isnan(pressure))
		{
		snprintf(_text, __text_size, "-----");
	}
		else
		{
			snprintf(_text, __text_size, "%5.1f", pressure);
		}
		_ST7789.print(_text);
	}
	}
	} _sensors;
	*/
		// DISPLAY13::date_time
		class date_time: public area
	{
		private:
			struct cursors
			{
				static constexpr auto hour_minutes_X = 0;
				static constexpr auto hour_minutes_Y = 1;
				static constexpr auto seconds_X = 10;
				static constexpr auto seconds_Y = 2;
				static constexpr auto date_X = 0;
				static constexpr auto date_Y = 5;
				static constexpr auto day_X = 9;
				static constexpr auto day_Y = 5;
			};
			static constexpr auto __text_size = 9;
			char _text[__text_size];
			// Hour, minutes
			void update_hour_minutes()
			{
				_ST7789.set_font(ROBO_ST7789::_font_12x16);
				_ST7789.set_cursor(cursors::hour_minutes_X, cursors::hour_minutes_Y);
				snprintf(_text, __text_size, "%02d:%02d", SYSTEM::DATE_TIME::_RTC.get_hour(), SYSTEM::DATE_TIME::_RTC.get_minutes());
				_ST7789.print(_text);
			}
			// Seconds
			void update_seconds()
			{
				_ST7789.set_font(ROBO_ST7789::_font_6x8);
				_ST7789.set_cursor(cursors::seconds_X, cursors::seconds_Y);
				snprintf(_text, __text_size, "%02d", SYSTEM::DATE_TIME::_RTC.get_seconds());
				_ST7789.print(_text);
			}
			// Date, month, year
			void update_date_month_year()
			{
				_ST7789.set_font(ROBO_ST7789::_font_6x8);
				_ST7789.set_cursor(cursors::date_X, cursors::date_Y);
				snprintf(_text, __text_size, "%02d.%02d.%02d", SYSTEM::DATE_TIME::_RTC.get_date(), SYSTEM::DATE_TIME::_RTC.get_month(), SYSTEM::DATE_TIME::_RTC.get_year());
				_ST7789.print(_text);
			}
			// Day
			void update_day()
			{
				_ST7789.set_font(ROBO_ST7789::_font_6x8);
				_ST7789.set_cursor(cursors::day_X, cursors::day_Y);
				_ST7789.print(SYSTEM::DATE_TIME::_RTC.get_day_cstr());
			}
		public:
			void initialize() override
			{
				process(__unconditionally);
			}
			void process(const bool is_unconditionally = false) override
			{
				_ST7789.set_color(ROBO_ST7789::__color_WHITE);
				if (_events._display_date_time_seconds.get(is_unconditionally))
				{
					update_seconds();
				}
				if (_events._display_date_time_minutes.get(is_unconditionally))
				{
					update_hour_minutes();
				}
				if (_events._display_date_time_date.get(is_unconditionally))
				{
					update_date_month_year();
					update_day();
				}
			}
	} _date_time;
	// DISPLAY13::initialize()
	void initialize()
	{
		_ST7789.initialize();
		_ST7789.clear();
		_ST7789.on();
		_ST7789.set_font_scale(2);
		_WIFI.initialize();
		_GSM.initialize();
		_MQTT.initialize();
		_SNTP.initialize();
		/* ---
		   _sensors.initialize();
		   */
		_date_time.initialize();
	}
	// DISPLAY13::process()
	void process()
	{
		_WIFI.process();
		_GSM.process();
		_MQTT.process();
		_SNTP.process();
		/* ---
		   _sensors.process();
		   */
		_date_time.process();
	}
	}

	// CLI
	namespace CLI
	{
		// CLI::globals
		static constexpr auto __telnet_port = 23;
		static constexpr auto __telnet_timeout = 0;
		ROBO_CLI _CLI;
		WiFiServer _telnet_host(__telnet_port);
		WiFiClient _telnet_client;
		struct __messages
		{
			static constexpr auto need_to_restart = "Warning: need to restart for changes to take affect";
			static constexpr auto NTP_synchronization_forced = "NTP sychronization forced";
		};
		struct __commands
		{
			static constexpr auto NTP = "NTP";
			static constexpr auto restart = "RESTART";
			static constexpr auto sh = "SH";
			static constexpr auto set = "SET";
			static constexpr auto update = "UPDATE";
		};
		struct __objects
		{
			static constexpr auto EEPROM = "EEPROM";
			static constexpr auto WiFi = "WIFI";
			static constexpr auto sensors = "SENSORS";
			static constexpr auto date_time = "DATETIME";
			static constexpr auto runtime = "RUNTIME";
		};
		struct __variables
		{
			static constexpr auto device_name = "DEVICENAME";
			static constexpr auto device_password = "DEVICEPASSWORD";
			static constexpr auto WIFI_SSID = "WIFISSID";
			static constexpr auto WIFI_password = "WIFIPASSWORD";
			static constexpr auto update_host = "UPDATEHOST";
			static constexpr auto update_binary = "UPDATEBINARY";
			static constexpr auto MQTT_host = "MQTTHOST";
			static constexpr auto MQTT_port = "MQTTPORT";
			static constexpr auto MQTT_login = "MQTTLOGIN";
			static constexpr auto MQTT_password = "MQTTPASSWORD";
			static constexpr auto MQTT_ID = "MQTTID";
			static constexpr auto MQTT_site = "MQTTSITE";
			static constexpr auto MQTT_unit = "MQTTUNIT";
			static constexpr auto PUTTY = "PUTTY";
			static constexpr auto NTP_host = "NTPHOST";
			static constexpr auto NTP_request_interval = "NTPREQUESTINTERVAL";
			static constexpr auto NTP_retry_interval = "NTPRETRYINTERVAL";
			static constexpr auto TZ = "TIMEZONE";
		};
		struct __titles
		{
			struct EEPROM
			{
				static constexpr auto device_name = "Device name";
				static constexpr auto device_password = "Device password";
				static constexpr auto WIFI_SSID = "WIFI SSID";
				static constexpr auto WIFI_password = "WIFI password";
				static constexpr auto update_host = "Update host";
				static constexpr auto update_binary = "Update binary";
				static constexpr auto MQTT_host = "MQTT host";
				static constexpr auto MQTT_port = "MQTT port";
				static constexpr auto MQTT_login = "MQTT login";
				static constexpr auto MQTT_password = "MQTT password";
				static constexpr auto MQTT_ID = "MQTT ID";
				static constexpr auto MQTT_site = "MQTT site";
				static constexpr auto MQTT_unit = "MQTT unit";
				static constexpr auto PUTTY = "PUTTY";
				static constexpr auto NTP_host = "NTP host";
				static constexpr auto NTP_request_interval = "NTP request interval";
				static constexpr auto NTP_retry_interval = "NTP retry interval";
				static constexpr auto TZ = "Time zone";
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
			struct sensors
			{
				static constexpr auto Oregon_ID = "Oregon ID";
				static constexpr auto channel = "Channel";
				static constexpr auto rolling_code = "Rolling code";
				static constexpr auto battery_low = "Battery low";
				static constexpr auto temperature = "Temperature (C)";
				static constexpr auto humidity = "Humidity (%)";
			};
			struct date_time
			{
				static constexpr auto date = "Date";
				static constexpr auto time = "Time";
			};
			struct runtime
			{
				static constexpr auto debug_value = "Debug value";
			};
		};
		struct __values
		{
			static constexpr auto connected = "connected";
			static constexpr auto not_connected = "not connected";
			static constexpr auto no_data = "no data";
			static constexpr auto bool_true = "1 (true)";
			static constexpr auto bool_false = "0 (false)";
		};
		static constexpr auto __parameter_title_length = 26;
		static void print_title_spaces(const char* name)
		{
			if (_settings.get_PUTTY())
			{
				int spaces = __parameter_title_length - strlen(name) - 1;
				if (spaces > 0)
				{
					String s;
					for (int i = 0; i < spaces; ++i)
					{
						s += ' ';
					}
					_CLI.serial()->print(s);
				}
			}
			else
			{
				_CLI.serial()->print(' ');
			}
		}
		static void print_parameter(const char* name, const char* value)
		{
			_CLI.serial()->print(name);
			_CLI.serial()->print(':');
			print_title_spaces(name);
			_CLI.serial()->println(value);
		}
		static void print_parameter(const char* name, const String& value)
		{
			print_parameter(name, value.c_str());
		}
		static void print_parameter(const char* name, const double value)
		{
			print_parameter(name, isnan(value) ? __values::no_data : String(value));
		}
		static void print_parameter(const char* name, const uint16_t value)
		{
			print_parameter(name, String(value));
		}
		static void print_parameter(const char* name, const int8_t value)
		{
			print_parameter(name, String(value));
		}
		static void print_parameter(const char* name, const uint8_t value)
		{
			print_parameter(name, String(value));
		}
		static void print_parameter(const char* name, const bool value)
		{
			print_parameter(name, value ? __values::bool_true : __values::bool_false);
		}
		static void print_parameter(const char* name, const IPAddress& value)
		{
			_CLI.serial()->print(name);
			_CLI.serial()->print(':');
			print_title_spaces(name);
			_CLI.serial()->println(value);
		}
		static void message_need_to_restart()
		{
			_CLI.serial()->println(__messages::need_to_restart);
		}
		static void message_NTP_synchronization_forced()
		{
			_CLI.serial()->println(__messages::NTP_synchronization_forced);
		}
		// CLI::sh
		class sh
		{
			public:
				struct __sections
				{
					static constexpr auto EEPROM = "EEPROM";
					static constexpr auto WIFI = "WIFI";
					static constexpr auto sensors = "SENSORS";
					static constexpr auto date_time = "DATE, TIME";
					static constexpr auto runtime = "RUNTIME";
				};
				static void print_section(const char* name, const bool header_flag)
				{
					if (!header_flag)
					{
						return;
					}
					_CLI.serial()->print('[');
					_CLI.serial()->print(name);
					_CLI.serial()->print(']');
					_CLI.serial()->println();
				}
				static void EEPROM(const bool header_flag = false)
				{
					print_section(__sections::EEPROM, header_flag);
					print_parameter(__titles::EEPROM::device_name, _settings.get_device_name());
					print_parameter(__titles::EEPROM::device_password, _settings.get_device_password());
					print_parameter(__titles::EEPROM::WIFI_SSID, _settings.get_WIFI_SSID());
					print_parameter(__titles::EEPROM::WIFI_password, _settings.get_WIFI_password());
					print_parameter(__titles::EEPROM::update_host, _settings.get_update_host());
					print_parameter(__titles::EEPROM::update_binary, _settings.get_update_binary());
					print_parameter(__titles::EEPROM::MQTT_host, _settings.get_MQTT_host());
					print_parameter(__titles::EEPROM::MQTT_port, _settings.get_MQTT_port());
					print_parameter(__titles::EEPROM::MQTT_login, _settings.get_MQTT_login());
					print_parameter(__titles::EEPROM::MQTT_password, _settings.get_MQTT_password());
					print_parameter(__titles::EEPROM::MQTT_ID, _settings.get_MQTT_ID());
					print_parameter(__titles::EEPROM::MQTT_site, _settings.get_MQTT_site());
					print_parameter(__titles::EEPROM::MQTT_unit, _settings.get_MQTT_unit());
					print_parameter(__titles::EEPROM::NTP_host, _settings.get_NTP_host());
					print_parameter(__titles::EEPROM::NTP_request_interval, _settings.get_NTP_request_interval());
					print_parameter(__titles::EEPROM::NTP_retry_interval, _settings.get_NTP_retry_interval());
					print_parameter(__titles::EEPROM::TZ, _settings.get_TZ());
					print_parameter(__titles::EEPROM::PUTTY, _settings.get_PUTTY());
				}
				static void WIFI(const bool header_flag = false)
				{
					print_section(__sections::WIFI, header_flag);
					print_parameter(__titles::WIFI::status, WiFi.isConnected() ? __values::connected : __values::not_connected);
					if (WiFi.isConnected())
					{
						print_parameter(__titles::WIFI::SSID, SYSTEM::_WIFI.get_SSID());
						print_parameter(__titles::WIFI::RSSI, SYSTEM::_WIFI.get_RSSI());
						print_parameter(__titles::WIFI::MAC_address, WiFi.macAddress());
						print_parameter(__titles::WIFI::IP_address, WiFi.localIP());
						print_parameter(__titles::WIFI::netmask, WiFi.subnetMask());
						print_parameter(__titles::WIFI::gateway, WiFi.gatewayIP());
						print_parameter(__titles::WIFI::DNS, WiFi.dnsIP());
					}
				}
				static void sensors(const bool header_flag = false)
				{
					print_section(__sections::sensors, header_flag);
					print_parameter(__titles::sensors::temperature, SYSTEM::_Oregon.get_temperature());
					print_parameter(__titles::sensors::humidity, SYSTEM::_Oregon.get_humidity());
					print_parameter(__titles::sensors::battery_low, SYSTEM::_Oregon.get_battery_low());
				}
				static void date_time(const bool header_flag = false)
				{
					static constexpr auto __text_size = 14;
					char text[__text_size];
					print_section(__sections::date_time, header_flag);
					snprintf(text, __text_size, "%02d.%02d.%02d, %s", SYSTEM::DATE_TIME::_RTC.get_date(), SYSTEM::DATE_TIME::_RTC.get_month(), SYSTEM::DATE_TIME::_RTC.get_year(), SYSTEM::DATE_TIME::_RTC.get_day_cstr());
					print_parameter(__titles::date_time::date, text);
					snprintf(text, __text_size, "%02d:%02d.%02d", SYSTEM::DATE_TIME::_RTC.get_hour(), SYSTEM::DATE_TIME::_RTC.get_minutes(), SYSTEM::DATE_TIME::_RTC.get_seconds());
					print_parameter(__titles::date_time::time, text);
				}
				static void runtime(const bool header_flag = false)
				{
					print_section(__sections::runtime, header_flag);
					print_parameter(__titles::runtime::debug_value, isnan(_debug_value) ? __values::no_data : String(_debug_value));
				}
				static void process()
				{
					if (2 == _CLI._command.tokens_quantity())
					{
						String token = _CLI._command.token(ROBO_CLI::command::__token_1);
						token.toUpperCase();
						if (token == __objects::EEPROM)
						{
							EEPROM();
						}
						else if (token == __objects::WiFi)
						{
							WIFI();
						}
						else if (token == __objects::sensors)
						{
							sensors();
						}
						else if (token == __objects::date_time)
						{
							date_time();
						}
						else if (token == __objects::runtime)
						{
							runtime();
						}
						else
						{
							_CLI.error();
						}
					}
					else
					{
						if (1 == _CLI._command.tokens_quantity())
						{
							EEPROM(true);
							WIFI(true);
							sensors(true);
							date_time(true);
							runtime(true);
						}
						else
						{
							_CLI.error();
						}
					}
				}
		};
		// CLI::set
		class set
		{
			private:
				static void print_variable(const char* name, const char* value)
				{
					_CLI.serial()->print(name);
					_CLI.serial()->print(": ");
					_CLI.serial()->print(value);
					_CLI.serial()->println();
				}
				static void print_variable(const char* name, const String& value)
				{
					print_variable(name, value.c_str());
				}
				static void print_variable(const char* name, const double value)
				{
					print_variable(name, String(value));
				}
				static void print_variable(const char* name, const uint16_t value)
				{
					print_variable(name, String(value));
				}
				static void print_variable(const char* name, const int16_t value)
				{
					print_variable(name, String(value));
				}
				static void print_variable(const char* name, const uint8_t value)
				{
					print_variable(name, String(value));
				}
				static void print_variable(const char* name, const int8_t value)
				{
					print_variable(name, String(value));
				}
				static void print_variable(const char* name, const bool value)
				{
					print_variable(name, value ? __values::bool_true : __values::bool_false);
				}
			public:
				// Device name
				static void device_name(const String& value)
				{
					_settings.set_device_name(value.c_str());
					print_variable(__titles::EEPROM::device_name, _settings.get_device_name());
					_events._system_CLI_device_name.set();
				}
				// Device password
				static void device_password(const String& value)
				{
					_settings.set_device_password(value.c_str());
					print_variable(__titles::EEPROM::device_password, _settings.get_device_password());
				}
				// WIFI SSID
				static void WIFI_SSID(const String& value)
				{
					_settings.set_WIFI_SSID(value.c_str());
					print_variable(__titles::EEPROM::WIFI_SSID, _settings.get_WIFI_SSID());
					message_need_to_restart();
				}
				// WIFI password
				static void WIFI_password(const String& value)
				{
					_settings.set_WIFI_password(value.c_str());
					print_variable(__titles::EEPROM::WIFI_password, _settings.get_WIFI_password());
					message_need_to_restart();
				}
				// Update host
				static void update_host(const String& value)
				{
					_settings.set_update_host(value.c_str());
					print_variable(__titles::EEPROM::update_host, _settings.get_update_host());
				}
				// Update binary
				static void update_binary(const String& value)
				{
					_settings.set_update_binary(value.c_str());
					print_variable(__titles::EEPROM::update_binary, _settings.get_update_binary());
				}
				// MQTT host
				static void MQTT_host(const String& value)
				{
					_settings.set_MQTT_host(value.c_str());
					print_variable(__titles::EEPROM::MQTT_host, _settings.get_MQTT_host());
					message_need_to_restart();
				}
				// MQTT port
				static void MQTT_port(const String& value)
				{
					_settings.set_MQTT_port(value.toInt());
					print_variable(__titles::EEPROM::MQTT_port, _settings.get_MQTT_port());
					message_need_to_restart();
				}
				// MQTT login
				static void MQTT_login(const String& value)
				{
					_settings.set_MQTT_login(value.c_str());
					print_variable(__titles::EEPROM::MQTT_login, _settings.get_MQTT_login());
					message_need_to_restart();
				}
				// MQTT password
				static void MQTT_password(const String& value)
				{
					_settings.set_MQTT_password(value.c_str());
					print_variable(__titles::EEPROM::MQTT_password, _settings.get_MQTT_password());
					message_need_to_restart();
				}
				// MQTT ID
				static void MQTT_ID(const String& value)
				{
					_settings.set_MQTT_ID(value.c_str());
					print_variable(__titles::EEPROM::MQTT_ID, _settings.get_MQTT_ID());
					message_need_to_restart();
				}
				// MQTT site
				static void MQTT_site(const String& value)
				{
					_settings.set_MQTT_site(value.c_str());
					print_variable(__titles::EEPROM::MQTT_site, _settings.get_MQTT_site());
					message_need_to_restart();
				}
				// MQTT unit
				static void MQTT_unit(const String& value)
				{
					_settings.set_MQTT_unit(value.c_str());
					print_variable(__titles::EEPROM::MQTT_unit, _settings.get_MQTT_unit());
					message_need_to_restart();
				}
				// NTP host
				static void NTP_host(const String& value)
				{
					_settings.set_NTP_host(value.c_str());
					print_variable(__titles::EEPROM::NTP_host, _settings.get_NTP_host());
					message_NTP_synchronization_forced();
					_events._system_SNTP.set();
				}
				// NTP request interval
				static void NTP_request_interval(const String& value)
				{
					_settings.set_NTP_request_interval(value.toInt());
					print_variable(__titles::EEPROM::NTP_request_interval, _settings.get_NTP_request_interval());
					message_NTP_synchronization_forced();
					_events._system_SNTP.set();
				}
				// NTP retry interval
				static void NTP_retry_interval(const String& value)
				{
					_settings.set_NTP_retry_interval(value.toInt());
					print_variable(__titles::EEPROM::NTP_retry_interval, _settings.get_NTP_retry_interval());
					message_NTP_synchronization_forced();
					_events._system_SNTP.set();
				}
				// Time zone
				static void TZ(const String& value)
				{
					_settings.set_TZ(value.toInt());
					print_variable(__titles::EEPROM::TZ, _settings.get_TZ());
					SYSTEM::DATE_TIME::_SNTP.set_TZ(_settings.get_TZ());
					message_NTP_synchronization_forced();
				}
				// PUTTY
				static bool PUTTY(const String& value)
				{
					_settings.set_PUTTY(value.toInt());
					print_variable(__titles::EEPROM::PUTTY, _settings.get_PUTTY());
					return true;
				}
				static void process()
				{
					if (_CLI._command.tokens_quantity() != 3)
					{
						_CLI.error();
						return;
					}
					String variable = _CLI._command.token(ROBO_CLI::command::__token_1);
					variable.toUpperCase();
					String value = _CLI._command.token(ROBO_CLI::command::__token_2);
					if (variable == __variables::device_name)
					{
						device_name(value);
						return;
					}
					if (variable == __variables::device_password)
					{
						device_password(value);
						return;
					}
					if (variable == __variables::WIFI_SSID)
					{
						WIFI_SSID(value);
						return;
					}
					if (variable == __variables::WIFI_password)
					{
						WIFI_password(value);
						return;
					}
					if (variable == __variables::update_host)
					{
						update_host(value);
						return;
					}
					if (variable == __variables::update_binary)
					{
						update_binary(value);
						return;
					}
					if (variable == __variables::MQTT_host)
					{
						MQTT_host(value);
						return;
					}
					if (variable == __variables::MQTT_port)
					{
						MQTT_port(value);
						return;
					}
					if (variable == __variables::MQTT_login)
					{
						MQTT_login(value);
						return;
					}
					if (variable == __variables::MQTT_password)
					{
						MQTT_password(value);
						return;
					}
					if (variable == __variables::MQTT_ID)
					{
						MQTT_ID(value);
						return;
					}
					if (variable == __variables::MQTT_site)
					{
						MQTT_site(value);
						return;
					}
					if (variable == __variables::MQTT_unit)
					{
						MQTT_unit(value);
						return;
					}
					if (variable == __variables::NTP_host)
					{
						NTP_host(value);
						return;
					}
					if (variable == __variables::NTP_request_interval)
					{
						NTP_request_interval(value);
						return;
					}
					if (variable == __variables::NTP_retry_interval)
					{
						NTP_retry_interval(value);
						return;
					}
					if (variable == __variables::TZ)
					{
						TZ(value);
						return;
					}
					if (variable == __variables::PUTTY)
					{
						PUTTY(value);
						return;
					}
					_CLI.error();
				}
		};
		// CLI::update
		class update
		{
			private:
				static constexpr auto __HTTP_port = 80;
				static constexpr auto __HTTP_timeout = 3000;
				static constexpr auto __HTTP_response = "HTTP/1.1";
				static constexpr auto __HTTP_200 = "200";
				static constexpr auto __HTTP_content_length_header = "Content-Length: ";
				static constexpr auto __HTTP_content_type_header = "Content-Type: ";
				static constexpr auto __HTTP_content_type_octet_stream = "application/octet-stream";
				static String get_header_value(String line, String header)
				{
					return line.substring(strlen(header.c_str()));
				}
			public:
				static void process()
				{
					if (_CLI._command.tokens_quantity() > 3)
					{
						_CLI.error();
						return;
					}
					while (true)
					{
						WiFiClient client;
						String host = _CLI._command.tokens_quantity() >= 2 ? _CLI._command.token(ROBO_CLI::command::__token_1) : _settings.get_update_host();
						String binary = _CLI._command.tokens_quantity() == 3 ? _CLI._command.token(ROBO_CLI::command::__token_2) : _settings.get_update_binary();
						long content_length = 0;
						bool is_HTTP_valid = false;
						_CLI.serial()->print("Connecting to: ");
						_CLI.serial()->println(host);
						if (!client.connect(host.c_str(), __HTTP_port))
						{
							_CLI.serial()->println("Connection failed");
							break;
						}
						_CLI.serial()->print("Fetching binary: ");
						_CLI.serial()->println(binary);
						client.print(
								String("GET ") + binary + " HTTP/1.1\r\n" +
								"Host: " + host + "\r\n" +
								"Cache-Control: no-cache\r\n" +
								"Connection: close\r\n" +
								"\r\n"
								);
						unsigned long timeout = millis();
						while (0 == client.available())
						{
							if (millis() - timeout >= __HTTP_timeout)
							{
								_CLI.serial()->println("HTTP timeout");
								break;
							}
						}
						if (0 == client.available())
						{
							break;
						}
						while (client.available())
						{
							String line = client.readStringUntil('\n');
							line.trim();
							if (0 == line.length())
							{
								break;
							}
							if (line.startsWith(__HTTP_response))
							{
								if (line.indexOf(__HTTP_200) < 0)
								{
									_CLI.serial()->println("Bad HTTP response");
									break;
								}
							}
							if (line.startsWith(__HTTP_content_length_header))
							{
								content_length = atol((get_header_value(line, __HTTP_content_length_header)).c_str());
							}
							if (line.startsWith(__HTTP_content_type_header))
							{
								String content_type = get_header_value(line, __HTTP_content_type_header);
								if (content_type == __HTTP_content_type_octet_stream)
								{
									is_HTTP_valid = true;
								}
							}
						}
						if (!is_HTTP_valid || !content_length)
						{
							_CLI.serial()->println("Bad HTTP data");
							break;
						}
						_CLI.serial()->println("Content length: " + String(content_length) + " bytes");
						if (Update.begin(content_length))
						{
							_CLI.serial()->println("Update in progress, please wait...");
							size_t written_length = Update.writeStream(client);
							_CLI.serial()->println("Written: " + String(written_length) + " of " + String(content_length) + " bytes");
							if (Update.end())
							{
								if (Update.isFinished())
								{
									_CLI.serial()->println("Update successfully completed");
								}
								else
								{
									_CLI.serial()->println("Update incompleted");
								}
							}
							else
							{
								_CLI.serial()->println("Update error: " + String(Update.getError()));
							}
						}
						else
						{
							_CLI.serial()->println("Not enough space to begin OTA");
						}
						break;
					}
				}
		};
		// CLI::welcome()
		void welcome()
		{
			if (_settings.get_PUTTY())
			{
				_CLI.serial()->print(ROBO_CLI::special_characters::FF);
			}
			else
			{
				_CLI.serial()->println();
			}
			_CLI.serial()->println("Welcome to ROBOHOME controller!");
			_CLI.serial()->println();
			_CLI.serial()->print("Device name: ");
			_CLI.serial()->println(__device_name);
			_CLI.serial()->print("Firmware version: ");
			_CLI.serial()->println(__firmware_version);
			_CLI.serial()->println();
			_CLI.set_authorization(_settings.get_device_password()[0] != '\0');
			_CLI.request();
		}
		// CLI::initialize()
		void initialize()
		{
			_CLI.set_device_name(_settings.get_device_name());
			_telnet_host.begin();
			_telnet_host.setNoDelay(true);
		}
		// CLI::process
		void process()
		{
			WiFiClient client = _telnet_host.accept();
			if (client.connected())
			{
				_telnet_client.stop();
				_telnet_client = client;
				_telnet_client.setTimeout(__telnet_timeout);
				_CLI.set_serial(&_telnet_client);
				welcome();
			}
			if (_CLI.process())
			{
				if (_CLI.is_end_of_text())
				{
					_CLI.serial()->println();
				}
				else
				{
					if (_CLI.get_authorization())
					{
						if (_CLI._command.line() == _settings.get_device_password())
						{
							_CLI.set_authorization(false);
						}
					}
					else
					{
						if (_CLI._command.tokens_quantity() == ROBO_CLI::command::__error_quantity)
						{
							_CLI.error();
						}
						else if (0 != _CLI._command.tokens_quantity())
						{
							String token = _CLI._command.token(ROBO_CLI::command::__token_0);
							token.toUpperCase();
							if (token == __commands::NTP)
							{
								_events._system_SNTP.set();
								message_NTP_synchronization_forced();
							}
							else if (token == __commands::restart)
							{
								_events._system_restart.set();
							}
							else if (token == __commands::sh)
							{
								sh::process();
							}
							else if (token == __commands::set)
							{
								set::process();
							}
							else if (token == __commands::update)
							{
								update::process();
							}
							else
							{
								_CLI.error();
							}
						}
					}
				}
				if (_events._system_CLI_device_name.get())
				{
					_CLI.set_device_name(_settings.get_device_name());
				}
				_CLI.request();
			}
		}
	};

	static constexpr auto __settings_write_delay = 100;
	TaskHandle_t _x_settings_write_handle = NULL;
	uint8_t _settings_write_parameter = 0;
	void v_settings_write(void* parameters)
	{
		for (;;)
		{
			_settings.lock();
			bool changed = _events._system_settings.get();
			_settings.unlock();
			if (changed)
			{
				// DEBUG
				unsigned long start_millis = millis();
				_storage.write();
				_debug_value = millis() - start_millis;
			}
			vTaskDelay(__settings_write_delay / portTICK_RATE_MS);
		}
	}

	static constexpr auto __app_main_delay = 20;
	extern "C" void app_main()
	{
		// Initialization
		initArduino();
		Serial.begin(__SERIAL_speed);
		while (!Serial);
		Serial2.begin(__SERIAL_2_speed);
		while (!Serial2);
		ROBO_I2C.initialize();
		_storage.initialize();
		_settings.correct();
		SYSTEM::initialize();
		CLI::initialize();
		DISPLAY13::initialize();
		xTaskCreate(v_settings_write, "SETTINGS WRITE", 8192, &_settings_write_parameter, 1, &_x_settings_write_handle);
		_events._system_settings.set();
		/*
		   adc1_config_width(ADC_WIDTH_BIT_12);
		   adc1_config_channel_atten(ADC1_CHANNEL_0, ADC_ATTEN_DB_0);
		   adc1_config_channel_atten(ADC1_CHANNEL_3, ADC_ATTEN_DB_11);
		   adc1_config_channel_atten(ADC1_CHANNEL_6, ADC_ATTEN_DB_11);
		   adc1_config_channel_atten(ADC1_CHANNEL_7, ADC_ATTEN_DB_11);
		   */
		for (;;)
		{
			if (_events._system_restart.get())
			{
				ESP.restart();
			}
			SYSTEM::process();
			CLI::process();
			DISPLAY13::process();
			/*
			   for (int i = 0; i < 10; ++i)
			   {
			   int raw = adc1_get_raw(ADC1_CHANNEL_0);
			   esp_adc_cal_characteristics_t adc_chars;
			   esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_0, ADC_WIDTH_BIT_12, 1100, &adc_chars);
			   int voltage = esp_adc_cal_raw_to_voltage(raw, &adc_chars);
			   Serial.print(voltage / 1000.0);
			   Serial.print(", ");
			   }
			   Serial.println();
			   */
			vTaskDelay(__app_main_delay / portTICK_RATE_MS );
		}
	}

	/*
	   ROBO_Oregon Oregon;

	   extern "C" void app_main()
	   {
	// Initialization
	initArduino();
	Serial.begin(__SERIAL_speed);
	while (!Serial);
	Oregon.initialize(4);
	Serial.println("Initialized");
	for (;;)
	{
	vTaskDelay(__app_main_delay / portTICK_RATE_MS * 100);
	}
	}
	*/
}
