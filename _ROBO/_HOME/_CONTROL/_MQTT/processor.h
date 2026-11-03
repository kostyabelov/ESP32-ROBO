#pragma once

#include "_ROBO/_HOME/_CONTROL/_MQTT/topics.h"
#include "_ROBO/_HOME/_MQTT/processor.h"
#include "_ROBO/_HOME/_CONTROL/control.h"

class CONTROL_MQTT_processor: public HOME_MQTT_processor
{
	public:
		struct __publish
		{
			static ROBO_flag request;
			static ROBO_flag voltage;
			static ROBO_flag S_connection;
		};
	private:
		static constexpr auto __TAG = "CONTROL_MQTT_processor";
		CONTROL_settings& _settings;
		CONTROL& _control;
		CONTROL_MQTT_topics _CONTROL_topics;
	protected:
		void on_DATA(const std::string& topic, const std::string& payload) override;
		void publish(const bool on_connected = false) override;
		void subscribe() override;
	public:
		esp_err_t initialize() override
		{
			ESP_ERROR_CHECK(HOME_MQTT_processor::initialize());
			_CONTROL_topics.set_SITE_UNIT(_settings.MQTT_site(), _settings.MQTT_unit());
			return ESP_OK;
		}
		CONTROL_MQTT_processor(CONTROL_settings& settings, CONTROL& control):
			HOME_MQTT_processor(settings, control),
			_settings(settings),
			_control(control)
		{}
};
