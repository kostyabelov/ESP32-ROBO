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
		struct __ROOM
		{
			struct sections
			{
				static constexpr auto power = "POWER";
				static constexpr auto sensors = "SENSORS";
			};
			struct variables
			{
				static constexpr auto MQTT_control_unit = "MQTTCONTROLUNIT";
				static constexpr auto automatic_temperature = "AUTOMATICTEMPERATURE";
				static constexpr auto power_relay_mode = "POWERRELAYMODE";
				static constexpr auto max_heaters = "MAXHEATERS";
				static constexpr auto heating_mode = "HEATINGMODE";
				static constexpr auto RS_name = "RSNAME";
				static constexpr auto RS_state = "RSSTATE";
				static constexpr auto RS_timer_enabled = "RSTIMERENABLED";
				static constexpr auto RS_timer_hour_on = "RSTIMERHOURON";
				static constexpr auto RS_timer_hour_off = "RSTIMERHOUROFF";
				static constexpr auto lights_12_mode = "LIGHTS12MODE";
				static constexpr auto lights_23_mode = "LIGHTS23MODE";
				static constexpr auto lights_34_mode = "LIGHTS34MODE";
				static constexpr auto button_mode_button = "BUTTON";
				static constexpr auto button_mode_mode = "MODE";
				static constexpr auto lights_timeout = "LIGHTSTIMEOUT";
				static constexpr auto max_lights = "MAXLIGHTS";
				static constexpr auto light_state_light = "LIGHT";
				static constexpr auto light_state_state = "STATE";
				static constexpr auto power_overriden = "POWEROVERRIDEN";
				static constexpr auto S_connection_change_delay = "SCONNECTIONCHANGEDELAY";
			};
			struct titles
			{
				struct NVRAM
				{
					static constexpr auto MQTT_control_unit = "MQTT control unit";
					static constexpr auto automatic_temperature = "Automatic temperature";
					static constexpr auto power_relay_mode = "Power relay mode";
					static constexpr auto max_heaters = "Max heaters";
					static constexpr auto heating_mode = "Heating mode";
					static constexpr auto heating_state = "Heating state (*)";
					static constexpr auto RS_enabled = "RS enabled";
					static constexpr auto RS_name = "RS name";
					static constexpr auto RS_state = "RS state";
					static constexpr auto RS_timer_enabled = "RS timer enabled";
					static constexpr auto RS_timer_hour_on = "RS timer hour on";
					static constexpr auto RS_timer_hour_off = "RS timer hour off";
					static constexpr auto lights_12_mode = "Lights 12 mode";
					static constexpr auto lights_23_mode = "Lights 23 mode";
					static constexpr auto lights_34_mode = "Lights 34 mode";
					static constexpr auto button_mode_button = "Button ";
					static constexpr auto button_mode_mode = " mode";
					static constexpr auto lights_timeout = "Lights timeout";
					static constexpr auto max_lights = "Max lights";
					static constexpr auto light_state_light = "Light ";
					static constexpr auto light_state_state = " state";
					static constexpr auto S_connection_change_delay = "S connection change delay";
				};
				struct power
				{
					static constexpr auto source = "Power source";
					static constexpr auto overriden = "Power overriden";
				};
				struct sensors
				{
					static constexpr auto temperature = "Temperature (C)";
					static constexpr auto humidity = "Humidity (%)";
					static constexpr auto pressure = "Pressure (mmHg)";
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
		void set_MQTT_control_unit(const std::string& value);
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
