#pragma once

#include "_ROBO/_HOME/_MQTT/processor.h"
#include "_ROBO/_HOME/_ROOM/_MQTT/topics.h"
#include "_ROBO/_HOME/_ROOM/room.h"

class ROOM_MQTT_processor final: public HOME_MQTT_processor
{
	public:
		struct s_publish
		{
			inline static ROBO_flag request{};
			inline static ROBO_flag power_status{};
			inline static ROBO_flag heating_state{};
			inline static ROBO_flag RS_state{};
		};
	private:
		static constexpr auto TAG = "ROOM_MQTT_processor";
		static constexpr auto CHAR_0 = '0';
		static constexpr auto CHAR_1 = '1';
		ROOM_settings& m_settings;
		ROOM_MQTT_topics& m_ROOM_topics;
		ROOM& m_room;
	protected:
		void publish(const bool on_connected = false) override;
		void subscribe() override;
		void on_DATA(const std::string& topic, const std::string& data) override;
	public:
		esp_err_t initialize() override
		{
			return HOME_MQTT_processor::initialize();
		}
		static ROOM_MQTT_processor& instance(ROOM_settings& settings, ROOM_MQTT_topics& MQTT_topics, ROOM& room)
		{
			static ROOM_MQTT_processor processor(settings, MQTT_topics, room);
			return processor;
		}
	private:
		ROOM_MQTT_processor(ROOM_settings& settings, ROOM_MQTT_topics& MQTT_topics, ROOM& room):
			HOME_MQTT_processor(settings, MQTT_topics, room),
			m_settings(settings),
			m_ROOM_topics(MQTT_topics),
			m_room(room)
		{}
};
