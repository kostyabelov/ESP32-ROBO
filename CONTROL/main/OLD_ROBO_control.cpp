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
	static constexpr auto DEVICE_NAME = "ROBOHOME CONTROL";
	static constexpr auto FIRMWARE_VERSION = "2.1.0";
	static constexpr auto SERIAL_2_SPEED = 115200;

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
				static constexpr auto RECONNECT_TIMEOUT = 5000;
				static constexpr auto DISPLAY_UPDATE_INTERVAL = 1000;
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
					if (last_state != _state || current_millis - _last_display_updated >= DISPLAY_UPDATE_INTERVAL)
					{
						_last_display_updated = current_millis;
						_events._display_WiFi.set();
					}
					if (__states::disconnected == _state && current_millis - _last_connect_attempt >= RECONNECT_TIMEOUT)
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
				static constexpr auto DISPLAY_UPDATE_INTERVAL = 1000;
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
					if (current_millis - _last_display_updated >= DISPLAY_UPDATE_INTERVAL)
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
						STATE_NONE,
						STATE_PROCESSING,
						STATE_FAILED
					};
				private:
					ROBO_SNTP _SNTP;
					unsigned long _last_request_millis = 0;
					unsigned long _next_request_interval_millis = 0;
					state _state = STATE_NONE;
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
										_state = STATE_PROCESSING;
										_SNTP.set_host_name(_settings.get_NTP_host());
										_SNTP.set_TZ(_settings.get_TZ());
										_SNTP.request();
										_events._display_SNTP.set();
									}
									break;
								case ROBO_SNTP::__state_success:
									{
										_state = STATE_NONE;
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
										_state = STATE_FAILED;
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
					static constexpr auto DAYS = "Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0Sun\0";
					static constexpr auto DAYS_LENGTH = 4;
					static constexpr auto MAX_DAY = 7;
					static constexpr auto REQUEST_INTERVAL = 50;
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
						return DAYS + (((_DS3231.get_day() > MAX_DAY) | (_DS3231.get_day() == 0) ? MAX_DAY : _DS3231.get_day()) - 1) * DAYS_LENGTH;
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
						if (0 == _last_request || current_millis - _last_request >= REQUEST_INTERVAL)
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
				static constexpr auto RF433_PIN = 4;
				static constexpr auto UPDATE_INTERVAL = 10000;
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
					_Oregon.initialize(RF433_PIN);
				}
				void process() override
				{
					unsigned long current_millis = millis();
					if (0 == _last_update || current_millis - _last_update >= UPDATE_INTERVAL)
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
					static constexpr auto DIVIDER = '/';
					static constexpr auto HUMIDITY = 'H';
					static constexpr auto TEMPERATURE = 'T';
					static constexpr auto BATTERY_LOW = 'B';
					String _humidity;
					String _temperature;
					String _battery_low;
				public:
					void initialize() override
					{
						// Common prefix
						String prefix = String() + _settings.get_MQTT_site() + DIVIDER + _settings.get_MQTT_unit() + DIVIDER;
						// Climate
						_humidity = prefix + HUMIDITY;
						_temperature = prefix + TEMPERATURE;
						_battery_low = prefix + BATTERY_LOW;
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
					static constexpr auto HEATER_OFF = 0;
					static constexpr auto HEATER_ON = 1;
					static constexpr auto TEXT_SIZE = 32;
					static constexpr auto TAG = "MQTT";
					static esp_mqtt_client_config_t _mqtt_client_config;
					static esp_mqtt_client_handle_t _mqtt_client;
					static char _text[TEXT_SIZE];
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
						snprintf(_text, TEXT_SIZE, "%d", value);
						publish(topic, _text);
					}
					static void publish_int(const String& topic, const int value)
					{
						snprintf(_text, TEXT_SIZE, "%d", value);
						publish(topic, _text);
					}
					static void publish_float(const String& topic, const double value)
					{
						snprintf(_text, TEXT_SIZE, "%.1f", value);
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
								publish_all(UNCONDITIONALLY);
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
			char client::_text[client::TEXT_SIZE];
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
				static constexpr const auto TIMER_ID = 0;
				static constexpr const auto TIMER_PRESCALER = 80;
				static constexpr const auto TIMER_COUNTER = 1000;
			private:
				static hw_timer_t* _timer;
				static portMUX_TYPE _mutex;
				static void IRAM_ATTR ISR();
			public:
				void initialize() override
				{
					if (NULL == _timer)
					{
						_timer = timerBegin(TIMER_ID, TIMER_PRESCALER, true);
						timerAttachInterrupt(_timer, &ISR, true);
						timerAlarmWrite(_timer, TIMER_COUNTER, true);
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
		static constexpr auto SPACE = ' ';
		struct __specials
		{
			static constexpr auto SPACE = '\x01';
			static constexpr auto DISCONNECTED = '\x02';
			static constexpr auto CONNECTED = '\x03';
			static constexpr auto PAUSED = '\x04';
			static constexpr auto ON = '\x05';
			static constexpr auto OFF = '\x06';
			static constexpr auto STOP = '\x07';
			static constexpr auto ON_OFF = '\x08';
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
				static constexpr auto HEADER = "WiFi";
				static constexpr auto SCALE_SIZE = 6;
				struct __cursors
				{
					static constexpr auto X = 0;
					static constexpr auto Y = 0;
					static constexpr auto SCALE_X = 9;
				};
				struct __characters
				{
					static constexpr auto EMPTY = 1;
					static constexpr auto SCALE = 2;
					static constexpr auto NOT_CONNECTED = 8;
				};
				struct __RSSI
				{
					static constexpr auto LEVEL_1 = -85;
					static constexpr auto LEVEL_2 = -80;
					static constexpr auto LEVEL_3 = -75;
					static constexpr auto LEVEL_4 = -70;
					static constexpr auto LEVEL_5 = -60;
					static constexpr auto LEVEL_6 = -50;
				};
				static constexpr auto TEXT_SIZE = 7;
				char _text[TEXT_SIZE];
			public:
				void initialize() override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(_text, TEXT_SIZE, HEADER);
					_ST7789.print(_text);
					process(UNCONDITIONALLY);
				}
				void process(const bool is_unconditionally = false) override
				{
					if (_events._display_WiFi.get(is_unconditionally))
					{
						_ST7789.set_font(ROBO_ST7789::_font_3x8_RSSI);
						_ST7789.set_cursor(__cursors::SCALE_X, __cursors::Y);
						_ST7789.set_color(ROBO_ST7789::__color_WHITE);
						uint8_t scale_level = 0;
						if (SYSTEM::_WIFI.connected())
						{
							long RSSI = SYSTEM::_WIFI.get_RSSI();
							scale_level += RSSI >= __RSSI::LEVEL_1;
							scale_level += RSSI >= __RSSI::LEVEL_2;
							scale_level += RSSI >= __RSSI::LEVEL_3;
							scale_level += RSSI >= __RSSI::LEVEL_4;
							scale_level += RSSI >= __RSSI::LEVEL_5;
							scale_level += RSSI >= __RSSI::LEVEL_6;
							_ST7789.set_color(ROBO_ST7789::__color_GREEN);
						}
						else
						{
							_ST7789.set_color(ROBO_ST7789::__color_RED);
						}
						for (uint8_t i = 0; i < SCALE_SIZE; ++i)
						{
							_text[i] = SYSTEM::_WIFI.connected() ? (i < scale_level ? char(__characters::SCALE + i) : __characters::EMPTY) : char(__characters::NOT_CONNECTED + i);
						}
						_text[SCALE_SIZE] = '\0';
						_ST7789.print(_text);
					}
				}
		} _WIFI;
		// DISPLAY13::GSM
		class GSM: public area
		{
			private:
				static constexpr auto HEADER = "GSM";
				static constexpr auto SCALE_SIZE = 6;
				struct __cursors
				{
					static constexpr auto X = 8;
					static constexpr auto Y = 0;
					static constexpr auto SCALE_X = 23;
				};
				struct __characters
				{
					static constexpr auto EMPTY = 1;
					static constexpr auto SCALE = 2;
					static constexpr auto NOT_CONNECTED = 8;
				};
				struct __RSSI
				{
					static constexpr auto LEVEL_1 = -110;
					static constexpr auto LEVEL_2 = -100;
					static constexpr auto LEVEL_3 = -90;
					static constexpr auto LEVEL_4 = -80;
					static constexpr auto LEVEL_5 = -70;
					static constexpr auto LEVEL_6 = -60;
				};
				static constexpr auto TEXT_SIZE = 7;
				char _text[TEXT_SIZE];
			public:
				void initialize() override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(_text, TEXT_SIZE, HEADER);
					_ST7789.print(_text);
					process(UNCONDITIONALLY);
				}
				void process(const bool is_unconditionally = false) override
				{
					if (_events._display_GSM.get(is_unconditionally))
					{
						_ST7789.set_font(ROBO_ST7789::_font_3x8_RSSI);
						_ST7789.set_cursor(__cursors::SCALE_X, __cursors::Y);
						_ST7789.set_color(ROBO_ST7789::__color_WHITE);
						uint8_t scale_level = 0;
						if (SYSTEM::_GSM.connected())
						{
							long RSSI = SYSTEM::_GSM.get_RSSI();
							scale_level += RSSI >= __RSSI::LEVEL_1;
							scale_level += RSSI >= __RSSI::LEVEL_2;
							scale_level += RSSI >= __RSSI::LEVEL_3;
							scale_level += RSSI >= __RSSI::LEVEL_4;
							scale_level += RSSI >= __RSSI::LEVEL_5;
							scale_level += RSSI >= __RSSI::LEVEL_6;
							_ST7789.set_color(ROBO_ST7789::__color_GREEN);
						}
						else
						{
							_ST7789.set_color(ROBO_ST7789::__color_RED);
						}
						for (uint8_t i = 0; i < SCALE_SIZE; ++i)
						{
							_text[i] = SYSTEM::_GSM.connected() ? (i < scale_level ? char(__characters::SCALE + i) : __characters::EMPTY) : char(__characters::NOT_CONNECTED + i);
						}
						_text[SCALE_SIZE] = '\0';
						_ST7789.print(_text);
					}
				}
		} _GSM;
		// DISPLAY13::MQTT
		class MQTT: public area
		{
			private:
				static constexpr auto HEADER = "MQTT";
				struct __cursors
				{
					static constexpr auto X = 15;
					static constexpr auto STATE_X = 19;
					static constexpr auto Y = 0;
				};
				static constexpr auto TEXT_SIZE = 5;
				char _text[TEXT_SIZE];
			public:
				void initialize() override
				{
					_ST7789.set_font(ROBO_ST7789::_font_6x8);
					_ST7789.set_cursor(__cursors::X, __cursors::Y);
					_ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(_text, TEXT_SIZE, HEADER);
					_ST7789.print(_text);
					process(UNCONDITIONALLY);
				};
				void process(const bool is_unconditionally = false) override
				{
					if (_events._display_MQTT.get(is_unconditionally))
					{
						_ST7789.set_font(ROBO_ST7789::_font_6x8_special);
						_ST7789.set_cursor(__cursors::STATE_X, __cursors::Y);
						_ST7789.set_color(ROBO_ST7789::__color_WHITE);
						if (SYSTEM::MQTT::_client.connected())
						{
							_ST7789.set_color(ROBO_ST7789::__color_GREEN);
							_ST7789.print(__specials::CONNECTED);
						}
						else
						{
							_ST7789.set_color(ROBO_ST7789::__color_RED);
							_ST7789.print(__specials::DISCONNECTED);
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
					process(UNCONDITIONALLY);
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
									_ST7789.print(__specials::CONNECTED);
									_ST7789.print(__specials::CONNECTED);
									break;
								}
							case SYSTEM::DATE_TIME::SNTP::__state_failed:
								{
									_ST7789.set_color(ROBO_ST7789::__color_RED);
									_ST7789.print(__specials::DISCONNECTED);
									_ST7789.print(__specials::DISCONNECTED);
									break;
								}
							case SYSTEM::DATE_TIME::SNTP::__state_none:
								{
									_ST7789.print(__specials::SPACE);
									_ST7789.print(__specials::SPACE);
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
		static constexpr auto TEXT_SIZE = 9;
		char _text[TEXT_SIZE];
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
		snprintf(_text, TEXT_SIZE, "-----");
		}
		else
		{
		snprintf(_text, TEXT_SIZE, "%c%4.1f", temperature < 0 ? '-' : '+', abs(temperature));
		}
		_ST7789.print(_text);
		}
		if (_events._display._sensors._humidity.get(is_unconditionally))
		{
		double humidity = SYSTEM::_sensors.get_humidity();
		_ST7789.set_cursor(__cursors::value_X, __cursors::humidity_Y);
		if (isnan(humidity))
		{
		snprintf(_text, TEXT_SIZE, "-----");
		}
		else
		{
		snprintf(_text, TEXT_SIZE, "%5.1f", humidity);
		}
		_ST7789.print(_text);
		}
		if (_events._display._sensors._pressure.get(is_unconditionally))
		{
		double pressure = SYSTEM::_sensors.get_pressure();
		_ST7789.set_cursor(__cursors::value_X, __cursors::pressure_Y);
		if (isnan(pressure))
		{
		snprintf(_text, TEXT_SIZE, "-----");
	}
		else
		{
			snprintf(_text, TEXT_SIZE, "%5.1f", pressure);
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
				static constexpr auto HOUR_MINUTES_X = 0;
				static constexpr auto HOUR_MINUTES_Y = 1;
				static constexpr auto SECONDS_X = 10;
				static constexpr auto SECONDS_Y = 2;
				static constexpr auto DATE_X = 0;
				static constexpr auto DATE_Y = 5;
				static constexpr auto DAY_X = 9;
				static constexpr auto DAY_Y = 5;
			};
			static constexpr auto TEXT_SIZE = 9;
			char _text[TEXT_SIZE];
			// Hour, minutes
			void update_hour_minutes()
			{
				_ST7789.set_font(ROBO_ST7789::_font_12x16);
				_ST7789.set_cursor(cursors::HOUR_MINUTES_X, cursors::HOUR_MINUTES_Y);
				snprintf(_text, TEXT_SIZE, "%02d:%02d", SYSTEM::DATE_TIME::_RTC.get_hour(), SYSTEM::DATE_TIME::_RTC.get_minutes());
				_ST7789.print(_text);
			}
			// Seconds
			void update_seconds()
			{
				_ST7789.set_font(ROBO_ST7789::_font_6x8);
				_ST7789.set_cursor(cursors::SECONDS_X, cursors::SECONDS_Y);
				snprintf(_text, TEXT_SIZE, "%02d", SYSTEM::DATE_TIME::_RTC.get_seconds());
				_ST7789.print(_text);
			}
			// Date, month, year
			void update_date_month_year()
			{
				_ST7789.set_font(ROBO_ST7789::_font_6x8);
				_ST7789.set_cursor(cursors::DATE_X, cursors::DATE_Y);
				snprintf(_text, TEXT_SIZE, "%02d.%02d.%02d", SYSTEM::DATE_TIME::_RTC.get_date(), SYSTEM::DATE_TIME::_RTC.get_month(), SYSTEM::DATE_TIME::_RTC.get_year());
				_ST7789.print(_text);
			}
			// Day
			void update_day()
			{
				_ST7789.set_font(ROBO_ST7789::_font_6x8);
				_ST7789.set_cursor(cursors::DAY_X, cursors::DAY_Y);
				_ST7789.print(SYSTEM::DATE_TIME::_RTC.get_day_cstr());
			}
		public:
			void initialize() override
			{
				process(UNCONDITIONALLY);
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
		static constexpr auto TELNET_PORT = 23;
		static constexpr auto TELNET_TIMEOUT = 0;
		ROBO_CLI _CLI;
		WiFiServer _telnet_host(__telnet_port);
		WiFiClient _telnet_client;
		struct __messages
		{
			static constexpr auto NEED_TO_RESTART = "Warning: need to restart for changes to take affect";
			static constexpr auto NTP_SYNCHRONIZATION_FORCED = "NTP sychronization forced";
		};
		struct __commands
		{
			static constexpr auto NTP = "NTP";
			static constexpr auto RESTART = "RESTART";
			static constexpr auto SH = "SH";
			static constexpr auto SET = "SET";
			static constexpr auto UPDATE = "UPDATE";
		};
		struct __objects
		{
			static constexpr auto EEPROM = "EEPROM";
			static constexpr auto WI_FI = "WIFI";
			static constexpr auto SENSORS = "SENSORS";
			static constexpr auto DATE_TIME = "DATETIME";
			static constexpr auto RUNTIME = "RUNTIME";
		};
		struct __variables
		{
			static constexpr auto DEVICE_NAME = "DEVICENAME";
			static constexpr auto DEVICE_PASSWORD = "DEVICEPASSWORD";
			static constexpr auto WIFI_SSID = "WIFISSID";
			static constexpr auto WIFI_PASSWORD = "WIFIPASSWORD";
			static constexpr auto UPDATE_HOST = "UPDATEHOST";
			static constexpr auto UPDATE_BINARY = "UPDATEBINARY";
			static constexpr auto MQTT_HOST = "MQTTHOST";
			static constexpr auto MQTT_PORT = "MQTTPORT";
			static constexpr auto MQTT_LOGIN = "MQTTLOGIN";
			static constexpr auto MQTT_PASSWORD = "MQTTPASSWORD";
			static constexpr auto MQTT_ID = "MQTTID";
			static constexpr auto MQTT_SITE = "MQTTSITE";
			static constexpr auto MQTT_UNIT = "MQTTUNIT";
			static constexpr auto PUTTY = "PUTTY";
			static constexpr auto NTP_HOST = "NTPHOST";
			static constexpr auto NTP_REQUEST_INTERVAL = "NTPREQUESTINTERVAL";
			static constexpr auto NTP_RETRY_INTERVAL = "NTPRETRYINTERVAL";
			static constexpr auto TZ = "TIMEZONE";
		};
		struct __titles
		{
			struct EEPROM
			{
				static constexpr auto DEVICE_NAME = "Device name";
				static constexpr auto DEVICE_PASSWORD = "Device password";
				static constexpr auto WIFI_SSID = "WIFI SSID";
				static constexpr auto WIFI_PASSWORD = "WIFI password";
				static constexpr auto UPDATE_HOST = "Update host";
				static constexpr auto UPDATE_BINARY = "Update binary";
				static constexpr auto MQTT_HOST = "MQTT host";
				static constexpr auto MQTT_PORT = "MQTT port";
				static constexpr auto MQTT_LOGIN = "MQTT login";
				static constexpr auto MQTT_PASSWORD = "MQTT password";
				static constexpr auto MQTT_ID = "MQTT ID";
				static constexpr auto MQTT_SITE = "MQTT site";
				static constexpr auto MQTT_UNIT = "MQTT unit";
				static constexpr auto PUTTY = "PUTTY";
				static constexpr auto NTP_HOST = "NTP host";
				static constexpr auto NTP_REQUEST_INTERVAL = "NTP request interval";
				static constexpr auto NTP_RETRY_INTERVAL = "NTP retry interval";
				static constexpr auto TZ = "Time zone";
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
			struct sensors
			{
				static constexpr auto OREGON_ID = "Oregon ID";
				static constexpr auto CHANNEL = "Channel";
				static constexpr auto ROLLING_CODE = "Rolling code";
				static constexpr auto BATTERY_LOW = "Battery low";
				static constexpr auto TEMPERATURE = "Temperature (C)";
				static constexpr auto HUMIDITY = "Humidity (%)";
			};
			struct date_time
			{
				static constexpr auto DATE = "Date";
				static constexpr auto TIME = "Time";
			};
			struct runtime
			{
				static constexpr auto DEBUG_VALUE = "Debug value";
			};
		};
		struct __values
		{
			static constexpr auto CONNECTED = "connected";
			static constexpr auto NOT_CONNECTED = "not connected";
			static constexpr auto NO_DATA = "no data";
			static constexpr auto BOOL_TRUE = "1 (true)";
			static constexpr auto BOOL_FALSE = "0 (false)";
		};
		static constexpr auto PARAMETER_TITLE_LENGTH = 26;
		static void print_title_spaces(const char* name)
		{
			if (_settings.get_PUTTY())
			{
				int spaces = PARAMETER_TITLE_LENGTH - strlen(name) - 1;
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
			print_parameter(name, isnan(value) ? __values::NO_DATA : String(value));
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
			print_parameter(name, value ? __values::BOOL_TRUE : __values::BOOL_FALSE);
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
			_CLI.serial()->println(__messages::NEED_TO_RESTART);
		}
		static void message_NTP_synchronization_forced()
		{
			_CLI.serial()->println(__messages::NTP_SYNCHRONIZATION_FORCED);
		}
		// CLI::sh
		class sh
		{
			public:
				struct __sections
				{
					static constexpr auto EEPROM = "EEPROM";
					static constexpr auto WIFI = "WIFI";
					static constexpr auto SENSORS = "SENSORS";
					static constexpr auto DATE_TIME = "DATE, TIME";
					static constexpr auto RUNTIME = "RUNTIME";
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
					print_parameter(__titles::EEPROM::DEVICE_NAME, _settings.get_device_name());
					print_parameter(__titles::EEPROM::DEVICE_PASSWORD, _settings.get_device_password());
					print_parameter(__titles::EEPROM::WIFI_SSID, _settings.get_WIFI_SSID());
					print_parameter(__titles::EEPROM::WIFI_PASSWORD, _settings.get_WIFI_password());
					print_parameter(__titles::EEPROM::UPDATE_HOST, _settings.get_update_host());
					print_parameter(__titles::EEPROM::UPDATE_BINARY, _settings.get_update_binary());
					print_parameter(__titles::EEPROM::MQTT_HOST, _settings.get_MQTT_host());
					print_parameter(__titles::EEPROM::MQTT_PORT, _settings.get_MQTT_port());
					print_parameter(__titles::EEPROM::MQTT_LOGIN, _settings.get_MQTT_login());
					print_parameter(__titles::EEPROM::MQTT_PASSWORD, _settings.get_MQTT_password());
					print_parameter(__titles::EEPROM::MQTT_ID, _settings.get_MQTT_ID());
					print_parameter(__titles::EEPROM::MQTT_SITE, _settings.get_MQTT_site());
					print_parameter(__titles::EEPROM::MQTT_UNIT, _settings.get_MQTT_unit());
					print_parameter(__titles::EEPROM::NTP_HOST, _settings.get_NTP_host());
					print_parameter(__titles::EEPROM::NTP_REQUEST_INTERVAL, _settings.get_NTP_request_interval());
					print_parameter(__titles::EEPROM::NTP_RETRY_INTERVAL, _settings.get_NTP_retry_interval());
					print_parameter(__titles::EEPROM::TZ, _settings.get_TZ());
					print_parameter(__titles::EEPROM::PUTTY, _settings.get_PUTTY());
				}
				static void WIFI(const bool header_flag = false)
				{
					print_section(__sections::WIFI, header_flag);
					print_parameter(__titles::WIFI::STATUS, WiFi.isConnected() ? __values::CONNECTED : __values::NOT_CONNECTED);
					if (WiFi.isConnected())
					{
						print_parameter(__titles::WIFI::SSID, SYSTEM::_WIFI.get_SSID());
						print_parameter(__titles::WIFI::RSSI, SYSTEM::_WIFI.get_RSSI());
						print_parameter(__titles::WIFI::MAC_ADDRESS, WiFi.macAddress());
						print_parameter(__titles::WIFI::IP_ADDRESS, WiFi.localIP());
						print_parameter(__titles::WIFI::NETMASK, WiFi.subnetMask());
						print_parameter(__titles::WIFI::GATEWAY, WiFi.gatewayIP());
						print_parameter(__titles::WIFI::DNS, WiFi.dnsIP());
					}
				}
				static void sensors(const bool header_flag = false)
				{
					print_section(__sections::SENSORS, header_flag);
					print_parameter(__titles::sensors::TEMPERATURE, SYSTEM::_Oregon.get_temperature());
					print_parameter(__titles::sensors::HUMIDITY, SYSTEM::_Oregon.get_humidity());
					print_parameter(__titles::sensors::BATTERY_LOW, SYSTEM::_Oregon.get_battery_low());
				}
				static void date_time(const bool header_flag = false)
				{
					static constexpr auto TEXT_SIZE = 14;
					char text[TEXT_SIZE];
					print_section(__sections::DATE_TIME, header_flag);
					snprintf(text, TEXT_SIZE, "%02d.%02d.%02d, %s", SYSTEM::DATE_TIME::_RTC.get_date(), SYSTEM::DATE_TIME::_RTC.get_month(), SYSTEM::DATE_TIME::_RTC.get_year(), SYSTEM::DATE_TIME::_RTC.get_day_cstr());
					print_parameter(__titles::date_time::DATE, text);
					snprintf(text, TEXT_SIZE, "%02d:%02d.%02d", SYSTEM::DATE_TIME::_RTC.get_hour(), SYSTEM::DATE_TIME::_RTC.get_minutes(), SYSTEM::DATE_TIME::_RTC.get_seconds());
					print_parameter(__titles::date_time::TIME, text);
				}
				static void runtime(const bool header_flag = false)
				{
					print_section(__sections::RUNTIME, header_flag);
					print_parameter(__titles::runtime::DEBUG_VALUE, isnan(_debug_value) ? __values::NO_DATA : String(_debug_value));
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
						else if (token == __objects::WI_FI)
						{
							WIFI();
						}
						else if (token == __objects::SENSORS)
						{
							sensors();
						}
						else if (token == __objects::DATE_TIME)
						{
							date_time();
						}
						else if (token == __objects::RUNTIME)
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
					print_variable(name, value ? __values::BOOL_TRUE : __values::BOOL_FALSE);
				}
			public:
				// Device name
				static void device_name(const String& value)
				{
					_settings.set_device_name(value.c_str());
					print_variable(__titles::EEPROM::DEVICE_NAME, _settings.get_device_name());
					_events._system_CLI_device_name.set();
				}
				// Device password
				static void device_password(const String& value)
				{
					_settings.set_device_password(value.c_str());
					print_variable(__titles::EEPROM::DEVICE_PASSWORD, _settings.get_device_password());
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
					print_variable(__titles::EEPROM::WIFI_PASSWORD, _settings.get_WIFI_password());
					message_need_to_restart();
				}
				// Update host
				static void update_host(const String& value)
				{
					_settings.set_update_host(value.c_str());
					print_variable(__titles::EEPROM::UPDATE_HOST, _settings.get_update_host());
				}
				// Update binary
				static void update_binary(const String& value)
				{
					_settings.set_update_binary(value.c_str());
					print_variable(__titles::EEPROM::UPDATE_BINARY, _settings.get_update_binary());
				}
				// MQTT host
				static void MQTT_host(const String& value)
				{
					_settings.set_MQTT_host(value.c_str());
					print_variable(__titles::EEPROM::MQTT_HOST, _settings.get_MQTT_host());
					message_need_to_restart();
				}
				// MQTT port
				static void MQTT_port(const String& value)
				{
					_settings.set_MQTT_port(value.toInt());
					print_variable(__titles::EEPROM::MQTT_PORT, _settings.get_MQTT_port());
					message_need_to_restart();
				}
				// MQTT login
				static void MQTT_login(const String& value)
				{
					_settings.set_MQTT_login(value.c_str());
					print_variable(__titles::EEPROM::MQTT_LOGIN, _settings.get_MQTT_login());
					message_need_to_restart();
				}
				// MQTT password
				static void MQTT_password(const String& value)
				{
					_settings.set_MQTT_password(value.c_str());
					print_variable(__titles::EEPROM::MQTT_PASSWORD, _settings.get_MQTT_password());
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
					print_variable(__titles::EEPROM::MQTT_SITE, _settings.get_MQTT_site());
					message_need_to_restart();
				}
				// MQTT unit
				static void MQTT_unit(const String& value)
				{
					_settings.set_MQTT_unit(value.c_str());
					print_variable(__titles::EEPROM::MQTT_UNIT, _settings.get_MQTT_unit());
					message_need_to_restart();
				}
				// NTP host
				static void NTP_host(const String& value)
				{
					_settings.set_NTP_host(value.c_str());
					print_variable(__titles::EEPROM::NTP_HOST, _settings.get_NTP_host());
					message_NTP_synchronization_forced();
					_events._system_SNTP.set();
				}
				// NTP request interval
				static void NTP_request_interval(const String& value)
				{
					_settings.set_NTP_request_interval(value.toInt());
					print_variable(__titles::EEPROM::NTP_REQUEST_INTERVAL, _settings.get_NTP_request_interval());
					message_NTP_synchronization_forced();
					_events._system_SNTP.set();
				}
				// NTP retry interval
				static void NTP_retry_interval(const String& value)
				{
					_settings.set_NTP_retry_interval(value.toInt());
					print_variable(__titles::EEPROM::NTP_RETRY_INTERVAL, _settings.get_NTP_retry_interval());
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
					if (variable == __variables::DEVICE_NAME)
					{
						device_name(value);
						return;
					}
					if (variable == __variables::DEVICE_PASSWORD)
					{
						device_password(value);
						return;
					}
					if (variable == __variables::WIFI_SSID)
					{
						WIFI_SSID(value);
						return;
					}
					if (variable == __variables::WIFI_PASSWORD)
					{
						WIFI_password(value);
						return;
					}
					if (variable == __variables::UPDATE_HOST)
					{
						update_host(value);
						return;
					}
					if (variable == __variables::UPDATE_BINARY)
					{
						update_binary(value);
						return;
					}
					if (variable == __variables::MQTT_HOST)
					{
						MQTT_host(value);
						return;
					}
					if (variable == __variables::MQTT_PORT)
					{
						MQTT_port(value);
						return;
					}
					if (variable == __variables::MQTT_LOGIN)
					{
						MQTT_login(value);
						return;
					}
					if (variable == __variables::MQTT_PASSWORD)
					{
						MQTT_password(value);
						return;
					}
					if (variable == __variables::MQTT_ID)
					{
						MQTT_ID(value);
						return;
					}
					if (variable == __variables::MQTT_SITE)
					{
						MQTT_site(value);
						return;
					}
					if (variable == __variables::MQTT_UNIT)
					{
						MQTT_unit(value);
						return;
					}
					if (variable == __variables::NTP_HOST)
					{
						NTP_host(value);
						return;
					}
					if (variable == __variables::NTP_REQUEST_INTERVAL)
					{
						NTP_request_interval(value);
						return;
					}
					if (variable == __variables::NTP_RETRY_INTERVAL)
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
				static constexpr auto HTTP_PORT = 80;
				static constexpr auto HTTP_TIMEOUT = 3000;
				static constexpr auto HTTP_RESPONSE = "HTTP/1.1";
				static constexpr auto HTTP_200 = "200";
				static constexpr auto HTTP_CONTENT_LENGTH_HEADER = "Content-Length: ";
				static constexpr auto HTTP_CONTENT_TYPE_HEADER = "Content-Type: ";
				static constexpr auto HTTP_CONTENT_TYPE_OCTET_STREAM = "application/octet-stream";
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
						if (!client.connect(host.c_str(), HTTP_PORT))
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
							if (millis() - timeout >= HTTP_TIMEOUT)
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
							if (line.startsWith(HTTP_RESPONSE))
							{
								if (line.indexOf(HTTP_200) < 0)
								{
									_CLI.serial()->println("Bad HTTP response");
									break;
								}
							}
							if (line.startsWith(HTTP_CONTENT_LENGTH_HEADER))
							{
								content_length = atol((get_header_value(line, HTTP_CONTENT_LENGTH_HEADER)).c_str());
							}
							if (line.startsWith(HTTP_CONTENT_TYPE_HEADER))
							{
								String content_type = get_header_value(line, HTTP_CONTENT_TYPE_HEADER);
								if (content_type == HTTP_CONTENT_TYPE_OCTET_STREAM)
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
			_CLI.serial()->println(DEVICE_NAME);
			_CLI.serial()->print("Firmware version: ");
			_CLI.serial()->println(FIRMWARE_VERSION);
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
				_telnet_client.setTimeout(TELNET_TIMEOUT);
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
							else if (token == __commands::RESTART)
							{
								_events._system_restart.set();
							}
							else if (token == __commands::SH)
							{
								sh::process();
							}
							else if (token == __commands::SET)
							{
								set::process();
							}
							else if (token == __commands::UPDATE)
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

	static constexpr auto SETTINGS_WRITE_DELAY = 100;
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
			vTaskDelay(SETTINGS_WRITE_DELAY / portTICK_RATE_MS);
		}
	}

	static constexpr auto APP_MAIN_DELAY = 20;
	extern "C" void app_main()
	{
		// Initialization
		initArduino();
		Serial.begin(__SERIAL_speed);
		while (!Serial);
		Serial2.begin(SERIAL_2_SPEED);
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
			vTaskDelay(APP_MAIN_DELAY / portTICK_RATE_MS );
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
