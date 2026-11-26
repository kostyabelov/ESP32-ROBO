#pragma once

#include "_ROBO/flag.h"
#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_WST/_MQTT/topics.h"
#include "_ROBO/_HOME/_MQTT/topics.h"
#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/settings.h"

class HOME_MQTT_processor: public ROBO_MQTT_processor
{
	public:
		struct __publish
		{
			static ROBO_flag display_mode;
			static ROBO_flag temperature;
			static ROBO_flag humidity;
			static ROBO_flag pressure;
		};
		struct __received
		{
			static ROBO_flag WST_temperature;
			static ROBO_flag WST_humidity;
		};
	private:
		static constexpr auto __TAG = "HOME_MQTT_processor";
		static constexpr auto __WST_expiration_seconds = 60;
		static constexpr auto __WST_temperature_min = -50.0f;
		static constexpr auto __WST_temperature_max = 80.0f;
		HOME_settings& _settings;
		HOME_MQTT_topics& _HOME_topics;
		HOME& _home;
		WST_MQTT_topics _WST_topics;
		__type_float_optional _WST_temperature = {std::nullopt};
		__type_float_optional _WST_humidity = {std::nullopt};
		__type_ROBO_timer_optional _WST_temperature_timestamp = {std::nullopt};
		__type_ROBO_timer_optional _WST_humidity_timestamp = {std::nullopt};
		inline bool WST_temperature_expired() const
		{
			return _WST_temperature_timestamp == std::nullopt ? true : ROBO_timer::exceeded(ROBO_timer::seconds(), *_WST_temperature_timestamp, __WST_expiration_seconds);
		}
		inline bool WST_humidity_expired() const
		{
			return _WST_humidity_timestamp == std::nullopt ? true : ROBO_timer::exceeded(ROBO_timer::seconds(), *_WST_humidity_timestamp, __WST_expiration_seconds);
		}
	protected:
		void subscribe() override;
		void publish(const bool on_connected = false) override;
		void on_DATA(const std::string& topic, const std::string& payload) override;
	public:
		esp_err_t initialize() override
		{
			esp_err_t err = ROBO_MQTT_processor::initialize();
			if (err != ESP_OK)
			{
				return err;
			}
			_WST_topics.set_SITE_UNIT(_settings.MQTT_site(), _settings.MQTT_WST_unit());
			return ESP_OK;
		}
		inline __type_float_optional WST_temperature() const
		{
			return WST_temperature_expired() ? std::nullopt : _WST_temperature;
		}
		inline __type_float_optional WST_humidity() const
		{
			return WST_humidity_expired() ? std::nullopt : _WST_humidity;
		}
		HOME_MQTT_processor(HOME_settings& settings, HOME_MQTT_topics& MQTT_topics, HOME& home):
			ROBO_MQTT_processor(settings, MQTT_topics),
			_settings(settings),
			_HOME_topics(MQTT_topics),
			_home(home)
		{}
};
