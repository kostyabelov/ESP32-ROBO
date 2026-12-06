#pragma once

#include "_ROBO/AHT21.h"
#include "_ROBO/BMP280.h"
#include "_ROBO/_HOME/CLI.h"
#include "_ROBO/_HOME/_ROOM/globals.h"
#include "_ROBO/_HOME/_ROOM/room.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM_CLI final: public HOME_CLI
{
	private:
		ROOM_settings& m_settings;
		ROOM& m_room;
		virtual void sh_NVRAM() override;
		void sh_power();
		void sh_sensors();
		bool sh_section(const std::string& name) override;
		void sh_sections_override() override;
		bool set_parameter(const std::string& variable, const std::string& value) override;
		bool set_automatic_temperature(const std::string& value);
		bool set_power_relay_mode(const std::string& value);
		bool set_max_heaters(const std::string& value);
		bool set_heating_mode(const std::string& value);
		void set_RS_name(const std::string& value);
		bool set_RS_state(const std::string& value);
		bool set_RS_timer_enabled(const std::string& value);
		bool set_RS_timer_hour_on(const std::string& value);
		bool set_RS_timer_hour_off(const std::string& value);
		bool set_lights_12_mode(const std::string& value);
		bool set_lights_23_mode(const std::string& value);
		bool set_lights_34_mode(const std::string& value);
		bool set_button_mode(const uint8_t button, const std::string& value);
		bool set_lights_timeout(const std::string& value);
		bool set_max_lights(const std::string& value);
		bool set_light_state(const uint8_t light, const std::string& value);
		bool set_power_overriden(const std::string& value);
		bool set_S_connection_change_delay(const std::string& value);
		void welcome_2() override;
	public:
		static ROOM_CLI& instance(ROOM_settings& settings, ROOM& room)
		{
			static ROOM_CLI value(settings, room);
			return value;
		}

		ROOM_CLI(const ROOM_CLI&) = delete;
		ROOM_CLI& operator=(const ROOM_CLI&) = delete;

	private:
		ROOM_CLI(ROOM_settings& settings, ROOM& room):
			HOME_CLI(settings, room),
			m_settings(settings),
			m_room(room)
	{}
};
