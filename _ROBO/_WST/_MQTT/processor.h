#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_WST/_MQTT/topics.h"
#include "_ROBO/_WST/WST.h"
#include "_ROBO/_WST/settings.h"

class WST_MQTT_processor: public ROBO_MQTT_processor
{
	public:
		static ROBO_flag _publish;
	private:
		WST_settings& _settings;
		WST_MQTT_topics& _WST_topics;
		WST& _WST;
	protected:
		void publish(const bool on_connected = false) override;
		void subscribe() override;
		void on_DATA(const std::string& topic, const std::string& data) override;
	public:
		esp_err_t initialize() override
		{
			ESP_ERROR_CHECK(ROBO_MQTT_processor::initialize());
			_WST_topics.set_SITE_UNIT(_settings.MQTT_site(), _settings.MQTT_unit());
			return ESP_OK;
		}
		WST_MQTT_processor(WST_settings& settings, WST_MQTT_topics& WST_topics, WST& WST):
			ROBO_MQTT_processor(settings, WST_topics),
			_settings(settings),
			_WST_topics(WST_topics),
			_WST(WST)
		{}
};
