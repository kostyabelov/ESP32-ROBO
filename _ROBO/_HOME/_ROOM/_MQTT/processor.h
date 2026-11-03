#pragma once

#include "_ROBO/_HOME/_MQTT/processor.h"
#include "_ROBO/_HOME/_ROOM/_MQTT/topics.h"
#include "_ROBO/_HOME/_ROOM/room.h"

class ROOM_MQTT_processor: public HOME_MQTT_processor
{
	public:
		struct __publish
		{
			static ROBO_flag request;
			static ROBO_flag power_status;
			static ROBO_flag heating_state;
			static ROBO_flag RS_state;
		};
	private:
		static constexpr auto __TAG = "ROOM_MQTT_processor";
		static constexpr auto __0 = '0';
		static constexpr auto __1 = '1';
		ROOM_settings& _settings;
		ROOM& _room;
		ROOM_MQTT_topics _ROOM_topics;
		WST_MQTT_topics _WST_topics;
	protected:
		void publish(const bool on_connected = false) override;
		void subscribe() override;
		void on_DATA(const std::string& topic, const std::string& data) override;
	public:
		esp_err_t initialize() override
		{
			ESP_ERROR_CHECK(HOME_MQTT_processor::initialize());
			_ROOM_topics.set_SITE_UNIT(_settings.MQTT_site(), _settings.MQTT_unit());
			_WST_topics.set_SITE_UNIT(_settings.MQTT_site(), _settings.MQTT_WST_unit());
			return ESP_OK;
		}
		ROOM_MQTT_processor(ROOM_settings& settings, ROOM& room):
			HOME_MQTT_processor(settings, room),
			_settings(settings),
			_room(room)
		{}
};
