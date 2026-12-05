#pragma once

#include "_ROBO/_MQTT/processor.h"
#include "_ROBO/_WST/_MQTT/topics.h"
#include "_ROBO/_WST/WST.h"
#include "_ROBO/_WST/settings.h"

class WST_MQTT_processor final: public ROBO_MQTT_processor
{
	public:
		inline static ROBO_flag m_publish{};
	private:
		WST_settings& m_settings;
		WST_MQTT_topics& m_WST_topics;
		WST& m_WST;
	protected:
		void publish(const bool on_connected = false) override;
		void subscribe() override;
		void on_DATA(const std::string& topic, const std::string& data) override;
	public:
		esp_err_t initialize() override
		{
			return ROBO_MQTT_processor::initialize();
		}
		static WST_MQTT_processor& instance(WST_settings& settings, WST_MQTT_topics& WST_topics, WST& WST)
		{
			static WST_MQTT_processor processor(settings, WST_topics, WST);
			return processor;
		}
	private:
		WST_MQTT_processor(WST_settings& settings, WST_MQTT_topics& WST_topics, WST& WST):
			ROBO_MQTT_processor(settings, WST_topics),
			m_settings(settings),
			m_WST_topics(WST_topics),
			m_WST(WST)
		{}
};
