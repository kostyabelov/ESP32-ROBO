#pragma once

#include "_ROBO/_HOME/_CONTROL/_MQTT/topics.h"
#include "_ROBO/_HOME/_MQTT/processor.h"
#include "_ROBO/_HOME/_CONTROL/control.h"

class CONTROL_MQTT_processor final: public HOME_MQTT_processor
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
		CONTROL_MQTT_topics& _CONTROL_topics;
		CONTROL& _control;
	protected:
		void on_DATA(const std::string& topic, const std::string& payload) override;
		void publish(const bool on_connected = false) override;
		void subscribe() override;
	public:
		esp_err_t initialize() override
		{
			return HOME_MQTT_processor::initialize();
		}
		static CONTROL_MQTT_processor& instance(CONTROL_settings& settings, CONTROL_MQTT_topics& MQTT_topics, CONTROL& control)
		{
			static CONTROL_MQTT_processor processor(settings, MQTT_topics, control);
			return processor;
		}
	private:
		CONTROL_MQTT_processor(CONTROL_settings& settings, CONTROL_MQTT_topics& MQTT_topics, CONTROL& control):
			HOME_MQTT_processor(settings, MQTT_topics, control),
			_settings(settings),
			_CONTROL_topics(MQTT_topics),
			_control(control)
		{}
};
