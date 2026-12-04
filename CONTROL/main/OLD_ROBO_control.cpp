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
			ROBO_event display_GSM_;
			// display_sensors
			ROBO_event display_sensors_battery_low_;
			// MQTT_sensors
			ROBO_event MQTT_sensors_battery_low_;
	} event_flags;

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

	} global_settings(event_flags._system_settings);
	ROBO_storage storage(&global_settings);

	// SYSTEM
	namespace SYSTEM
	{
		// SYSTEM::WIFI
		class WIFI: public ROBO_thread
		{
			private:
				static constexpr auto RECONNECT_TIMEOUT = 5000;
				static constexpr auto DISPLAY_UPDATE_INTERVAL = 1000;
				unsigned long last_display_updated_ = 0;
				unsigned long last_connect_attempt_ = 0;
				bool state_ = false;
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
					WiFi.begin(global_settings.get_WIFI_SSID(), global_settings.get_WIFI_password());
					WiFi.setSleep(false);
					state_ = connected();
					last_display_updated_ = current_millis;
					last_connect_attempt_ = current_millis;
					event_flags._display_WiFi.set();
				}
				void process() override
				{
					unsigned long current_millis = millis();
					bool last_state = state_;
					state_ = connected();
					if (last_state != state_ || current_millis - last_display_updated_ >= DISPLAY_UPDATE_INTERVAL)
					{
						last_display_updated_ = current_millis;
						event_flags._display_WiFi.set();
					}
					if (__states::disconnected == state_ && current_millis - last_connect_attempt_ >= RECONNECT_TIMEOUT)
					{
						last_connect_attempt_ = current_millis;
						WiFi.reconnect();
					}
				}
		} wifi;
		// GSM
		class GSM: public ROBO_thread
		{
			private:
				ROBO_SIM800L ROBO_SIM800L_;
				static constexpr auto DISPLAY_UPDATE_INTERVAL = 1000;
				unsigned long last_display_updated_ = 0;
			public:
				bool connected() const
				{
					return ROBO_SIM800L_.connected();
				}
				int get_RSSI() const
				{
					return ROBO_SIM800L_.get_RSSI_dBm();
				}
				void initialize() override
				{
					ROBO_SIM800L_.initialize();
				}
				void process() override
				{
					unsigned long current_millis = millis();
					ROBO_SIM800L_.process();
					if (current_millis - last_display_updated_ >= DISPLAY_UPDATE_INTERVAL)
					{
						last_display_updated_ = current_millis;
						event_flags.display_GSM_.set();
					}
				}
		} gsm;
		// DATE_TiME
		namespace DATE_TIME
		{
			// SYSTEM::DATE_TIME::common
			ROBO_DS3231 DS3231;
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
					ROBO_SNTP SNTP_;
					unsigned long last_request_millis_ = 0;
					unsigned long next_request_interval_millis_ = 0;
					state state_ = STATE_NONE;
				public:
					void initialize() override
					{
						SNTP_.begin();
						event_flags._system_SNTP.set();
					}
					state get_state() const
					{
						return state_;
					}
					void process() override
					{
						if (wifi.connected())
						{
							unsigned long current_millis = millis();
							switch (SNTP_.get_state())
							{
								case ROBO_SNTP::__state_none:
									if (event_flags._system_SNTP.get())
									{
										next_request_interval_millis_ = 0;
									}
									if (last_request_millis_ == 0 || (current_millis - last_request_millis_) > next_request_interval_millis_)
									{
										state_ = STATE_PROCESSING;
										SNTP_.set_host_name(global_settings.get_NTP_host());
										SNTP_.set_TZ(global_settings.get_TZ());
										SNTP_.request();
										event_flags._display_SNTP.set();
									}
									break;
								case ROBO_SNTP::__state_success:
									{
										state_ = STATE_NONE;
										SNTP_.clear();
										last_request_millis_ = current_millis;
										next_request_interval_millis_ = global_settings.get_NTP_request_interval() * __one_second_millis;
										DS3231.set_year(SNTP_.get_year());
										DS3231.set_month(SNTP_.get_month());
										DS3231.set_date(SNTP_.get_date());
										DS3231.set_day(SNTP_.get_day());
										DS3231.set_AM_PM_flag(false);
										DS3231.set_PM_flag(false);
										DS3231.set_hour(SNTP_.get_hour());
										DS3231.set_minutes(SNTP_.get_minutes());
										DS3231.set_seconds(SNTP_.get_seconds());
										DS3231.write_date_time();
										event_flags._display_date_time_date.set();
										event_flags._display_date_time_minutes.set();
										event_flags._display_date_time_seconds.set();
										event_flags._display_SNTP.set();
										break;
									}
								case ROBO_SNTP::__state_timeout:
								case ROBO_SNTP::__state_error:
									{
										state_ = STATE_FAILED;
										SNTP_.clear();
										last_request_millis_ = current_millis;
										next_request_interval_millis_ = global_settings.get_NTP_retry_interval() * __one_second_millis;
										event_flags._display_SNTP.set();
										break;
									}
								case ROBO_SNTP::__state_resolving:
								case ROBO_SNTP::__state_waiting:
									{
										SNTP_.process();
										break;
									}
							}
						}
					}
					void set_TZ(const int8_t TZ)
					{
						SNTP_.set_TZ(TZ);
						event_flags._system_SNTP.set();
					}
			} sntp;
			// SYSTEM::DATE_TIME::RTC
			class RTC: public ROBO_thread
			{
				public:
					static constexpr auto DAYS = "Mon\0Tue\0Wed\0Thu\0Fri\0Sat\0Sun\0";
					static constexpr auto DAYS_LENGTH = 4;
					static constexpr auto MAX_DAY = 7;
					static constexpr auto REQUEST_INTERVAL = 50;
				private:
					unsigned long last_request_ = 0;
					uint8_t last_seconds_ = 0;
					uint8_t last_minutes_ = 0;
					uint8_t last_hour_ = 0;
					uint8_t last_date_ = 0;
				public:
					void initialize() override
					{
						DS3231.initialize();
					}
					uint8_t get_date() const
					{
						return DS3231.get_date();
					}
					uint8_t get_month() const
					{
						return DS3231.get_month();
					}
					uint8_t get_year() const
					{
						return DS3231.get_year();
					}
					uint8_t get_day() const
					{
						return DS3231.get_day();
					}
					const char* get_day_cstr()
					{
						return DAYS + (((DS3231.get_day() > MAX_DAY) | (DS3231.get_day() == 0) ? MAX_DAY : DS3231.get_day()) - 1) * DAYS_LENGTH;
					}
					uint8_t get_hour() const
					{
						return DS3231.get_hour();
					}
					uint8_t get_minutes() const
					{
						return DS3231.get_minutes();
					}
					uint8_t get_seconds() const
					{
						return DS3231.get_seconds();
					}
					void process() override
					{
						unsigned long current_millis = millis();
						if (0 == last_request_ || current_millis - last_request_ >= REQUEST_INTERVAL)
						{
							DS3231.read_date_time();
							last_request_ = current_millis;
							uint8_t current_date = DS3231.get_date();
							uint8_t current_minutes = DS3231.get_minutes();
							uint8_t current_seconds = DS3231.get_seconds();
							if (current_date != last_date_)
							{
								last_date_ = current_date;
								event_flags._display_date_time_date.set();
							}
							if (current_minutes != last_minutes_)
							{
								last_minutes_ = current_minutes;
								event_flags._display_date_time_minutes.set();
							}
							if (current_seconds != last_seconds_)
							{
								last_seconds_ = current_seconds;
								event_flags._display_date_time_seconds.set();
							}
						}
					}
			} rtc;
			void initialize()
			{
				rtc.initialize();
				sntp.initialize();
			}
			void process()
			{
				rtc.process();
				sntp.process();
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
		} sensor_module;
		*/
		// SYSTEM::Oregon
		class Oregon: public ROBO_thread
		{
			private:
				static constexpr auto RF433_PIN = 4;
				static constexpr auto UPDATE_INTERVAL = 10000;
				ROBO_Oregon Oregon_;
				ROBO_Oregon::sensor_data sensor_data_;
				unsigned long last_update_ = 0;
				bool waiting_ready = false;
			public:
				// Sensor id
				uint16_t get_id() const
				{
					return sensor_data_._id;
				}
				// Channel
				uint8_t get_channel() const
				{
					return sensor_data_._channel;
				}
				// Rolling code
				uint8_t get_rolling_code() const
				{
					return sensor_data_._rolling_code;
				}
				// Battery low 
				bool get_battery_low() const
				{
					return sensor_data_.battery_low_;
				}
				// Humidity
				double get_humidity() const
				{
					return sensor_data_.humidity_;
				}
				// Temperature
				double get_temperature() const
				{
					return sensor_data_.temperature_;
				}
				void initialize() override
				{
					Oregon_.initialize(RF433_PIN);
				}
				void process() override
				{
					unsigned long current_millis = millis();
					if (0 == last_update_ || current_millis - last_update_ >= UPDATE_INTERVAL)
					{
						sensor_data_ = Oregon_.get_sensor_data();
						event_flags._display_sensors_humidity.set();
						event_flags._display_sensors_temperature.set();
						event_flags.display_sensors_battery_low_.set();
						event_flags._MQTT_sensors_humidity.set();
						event_flags._MQTT_sensors_temperature.set();
						event_flags.MQTT_sensors_battery_low_.set();
						last_update_ = current_millis;
					}
				}
		} oregon;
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
					String humidity_;
					String temperature_;
					String battery_low_;
				public:
					void initialize() override
					{
						// Common prefix
						String prefix = String() + global_settings.get_MQTT_site() + DIVIDER + global_settings.get_MQTT_unit() + DIVIDER;
						// Climate
						humidity_ = prefix + HUMIDITY;
						temperature_ = prefix + TEMPERATURE;
						battery_low_ = prefix + BATTERY_LOW;
					}
					// Humidity
					const String& get_humidity() const
					{
						return humidity_;
					}
					// Temperature
					const String& get_temperature() const
					{
						return temperature_;
					}
					// Battery low
					const String& get_battery_low() const
					{
						return battery_low_;
					}
			} mqtt_topics;
			// SYSTEM::MQTT::client
			class client: public ROBO_thread
			{
				private:
					static constexpr auto HEATER_OFF = 0;
					static constexpr auto HEATER_ON = 1;
					static constexpr auto TEXT_SIZE = 32;
					static constexpr auto TAG = "MQTT";
					static esp_mqtt_client_config_t mqtt_client_config_;
					static esp_mqtt_client_handle_t mqtt_client_;
					static char text_[TEXT_SIZE];
					static bool is_connected_;
					bool is_started_ = false;
					static void subscribe_topic(const String& topic)
					{
						esp_mqtt_client_subscribe(mqtt_client_, topic.c_str(), 0);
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
						esp_mqtt_client_publish(mqtt_client_, topic.c_str(), value, 0, 1, 1);
					}
					static void publish_bool(const String& topic, const bool value)
					{
						snprintf(text_, TEXT_SIZE, "%d", value);
						publish(topic, text_);
					}
					static void publish_int(const String& topic, const int value)
					{
						snprintf(text_, TEXT_SIZE, "%d", value);
						publish(topic, text_);
					}
					static void publish_float(const String& topic, const double value)
					{
						snprintf(text_, TEXT_SIZE, "%.1f", value);
						publish(topic, text_);
					}
					// Humidity
					static void publish_humidity()
					{
						publish_float(mqtt_topics.get_humidity(), SYSTEM::oregon.get_humidity());
					}
					// Temperature
					static void publish_temperature()
					{
						publish_float(mqtt_topics.get_temperature(), SYSTEM::oregon.get_temperature());
					}
					// Battery low
					static void publish_battery_low()
					{
						publish_bool(mqtt_topics.get_battery_low(), SYSTEM::oregon.get_battery_low());
					}
					static void publish_all(const bool is_unconditionally = false)
					{
						// Humidity
						if (event_flags._MQTT_sensors_humidity.get(is_unconditionally))
						{
							publish_humidity();
						}
						// Temperature
						if (event_flags._MQTT_sensors_temperature.get(is_unconditionally))
						{
							publish_temperature();
						}
						// Battery low
						if (event_flags.MQTT_sensors_battery_low_.get(is_unconditionally))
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
								is_connected_ = true;
								event_flags._display_MQTT.set();
								break;
							case MQTT_EVENT_DISCONNECTED:
								ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
								is_connected_ = false;
								event_flags._display_MQTT.set();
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
						return is_connected_;
					}
					void initialize() override
					{
						mqtt_client_config_.host = global_settings.get_MQTT_host();
						mqtt_client_config_.port = global_settings.get_MQTT_port();
						mqtt_client_config_.client_id = global_settings.get_MQTT_ID();
						mqtt_client_config_.username = global_settings.get_MQTT_login();
						mqtt_client_config_.password = global_settings.get_MQTT_password();
						mqtt_client_ = esp_mqtt_client_init(&mqtt_client_config_);
						esp_mqtt_client_register_event(mqtt_client_, (esp_mqtt_event_id_t)ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
					}
					void process() override
					{
						if (wifi.connected() && !is_started_)
						{
							esp_mqtt_client_start(mqtt_client_);
							is_started_ = true;
						}
						if (connected())
						{
							mqtt_topics.process();
							publish_all();
						}
					}
			} mqtt_client;
			esp_mqtt_client_config_t client::mqtt_client_config_;
			esp_mqtt_client_handle_t client::mqtt_client_;
			char client::text_[client::TEXT_SIZE];
			bool client::is_connected_ = false;
			// MQTT::initialize()
			void initialize()
			{
				mqtt_topics.initialize();
				mqtt_client.initialize();
			}
			// MQTT::process()
			void process()
			{
				mqtt_topics.process();
				mqtt_client.process();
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
				static hw_timer_t* timer_;
				static portMUX_TYPE mutex_;
				static void IRAM_ATTR ISR();
			public:
				void initialize() override
				{
					if (NULL == timer_)
					{
						timer_ = timerBegin(TIMER_ID, TIMER_PRESCALER, true);
						timerAttachInterrupt(timer_, &ISR, true);
						timerAlarmWrite(timer_, TIMER_COUNTER, true);
						timerAlarmEnable(timer_);
					}
				}
		} system_timer;
		void IRAM_ATTR timer::ISR()
		{
			// Timer ISR
			/*
			   portENTER_CRITICAL_ISR(&_mutex);
			   portEXIT_CRITICAL_ISR(&_mutex);
			   */
		}
		hw_timer_t* timer::timer_ = NULL;
		portMUX_TYPE timer::mutex_ = portMUX_INITIALIZER_UNLOCKED;
		// SYSTEM::initialize()
		void initialize()
		{
			wifi.initialize();
			gsm.initialize();
			DATE_TIME::initialize();
			oregon.initialize();
			MQTT::initialize();
			system_timer.initialize();
		}
		// SYSTEM::process()
		void process()
		{
			wifi.process();
			gsm.process();
			DATE_TIME::process();
			oregon.process();
			MQTT::process();
		}
	};

	// DISPLAY13
	namespace DISPLAY13
	{
		// DISPLAY13::globals
		ROBO_ST7789 ST7789;
		static constexpr auto SPACE = ' ';
		struct SPECIALS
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
				struct CURSORS
				{
					static constexpr auto X = 0;
					static constexpr auto Y = 0;
					static constexpr auto SCALE_X = 9;
				};
				struct CHARACTERS
				{
					static constexpr auto EMPTY = 1;
					static constexpr auto SCALE = 2;
					static constexpr auto NOT_CONNECTED = 8;
				};
				struct RSSI
				{
					static constexpr auto LEVEL_1 = -85;
					static constexpr auto LEVEL_2 = -80;
					static constexpr auto LEVEL_3 = -75;
					static constexpr auto LEVEL_4 = -70;
					static constexpr auto LEVEL_5 = -60;
					static constexpr auto LEVEL_6 = -50;
				};
				static constexpr auto TEXT_SIZE = 7;
				char text_[TEXT_SIZE];
			public:
				void initialize() override
				{
					ST7789.set_font(ROBO_ST7789::_font_6x8);
					ST7789.set_cursor(CURSORS::X, CURSORS::Y);
					ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(text_, TEXT_SIZE, HEADER);
					ST7789.print(text_);
					process(UNCONDITIONALLY);
				}
				void process(const bool is_unconditionally = false) override
				{
					if (event_flags._display_WiFi.get(is_unconditionally))
					{
						ST7789.set_font(ROBO_ST7789::_font_3x8_RSSI);
						ST7789.set_cursor(CURSORS::SCALE_X, CURSORS::Y);
						ST7789.set_color(ROBO_ST7789::__color_WHITE);
						uint8_t scale_level = 0;
						if (SYSTEM::wifi.connected())
						{
							long RSSI = SYSTEM::wifi.get_RSSI();
							scale_level += RSSI >= RSSI::LEVEL_1;
							scale_level += RSSI >= RSSI::LEVEL_2;
							scale_level += RSSI >= RSSI::LEVEL_3;
							scale_level += RSSI >= RSSI::LEVEL_4;
							scale_level += RSSI >= RSSI::LEVEL_5;
							scale_level += RSSI >= RSSI::LEVEL_6;
							ST7789.set_color(ROBO_ST7789::__color_GREEN);
						}
						else
						{
							ST7789.set_color(ROBO_ST7789::__color_RED);
						}
						for (uint8_t i = 0; i < SCALE_SIZE; ++i)
						{
							text_[i] = SYSTEM::wifi.connected() ? (i < scale_level ? char(CHARACTERS::SCALE + i) : CHARACTERS::EMPTY) : char(CHARACTERS::NOT_CONNECTED + i);
						}
						text_[SCALE_SIZE] = '\0';
						ST7789.print(text_);
					}
				}
		} wifi;
		// DISPLAY13::GSM
		class GSM: public area
		{
			private:
				static constexpr auto HEADER = "GSM";
				static constexpr auto SCALE_SIZE = 6;
				struct CURSORS
				{
					static constexpr auto X = 8;
					static constexpr auto Y = 0;
					static constexpr auto SCALE_X = 23;
				};
				struct CHARACTERS
				{
					static constexpr auto EMPTY = 1;
					static constexpr auto SCALE = 2;
					static constexpr auto NOT_CONNECTED = 8;
				};
				struct RSSI
				{
					static constexpr auto LEVEL_1 = -110;
					static constexpr auto LEVEL_2 = -100;
					static constexpr auto LEVEL_3 = -90;
					static constexpr auto LEVEL_4 = -80;
					static constexpr auto LEVEL_5 = -70;
					static constexpr auto LEVEL_6 = -60;
				};
				static constexpr auto TEXT_SIZE = 7;
				char text_[TEXT_SIZE];
			public:
				void initialize() override
				{
					ST7789.set_font(ROBO_ST7789::_font_6x8);
					ST7789.set_cursor(CURSORS::X, CURSORS::Y);
					ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(text_, TEXT_SIZE, HEADER);
					ST7789.print(text_);
					process(UNCONDITIONALLY);
				}
				void process(const bool is_unconditionally = false) override
				{
					if (event_flags.display_GSM_.get(is_unconditionally))
					{
						ST7789.set_font(ROBO_ST7789::_font_3x8_RSSI);
						ST7789.set_cursor(CURSORS::SCALE_X, CURSORS::Y);
						ST7789.set_color(ROBO_ST7789::__color_WHITE);
						uint8_t scale_level = 0;
						if (SYSTEM::gsm.connected())
						{
							long RSSI = SYSTEM::gsm.get_RSSI();
							scale_level += RSSI >= RSSI::LEVEL_1;
							scale_level += RSSI >= RSSI::LEVEL_2;
							scale_level += RSSI >= RSSI::LEVEL_3;
							scale_level += RSSI >= RSSI::LEVEL_4;
							scale_level += RSSI >= RSSI::LEVEL_5;
							scale_level += RSSI >= RSSI::LEVEL_6;
							ST7789.set_color(ROBO_ST7789::__color_GREEN);
						}
						else
						{
							ST7789.set_color(ROBO_ST7789::__color_RED);
						}
						for (uint8_t i = 0; i < SCALE_SIZE; ++i)
						{
							text_[i] = SYSTEM::gsm.connected() ? (i < scale_level ? char(CHARACTERS::SCALE + i) : CHARACTERS::EMPTY) : char(CHARACTERS::NOT_CONNECTED + i);
						}
						text_[SCALE_SIZE] = '\0';
						ST7789.print(text_);
					}
				}
		} gsm;
		// DISPLAY13::MQTT
		class MQTT: public area
		{
			private:
				static constexpr auto HEADER = "MQTT";
				struct CURSORS
				{
					static constexpr auto X = 15;
					static constexpr auto STATE_X = 19;
					static constexpr auto Y = 0;
				};
				static constexpr auto TEXT_SIZE = 5;
				char text_[TEXT_SIZE];
			public:
				void initialize() override
				{
					ST7789.set_font(ROBO_ST7789::_font_6x8);
					ST7789.set_cursor(CURSORS::X, CURSORS::Y);
					ST7789.set_color(ROBO_ST7789::__color_WHITE);
					snprintf(text_, TEXT_SIZE, HEADER);
					ST7789.print(text_);
					process(UNCONDITIONALLY);
				};
				void process(const bool is_unconditionally = false) override
				{
					if (event_flags._display_MQTT.get(is_unconditionally))
					{
						ST7789.set_font(ROBO_ST7789::_font_6x8_special);
						ST7789.set_cursor(CURSORS::STATE_X, CURSORS::Y);
						ST7789.set_color(ROBO_ST7789::__color_WHITE);
						if (SYSTEM::MQTT::mqtt_client.connected())
						{
							ST7789.set_color(ROBO_ST7789::__color_GREEN);
							ST7789.print(SPECIALS::CONNECTED);
						}
						else
						{
							ST7789.set_color(ROBO_ST7789::__color_RED);
							ST7789.print(SPECIALS::DISCONNECTED);
						}
					}
				}
		} mqtt;
		// DISPLAY13::SNTP
		class SNTP: public area
		{
			private:
				struct CURSORS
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
					ST7789.set_font(ROBO_ST7789::_font_6x8_special);
					ST7789.set_cursor(CURSORS::X, CURSORS::Y);
					ST7789.set_color(ROBO_ST7789::__color_WHITE);
					if (event_flags._display_SNTP.get(is_unconditionally))
					{
						switch (SYSTEM::DATE_TIME::sntp.get_state())
						{
							case SYSTEM::DATE_TIME::SNTP::__state_processing:
								{
									ST7789.set_color(ROBO_ST7789::__color_GREEN);
									ST7789.print(SPECIALS::CONNECTED);
									ST7789.print(SPECIALS::CONNECTED);
									break;
								}
							case SYSTEM::DATE_TIME::SNTP::__state_failed:
								{
									ST7789.set_color(ROBO_ST7789::__color_RED);
									ST7789.print(SPECIALS::DISCONNECTED);
									ST7789.print(SPECIALS::DISCONNECTED);
									break;
								}
							case SYSTEM::DATE_TIME::SNTP::__state_none:
								{
									ST7789.print(SPECIALS::SPACE);
									ST7789.print(SPECIALS::SPACE);
									break;
								}
						}
					}
				}
		} sntp;
		/* ---
		// DISPLAY13::sensors
		class sensors: public area
		{
		private:
		struct HEADERS
		{
		static constexpr auto TEMPERATURE = 'T';
		static constexpr auto HUMIDITY = 'H';
		static constexpr auto PRESSURE = 'P';
		};
		struct CURSORS
		{
		static constexpr auto HEADER_X = 14;
		static constexpr auto VALUE_X = 16;
		static constexpr auto TEMPERATURE_Y = 2;
		static constexpr auto HUMIDITY_Y = 3;
		static constexpr auto PRESSURE_Y = 4;
		};
		static constexpr auto TEXT_SIZE = 9;
		char _text[TEXT_SIZE];
		public:
		void initialize() override
		{
		_ST7789.set_font(ROBO_ST7789::_font_6x8);
		_ST7789.set_cursor(CURSORS::HEADER_X, CURSORS::TEMPERATURE_Y);
		_ST7789.print(HEADERS::TEMPERATURE);
		_ST7789.set_cursor(CURSORS::HEADER_X, CURSORS::HUMIDITY_Y);
		_ST7789.print(HEADERS::HUMIDITY);
		_ST7789.set_cursor(CURSORS::HEADER_X, CURSORS::PRESSURE_Y);
		_ST7789.print(HEADERS::PRESSURE);
		process(__unconditionally);
		}
		void process(const bool is_unconditionally = false) override
		{
		_ST7789.set_font(ROBO_ST7789::_font_6x8);
		if (_events._display._sensors._temperature.get(is_unconditionally))
		{
		double temperature = SYSTEM::_sensors.get_temperature();
		_ST7789.set_cursor(CURSORS::VALUE_X, CURSORS::TEMPERATURE_Y);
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
		_ST7789.set_cursor(CURSORS::VALUE_X, CURSORS::HUMIDITY_Y);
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
		_ST7789.set_cursor(CURSORS::VALUE_X, CURSORS::PRESSURE_Y);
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
	} sensor_module;
	*/
		// DISPLAY13::date_time
		class date_time: public area
	{
		private:
			struct CURSORS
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
			char text_[TEXT_SIZE];
			// Hour, minutes
			void update_hour_minutes()
			{
				ST7789.set_font(ROBO_ST7789::_font_12x16);
				ST7789.set_cursor(CURSORS::HOUR_MINUTES_X, CURSORS::HOUR_MINUTES_Y);
				snprintf(text_, TEXT_SIZE, "%02d:%02d", SYSTEM::DATE_TIME::rtc.get_hour(), SYSTEM::DATE_TIME::rtc.get_minutes());
				ST7789.print(text_);
			}
			// Seconds
			void update_seconds()
			{
				ST7789.set_font(ROBO_ST7789::_font_6x8);
				ST7789.set_cursor(CURSORS::SECONDS_X, CURSORS::SECONDS_Y);
				snprintf(text_, TEXT_SIZE, "%02d", SYSTEM::DATE_TIME::rtc.get_seconds());
				ST7789.print(text_);
			}
			// Date, month, year
			void update_date_month_year()
			{
				ST7789.set_font(ROBO_ST7789::_font_6x8);
				ST7789.set_cursor(CURSORS::DATE_X, CURSORS::DATE_Y);
				snprintf(text_, TEXT_SIZE, "%02d.%02d.%02d", SYSTEM::DATE_TIME::rtc.get_date(), SYSTEM::DATE_TIME::rtc.get_month(), SYSTEM::DATE_TIME::rtc.get_year());
				ST7789.print(text_);
			}
			// Day
			void update_day()
			{
				ST7789.set_font(ROBO_ST7789::_font_6x8);
				ST7789.set_cursor(CURSORS::DAY_X, CURSORS::DAY_Y);
				ST7789.print(SYSTEM::DATE_TIME::rtc.get_day_cstr());
			}
		public:
			void initialize() override
			{
				process(UNCONDITIONALLY);
			}
			void process(const bool is_unconditionally = false) override
			{
				ST7789.set_color(ROBO_ST7789::__color_WHITE);
				if (event_flags._display_date_time_seconds.get(is_unconditionally))
				{
					update_seconds();
				}
				if (event_flags._display_date_time_minutes.get(is_unconditionally))
				{
					update_hour_minutes();
				}
				if (event_flags._display_date_time_date.get(is_unconditionally))
				{
					update_date_month_year();
					update_day();
				}
			}
	} date_time_display;
	// DISPLAY13::initialize()
	void initialize()
	{
		ST7789.initialize();
		ST7789.clear();
		ST7789.on();
		ST7789.set_font_scale(2);
		wifi.initialize();
		gsm.initialize();
		mqtt.initialize();
		sntp.initialize();
		/* ---
		   _sensors.initialize();
		   */
		date_time_display.initialize();
	}
	// DISPLAY13::process()
	void process()
	{
		wifi.process();
		gsm.process();
		mqtt.process();
		sntp.process();
		/* ---
		   _sensors.process();
		   */
		date_time_display.process();
	}
	}

	// CLI
	namespace CLI
	{
		// CLI::globals
		static constexpr auto TELNET_PORT = 23;
		static constexpr auto TELNET_TIMEOUT = 0;
		ROBO_CLI console;
		WiFiServer _telnet_host(__telnet_port);
		WiFiClient telnet_client;
		struct MESSAGES
		{
			static constexpr auto NEED_TO_RESTART = "Warning: need to restart for changes to take affect";
			static constexpr auto NTP_SYNCHRONIZATION_FORCED = "NTP sychronization forced";
		};
		struct COMMANDS
		{
			static constexpr auto NTP = "NTP";
			static constexpr auto RESTART = "RESTART";
			static constexpr auto SH = "SH";
			static constexpr auto SET = "SET";
			static constexpr auto UPDATE = "UPDATE";
		};
		struct OBJECTS
		{
			static constexpr auto EEPROM = "EEPROM";
			static constexpr auto WI_FI = "WIFI";
			static constexpr auto SENSORS = "SENSORS";
			static constexpr auto DATE_TIME = "DATETIME";
			static constexpr auto RUNTIME = "RUNTIME";
		};
		struct VARIABLES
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
		struct TITLES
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
			struct SENSORS
			{
				static constexpr auto OREGON_ID = "Oregon ID";
				static constexpr auto CHANNEL = "Channel";
				static constexpr auto ROLLING_CODE = "Rolling code";
				static constexpr auto BATTERY_LOW = "Battery low";
				static constexpr auto TEMPERATURE = "Temperature (C)";
				static constexpr auto HUMIDITY = "Humidity (%)";
			};
			struct DATE_TIME
			{
				static constexpr auto DATE = "Date";
				static constexpr auto TIME = "Time";
			};
			struct RUNTIME
			{
				static constexpr auto DEBUG_VALUE = "Debug value";
			};
		};
		struct VALUES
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
			if (global_settings.get_PUTTY())
			{
				int spaces = PARAMETER_TITLE_LENGTH - strlen(name) - 1;
				if (spaces > 0)
				{
					String s;
					for (int i = 0; i < spaces; ++i)
					{
						s += ' ';
					}
					console.serial()->print(s);
				}
			}
			else
			{
				console.serial()->print(' ');
			}
		}
		static void print_parameter(const char* name, const char* value)
		{
			console.serial()->print(name);
			console.serial()->print(':');
			print_title_spaces(name);
			console.serial()->println(value);
		}
		static void print_parameter(const char* name, const String& value)
		{
			print_parameter(name, value.c_str());
		}
		static void print_parameter(const char* name, const double value)
		{
			print_parameter(name, isnan(value) ? VALUES::NO_DATA : String(value));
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
			print_parameter(name, value ? VALUES::BOOL_TRUE : VALUES::BOOL_FALSE);
		}
		static void print_parameter(const char* name, const IPAddress& value)
		{
			console.serial()->print(name);
			console.serial()->print(':');
			print_title_spaces(name);
			console.serial()->println(value);
		}
		static void message_need_to_restart()
		{
			console.serial()->println(MESSAGES::NEED_TO_RESTART);
		}
		static void message_NTP_synchronization_forced()
		{
			console.serial()->println(MESSAGES::NTP_SYNCHRONIZATION_FORCED);
		}
		// CLI::sh
		class sh
		{
			public:
				struct SECTIONS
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
					console.serial()->print('[');
					console.serial()->print(name);
					console.serial()->print(']');
					console.serial()->println();
				}
				static void EEPROM(const bool header_flag = false)
				{
					print_section(SECTIONS::EEPROM, header_flag);
					print_parameter(TITLES::EEPROM::DEVICE_NAME, global_settings.get_device_name());
					print_parameter(TITLES::EEPROM::DEVICE_PASSWORD, global_settings.get_device_password());
					print_parameter(TITLES::EEPROM::WIFI_SSID, global_settings.get_WIFI_SSID());
					print_parameter(TITLES::EEPROM::WIFI_PASSWORD, global_settings.get_WIFI_password());
					print_parameter(TITLES::EEPROM::UPDATE_HOST, global_settings.get_update_host());
					print_parameter(TITLES::EEPROM::UPDATE_BINARY, global_settings.get_update_binary());
					print_parameter(TITLES::EEPROM::MQTT_HOST, global_settings.get_MQTT_host());
					print_parameter(TITLES::EEPROM::MQTT_PORT, global_settings.get_MQTT_port());
					print_parameter(TITLES::EEPROM::MQTT_LOGIN, global_settings.get_MQTT_login());
					print_parameter(TITLES::EEPROM::MQTT_PASSWORD, global_settings.get_MQTT_password());
					print_parameter(TITLES::EEPROM::MQTT_ID, global_settings.get_MQTT_ID());
					print_parameter(TITLES::EEPROM::MQTT_SITE, global_settings.get_MQTT_site());
					print_parameter(TITLES::EEPROM::MQTT_UNIT, global_settings.get_MQTT_unit());
					print_parameter(TITLES::EEPROM::NTP_HOST, global_settings.get_NTP_host());
					print_parameter(TITLES::EEPROM::NTP_REQUEST_INTERVAL, global_settings.get_NTP_request_interval());
					print_parameter(TITLES::EEPROM::NTP_RETRY_INTERVAL, global_settings.get_NTP_retry_interval());
					print_parameter(TITLES::EEPROM::TZ, global_settings.get_TZ());
					print_parameter(TITLES::EEPROM::PUTTY, global_settings.get_PUTTY());
				}
				static void WIFI(const bool header_flag = false)
				{
					print_section(SECTIONS::WIFI, header_flag);
					print_parameter(TITLES::WIFI::STATUS, WiFi.isConnected() ? VALUES::CONNECTED : VALUES::NOT_CONNECTED);
					if (WiFi.isConnected())
					{
						print_parameter(TITLES::WIFI::SSID, SYSTEM::wifi.get_SSID());
						print_parameter(TITLES::WIFI::RSSI, SYSTEM::wifi.get_RSSI());
						print_parameter(TITLES::WIFI::MAC_ADDRESS, WiFi.macAddress());
						print_parameter(TITLES::WIFI::IP_ADDRESS, WiFi.localIP());
						print_parameter(TITLES::WIFI::NETMASK, WiFi.subnetMask());
						print_parameter(TITLES::WIFI::GATEWAY, WiFi.gatewayIP());
						print_parameter(TITLES::WIFI::DNS, WiFi.dnsIP());
					}
				}
				static void sensors(const bool header_flag = false)
				{
					print_section(SECTIONS::SENSORS, header_flag);
					print_parameter(TITLES::SENSORS::TEMPERATURE, SYSTEM::oregon.get_temperature());
					print_parameter(TITLES::SENSORS::HUMIDITY, SYSTEM::oregon.get_humidity());
					print_parameter(TITLES::SENSORS::BATTERY_LOW, SYSTEM::oregon.get_battery_low());
				}
				static void date_time(const bool header_flag = false)
				{
					static constexpr auto TEXT_SIZE = 14;
					char text[TEXT_SIZE];
					print_section(SECTIONS::DATE_TIME, header_flag);
					snprintf(text, TEXT_SIZE, "%02d.%02d.%02d, %s", SYSTEM::DATE_TIME::rtc.get_date(), SYSTEM::DATE_TIME::rtc.get_month(), SYSTEM::DATE_TIME::rtc.get_year(), SYSTEM::DATE_TIME::rtc.get_day_cstr());
					print_parameter(TITLES::DATE_TIME::DATE, text);
					snprintf(text, TEXT_SIZE, "%02d:%02d.%02d", SYSTEM::DATE_TIME::rtc.get_hour(), SYSTEM::DATE_TIME::rtc.get_minutes(), SYSTEM::DATE_TIME::rtc.get_seconds());
					print_parameter(TITLES::DATE_TIME::TIME, text);
				}
				static void runtime(const bool header_flag = false)
				{
					print_section(SECTIONS::RUNTIME, header_flag);
					print_parameter(TITLES::RUNTIME::DEBUG_VALUE, isnan(_debug_value) ? VALUES::NO_DATA : String(_debug_value));
				}
				static void process()
				{
					if (2 == console.command_.tokens_quantity())
					{
						String token = console.command_.token(ROBO_CLI::command::__token_1);
						token.toUpperCase();
						if (token == OBJECTS::EEPROM)
						{
							EEPROM();
						}
						else if (token == OBJECTS::WI_FI)
						{
							WIFI();
						}
						else if (token == OBJECTS::SENSORS)
						{
							sensors();
						}
						else if (token == OBJECTS::DATE_TIME)
						{
							date_time();
						}
						else if (token == OBJECTS::RUNTIME)
						{
							runtime();
						}
						else
						{
							console.error();
						}
					}
					else
					{
						if (1 == console.command_.tokens_quantity())
						{
							EEPROM(true);
							WIFI(true);
							sensors(true);
							date_time(true);
							runtime(true);
						}
						else
						{
							console.error();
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
					console.serial()->print(name);
					console.serial()->print(": ");
					console.serial()->print(value);
					console.serial()->println();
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
					print_variable(name, value ? VALUES::BOOL_TRUE : VALUES::BOOL_FALSE);
				}
			public:
				// Device name
				static void device_name(const String& value)
				{
					global_settings.set_device_name(value.c_str());
					print_variable(TITLES::EEPROM::DEVICE_NAME, global_settings.get_device_name());
					event_flags._system_CLI_device_name.set();
				}
				// Device password
				static void device_password(const String& value)
				{
					global_settings.set_device_password(value.c_str());
					print_variable(TITLES::EEPROM::DEVICE_PASSWORD, global_settings.get_device_password());
				}
				// WIFI SSID
				static void WIFI_SSID(const String& value)
				{
					global_settings.set_WIFI_SSID(value.c_str());
					print_variable(TITLES::EEPROM::WIFI_SSID, global_settings.get_WIFI_SSID());
					message_need_to_restart();
				}
				// WIFI password
				static void WIFI_password(const String& value)
				{
					global_settings.set_WIFI_password(value.c_str());
					print_variable(TITLES::EEPROM::WIFI_PASSWORD, global_settings.get_WIFI_password());
					message_need_to_restart();
				}
				// Update host
				static void update_host(const String& value)
				{
					global_settings.set_update_host(value.c_str());
					print_variable(TITLES::EEPROM::UPDATE_HOST, global_settings.get_update_host());
				}
				// Update binary
				static void update_binary(const String& value)
				{
					global_settings.set_update_binary(value.c_str());
					print_variable(TITLES::EEPROM::UPDATE_BINARY, global_settings.get_update_binary());
				}
				// MQTT host
				static void MQTT_host(const String& value)
				{
					global_settings.set_MQTT_host(value.c_str());
					print_variable(TITLES::EEPROM::MQTT_HOST, global_settings.get_MQTT_host());
					message_need_to_restart();
				}
				// MQTT port
				static void MQTT_port(const String& value)
				{
					global_settings.set_MQTT_port(value.toInt());
					print_variable(TITLES::EEPROM::MQTT_PORT, global_settings.get_MQTT_port());
					message_need_to_restart();
				}
				// MQTT login
				static void MQTT_login(const String& value)
				{
					global_settings.set_MQTT_login(value.c_str());
					print_variable(TITLES::EEPROM::MQTT_LOGIN, global_settings.get_MQTT_login());
					message_need_to_restart();
				}
				// MQTT password
				static void MQTT_password(const String& value)
				{
					global_settings.set_MQTT_password(value.c_str());
					print_variable(TITLES::EEPROM::MQTT_PASSWORD, global_settings.get_MQTT_password());
					message_need_to_restart();
				}
				// MQTT ID
				static void MQTT_ID(const String& value)
				{
					global_settings.set_MQTT_ID(value.c_str());
					print_variable(TITLES::EEPROM::MQTT_ID, global_settings.get_MQTT_ID());
					message_need_to_restart();
				}
				// MQTT site
				static void MQTT_site(const String& value)
				{
					global_settings.set_MQTT_site(value.c_str());
					print_variable(TITLES::EEPROM::MQTT_SITE, global_settings.get_MQTT_site());
					message_need_to_restart();
				}
				// MQTT unit
				static void MQTT_unit(const String& value)
				{
					global_settings.set_MQTT_unit(value.c_str());
					print_variable(TITLES::EEPROM::MQTT_UNIT, global_settings.get_MQTT_unit());
					message_need_to_restart();
				}
				// NTP host
				static void NTP_host(const String& value)
				{
					global_settings.set_NTP_host(value.c_str());
					print_variable(TITLES::EEPROM::NTP_HOST, global_settings.get_NTP_host());
					message_NTP_synchronization_forced();
					event_flags._system_SNTP.set();
				}
				// NTP request interval
				static void NTP_request_interval(const String& value)
				{
					global_settings.set_NTP_request_interval(value.toInt());
					print_variable(TITLES::EEPROM::NTP_REQUEST_INTERVAL, global_settings.get_NTP_request_interval());
					message_NTP_synchronization_forced();
					event_flags._system_SNTP.set();
				}
				// NTP retry interval
				static void NTP_retry_interval(const String& value)
				{
					global_settings.set_NTP_retry_interval(value.toInt());
					print_variable(TITLES::EEPROM::NTP_RETRY_INTERVAL, global_settings.get_NTP_retry_interval());
					message_NTP_synchronization_forced();
					event_flags._system_SNTP.set();
				}
				// Time zone
				static void TZ(const String& value)
				{
					global_settings.set_TZ(value.toInt());
					print_variable(TITLES::EEPROM::TZ, global_settings.get_TZ());
					SYSTEM::DATE_TIME::sntp.set_TZ(global_settings.get_TZ());
					message_NTP_synchronization_forced();
				}
				// PUTTY
				static bool PUTTY(const String& value)
				{
					global_settings.set_PUTTY(value.toInt());
					print_variable(TITLES::EEPROM::PUTTY, global_settings.get_PUTTY());
					return true;
				}
				static void process()
				{
					if (console.command_.tokens_quantity() != 3)
					{
						console.error();
						return;
					}
					String variable = console.command_.token(ROBO_CLI::command::__token_1);
					variable.toUpperCase();
					String value = console.command_.token(ROBO_CLI::command::__token_2);
					if (variable == VARIABLES::DEVICE_NAME)
					{
						device_name(value);
						return;
					}
					if (variable == VARIABLES::DEVICE_PASSWORD)
					{
						device_password(value);
						return;
					}
					if (variable == VARIABLES::WIFI_SSID)
					{
						WIFI_SSID(value);
						return;
					}
					if (variable == VARIABLES::WIFI_PASSWORD)
					{
						WIFI_password(value);
						return;
					}
					if (variable == VARIABLES::UPDATE_HOST)
					{
						update_host(value);
						return;
					}
					if (variable == VARIABLES::UPDATE_BINARY)
					{
						update_binary(value);
						return;
					}
					if (variable == VARIABLES::MQTT_HOST)
					{
						MQTT_host(value);
						return;
					}
					if (variable == VARIABLES::MQTT_PORT)
					{
						MQTT_port(value);
						return;
					}
					if (variable == VARIABLES::MQTT_LOGIN)
					{
						MQTT_login(value);
						return;
					}
					if (variable == VARIABLES::MQTT_PASSWORD)
					{
						MQTT_password(value);
						return;
					}
					if (variable == VARIABLES::MQTT_ID)
					{
						MQTT_ID(value);
						return;
					}
					if (variable == VARIABLES::MQTT_SITE)
					{
						MQTT_site(value);
						return;
					}
					if (variable == VARIABLES::MQTT_UNIT)
					{
						MQTT_unit(value);
						return;
					}
					if (variable == VARIABLES::NTP_HOST)
					{
						NTP_host(value);
						return;
					}
					if (variable == VARIABLES::NTP_REQUEST_INTERVAL)
					{
						NTP_request_interval(value);
						return;
					}
					if (variable == VARIABLES::NTP_RETRY_INTERVAL)
					{
						NTP_retry_interval(value);
						return;
					}
					if (variable == VARIABLES::TZ)
					{
						TZ(value);
						return;
					}
					if (variable == VARIABLES::PUTTY)
					{
						PUTTY(value);
						return;
					}
					console.error();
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
					if (console.command_.tokens_quantity() > 3)
					{
						console.error();
						return;
					}
					while (true)
					{
						WiFiClient client;
						String host = console.command_.tokens_quantity() >= 2 ? console.command_.token(ROBO_CLI::command::__token_1) : global_settings.get_update_host();
						String binary = console.command_.tokens_quantity() == 3 ? console.command_.token(ROBO_CLI::command::__token_2) : global_settings.get_update_binary();
						long content_length = 0;
						bool is_HTTP_valid = false;
						console.serial()->print("Connecting to: ");
						console.serial()->println(host);
						if (!client.connect(host.c_str(), HTTP_PORT))
						{
							console.serial()->println("Connection failed");
							break;
						}
						console.serial()->print("Fetching binary: ");
						console.serial()->println(binary);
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
								console.serial()->println("HTTP timeout");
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
									console.serial()->println("Bad HTTP response");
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
							console.serial()->println("Bad HTTP data");
							break;
						}
						console.serial()->println("Content length: " + String(content_length) + " bytes");
						if (Update.begin(content_length))
						{
							console.serial()->println("Update in progress, please wait...");
							size_t written_length = Update.writeStream(client);
							console.serial()->println("Written: " + String(written_length) + " of " + String(content_length) + " bytes");
							if (Update.end())
							{
								if (Update.isFinished())
								{
									console.serial()->println("Update successfully completed");
								}
								else
								{
									console.serial()->println("Update incompleted");
								}
							}
							else
							{
								console.serial()->println("Update error: " + String(Update.getError()));
							}
						}
						else
						{
							console.serial()->println("Not enough space to begin OTA");
						}
						break;
					}
				}
		};
		// CLI::welcome()
		void welcome()
		{
			if (global_settings.get_PUTTY())
			{
				console.serial()->print(ROBO_CLI::special_characters::FF);
			}
			else
			{
				console.serial()->println();
			}
			console.serial()->println("Welcome to ROBOHOME controller!");
			console.serial()->println();
			console.serial()->print("Device name: ");
			console.serial()->println(DEVICE_NAME);
			console.serial()->print("Firmware version: ");
			console.serial()->println(FIRMWARE_VERSION);
			console.serial()->println();
			console.set_authorization(global_settings.get_device_password()[0] != '\0');
			console.request();
		}
		// CLI::initialize()
		void initialize()
		{
			console.set_device_name(global_settings.get_device_name());
			_telnet_host.begin();
			_telnet_host.setNoDelay(true);
		}
		// CLI::process
		void process()
		{
			WiFiClient client = _telnet_host.accept();
			if (client.connected())
			{
				telnet_client.stop();
				telnet_client = client;
				telnet_client.setTimeout(TELNET_TIMEOUT);
				console.set_serial(&telnet_client);
				welcome();
			}
			if (console.process())
			{
				if (console.is_end_of_text())
				{
					console.serial()->println();
				}
				else
				{
					if (console.get_authorization())
					{
						if (console.command_.line() == global_settings.get_device_password())
						{
							console.set_authorization(false);
						}
					}
					else
					{
						if (console.command_.tokens_quantity() == ROBO_CLI::command::__error_quantity)
						{
							console.error();
						}
						else if (0 != console.command_.tokens_quantity())
						{
							String token = console.command_.token(ROBO_CLI::command::__token_0);
							token.toUpperCase();
							if (token == COMMANDS::NTP)
							{
								event_flags._system_SNTP.set();
								message_NTP_synchronization_forced();
							}
							else if (token == COMMANDS::RESTART)
							{
								event_flags._system_restart.set();
							}
							else if (token == COMMANDS::SH)
							{
								sh::process();
							}
							else if (token == COMMANDS::SET)
							{
								set::process();
							}
							else if (token == COMMANDS::UPDATE)
							{
								update::process();
							}
							else
							{
								console.error();
							}
						}
					}
				}
				if (event_flags._system_CLI_device_name.get())
				{
					console.set_device_name(global_settings.get_device_name());
				}
				console.request();
			}
		}
	};

	static constexpr auto SETTINGS_WRITE_DELAY = 100;
	TaskHandle_t x_settings_write_handle = NULL;
	uint8_t settings_write_parameter = 0;
	void v_settings_write(void* parameters)
	{
		for (;;)
		{
			global_settings.lock();
			bool changed = event_flags._system_settings.get();
			global_settings.unlock();
			if (changed)
			{
				// DEBUG
				unsigned long start_millis = millis();
				storage.write();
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
		storage.initialize();
		global_settings.correct();
		SYSTEM::initialize();
		CLI::initialize();
		DISPLAY13::initialize();
		xTaskCreate(v_settings_write, "SETTINGS WRITE", 8192, &settings_write_parameter, 1, &x_settings_write_handle);
		event_flags._system_settings.set();
		/*
		   adc1_config_width(ADC_WIDTH_BIT_12);
		   adc1_config_channel_atten(ADC1_CHANNEL_0, ADC_ATTEN_DB_0);
		   adc1_config_channel_atten(ADC1_CHANNEL_3, ADC_ATTEN_DB_11);
		   adc1_config_channel_atten(ADC1_CHANNEL_6, ADC_ATTEN_DB_11);
		   adc1_config_channel_atten(ADC1_CHANNEL_7, ADC_ATTEN_DB_11);
		   */
		for (;;)
		{
			if (event_flags._system_restart.get())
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
