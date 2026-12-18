#pragma once

#include "_ROBO/std.h"
#include "_ROBO/flag.h"
#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_WST/_MQTT/topics.h"
#include "_ROBO/_HOME/_MQTT/topics.h"
#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/settings.h"

class HOME_MQTT_processor: public ROBO_MQTT_processor
{
	public:
		struct s_publish
		{
			inline static ROBO_flag display_mode{};
			inline static ROBO_flag temperature{};
			inline static ROBO_flag humidity{};
			inline static ROBO_flag pressure{};
		};
		struct s_received
		{
			inline static ROBO_flag WST_temperature{};
			inline static ROBO_flag WST_humidity{};
		};
	private:
		static constexpr auto TAG{"HOME_MQTT_processor"};
		static constexpr auto WST_EXPIRATION_SECONDS{60};
		static constexpr auto WST_TEMPERATURE_MIN{-50.0f};
		static constexpr auto WST_TEMPERATURE_MAX{80.0f};
		HOME_settings& m_settings;
		HOME_MQTT_topics& m_HOME_topics;
		HOME& m_home;
		WST_MQTT_topics& m_WST_topics{WST_MQTT_topics::instance()};
		float_optional_t m_WST_temperature{std::nullopt};
		float_optional_t m_WST_humidity{std::nullopt};
		ROBO_timer_optional_t m_WST_temperature_timestamp{std::nullopt};
		ROBO_timer_optional_t m_WST_humidity_timestamp{std::nullopt};
		uint16_optional_t m_range{std::nullopt};
		ROBO_timer_optional_t m_range_published_at{std::nullopt};
		inline bool WST_temperature_expired() const
		{
			return !m_WST_temperature_timestamp || ROBO_timer::exceeded(ROBO_timer::seconds(), *m_WST_temperature_timestamp, WST_EXPIRATION_SECONDS);
		}
		inline bool WST_humidity_expired() const
		{
			return !m_WST_humidity_timestamp || ROBO_timer::exceeded(ROBO_timer::seconds(), *m_WST_humidity_timestamp, WST_EXPIRATION_SECONDS);
		}
	protected:
		void subscribe() override;
		void publish(const bool on_connected = false) override;
		void on_DATA(const std::string& topic, const std::string& payload) override;
	public:
		esp_err_t initialize() override
		{
			const esp_err_t err = ROBO_MQTT_processor::initialize();
			if (err != ESP_OK)
			{
				return err;
			}
			m_WST_topics.set_SITE_UNIT(m_settings.MQTT_site(), m_settings.MQTT_WST_unit());
			return ESP_OK;
		}
		inline float_optional_t WST_temperature() const
		{
			return WST_temperature_expired() ? std::nullopt : m_WST_temperature;
		}
		inline float_optional_t WST_humidity() const
		{
			return WST_humidity_expired() ? std::nullopt : m_WST_humidity;
		}
		void set_range(const uint16_optional_t range)
		{
			m_range = range;
		}
	protected:
		HOME_MQTT_processor(HOME_settings& settings, HOME_MQTT_topics& MQTT_topics, HOME& home):
			ROBO_MQTT_processor(settings, MQTT_topics),
			m_settings(settings),
			m_HOME_topics(MQTT_topics),
			m_home(home)
		{}
};
