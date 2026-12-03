#pragma once

#include "_ROBO/AHT21.h"
#include "_ROBO/BMP280.h"
#include "_ROBO/_HOME/CLI.h"
#include "_ROBO/_HOME/_ROOM/globals.h"
#include "_ROBO/_HOME/_ROOM/room.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM_CLI: public HOME_CLI
{
	private:
		struct room_t
		{
			struct sections
			{
				static constexpr auto POWER = "POWER";
				static constexpr auto SENSORS = "SENSORS";
			};
			struct variables
			{
				static constexpr auto AUTOMATIC_TEMPERATURE = "AUTOMATICTEMPERATURE";
				static constexpr auto POWER_RELAY_MODE = "POWERRELAYMODE";
				static constexpr auto MAX_HEATERS = "MAXHEATERS";
				static constexpr auto HEATING_MODE = "HEATINGMODE";
				static constexpr auto RS_NAME = "RSNAME";
				static constexpr auto RS_STATE = "RSSTATE";
				static constexpr auto RS_TIMER_ENABLED = "RSTIMERENABLED";
				static constexpr auto RS_TIMER_HOUR_ON = "RSTIMERHOURON";
				static constexpr auto RS_TIMER_HOUR_OFF = "RSTIMERHOUROFF";
				static constexpr auto LIGHTS_12_MODE = "LIGHTS12MODE";
				static constexpr auto LIGHTS_23_MODE = "LIGHTS23MODE";
				static constexpr auto LIGHTS_34_MODE = "LIGHTS34MODE";
				static constexpr auto BUTTON_MODE_BUTTON = "BUTTON";
				static constexpr auto BUTTON_MODE_MODE = "MODE";
				static constexpr auto LIGHTS_TIMEOUT = "LIGHTSTIMEOUT";
				static constexpr auto MAX_LIGHTS = "MAXLIGHTS";
				static constexpr auto LIGHT_STATE_LIGHT = "LIGHT";
				static constexpr auto LIGHT_STATE_STATE = "STATE";
				static constexpr auto POWER_OVERRIDEN = "POWEROVERRIDEN";
				static constexpr auto S_CONNECTION_CHANGE_DELAY = "SCONNECTIONCHANGEDELAY";
			};
			struct titles
			{
				struct NVRAM
				{
					static constexpr auto AUTOMATIC_TEMPERATURE = "Automatic temperature";
					static constexpr auto POWER_RELAY_MODE = "Power relay mode";
					static constexpr auto MAX_HEATERS = "Max heaters";
					static constexpr auto HEATING_MODE = "Heating mode";
					static constexpr auto HEATING_STATE = "Heating state (*)";
					static constexpr auto RS_ENABLED = "RS enabled";
					static constexpr auto RS_NAME = "RS name";
					static constexpr auto RS_STATE = "RS state";
					static constexpr auto RS_TIMER_ENABLED = "RS timer enabled";
					static constexpr auto RS_TIMER_HOUR_ON = "RS timer hour on";
					static constexpr auto RS_TIMER_HOUR_OFF = "RS timer hour off";
					static constexpr auto LIGHTS_12_MODE = "Lights 12 mode";
					static constexpr auto LIGHTS_23_MODE = "Lights 23 mode";
					static constexpr auto LIGHTS_34_MODE = "Lights 34 mode";
					static constexpr auto BUTTON_MODE_BUTTON = "Button ";
					static constexpr auto BUTTON_MODE_MODE = " mode";
					static constexpr auto LIGHTS_TIMEOUT = "Lights timeout";
					static constexpr auto MAX_LIGHTS = "Max lights";
					static constexpr auto LIGHT_STATE_LIGHT = "Light ";
					static constexpr auto LIGHT_STATE_STATE = " state";
					static constexpr auto S_CONNECTION_CHANGE_DELAY = "S connection change delay";
				};
				struct power
				{
					static constexpr auto SOURCE = "Power source";
					static constexpr auto OVERRIDEN = "Power overriden";
				};
				struct sensors
				{
					static constexpr auto TEMPERATURE = "Temperature (C)";
					static constexpr auto HUMIDITY = "Humidity (%)";
					static constexpr auto PRESSURE = "Pressure (mmHg)";
				};
			};
		};
		ROOM_settings& _settings;
		ROOM& _room;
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
		ROOM_CLI(ROOM_settings& settings, ROOM& room):
			HOME_CLI(settings, room),
			_settings(settings),
			_room(room)
	{}
};
