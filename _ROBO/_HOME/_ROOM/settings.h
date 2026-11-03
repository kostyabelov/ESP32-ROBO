#pragma once

#include "_ROBO/_HOME/settings.h"
#include "_ROBO/NVS_storage.h"
#include "_ROBO/_HOME/_ROOM/globals.h"

class ROOM_settings: public HOME_settings
{
	public:
		struct __fields
		{
			static ROBO_flag automatic_temperature;
			static ROBO_flag power_relay_mode;
			static ROBO_flag heating_mode;
			static ROBO_flag RS_state;
			static ROBO_flag RS_timer_enabled;
			static ROBO_flag RS_timer_hour_on;
			static ROBO_flag RS_timer_hour_off;
			static ROBO_flag light_state[];
		};
		struct __automatic_temperature
		{
			static constexpr auto hysteresis = 0.2;
			static constexpr auto minimal = 7;
			static constexpr auto maximal = 27;
			static constexpr auto step = 0.5;
		};
		struct __power_relay
		{
			static constexpr auto max_mode = 1;
			struct modes
			{
				static constexpr auto heating = 0;
				static constexpr auto RS = 1;
			};
		};
		struct __heating_modes
		{
			static constexpr auto off = 0;
			static constexpr auto manual = 1;
			static constexpr auto automatic = 2;
		};
		struct __button_modes
		{
			static constexpr auto _LOW = 0;
			static constexpr auto _HIGH = 1;
			static constexpr auto _CHANGE = 2;
		};
		struct __lights
		{
			static constexpr auto _1 = 0;
			static constexpr auto _2 = 1;
			static constexpr auto _3 = 2;
			static constexpr auto _4 = 3;
		};
		static constexpr auto __RS_timer_max_hour = 23;
	private:
		static constexpr auto __TAG = "ROOM_settings";
		static constexpr auto __max_button_mode = 2;
		static constexpr auto __min_lights_timeout = 500;
		static constexpr auto __max_lights_timeout = 5000;
		static constexpr auto __minimal_S_connection_change_delay = 1;
		static constexpr auto __maximal_S_connection_change_delay = 60;
		struct __data_3
		{
			struct defaults
			{
				static constexpr auto RS_name = "RS";
			};
			struct sizes
			{
				static constexpr auto MQTT_control_unit = 16;
				static constexpr auto RS_name = 3;
			};
			char _MQTT_control_unit[sizes::MQTT_control_unit];
			float _automatic_temperature;
			uint8_t _power_relay_mode;
			uint8_t _max_heaters;
			uint8_t _heating_mode;
			char _RS_name[sizes::RS_name];
			bool _RS_state;
			bool _RS_timer_enabled;
			uint8_t _RS_timer_hour_on;
			uint8_t _RS_timer_hour_off;
			uint8_t _lights_12_mode;
			uint8_t _lights_23_mode;
			uint8_t _lights_34_mode;
			uint8_t _button_mode[__max_lights];
			ROBO_timer::__type _lights_timeout;
			uint8_t _max_lights;
			bool _light_state[__max_lights];
			uint8_t _S_connection_change_delay;
		} _data_3;
		void correct_automatic_temperature();
		void correct_power_relay_mode();
		void correct_max_heaters();
		void correct_heating_mode();
		void correct_RS_name();
		void correct_RS_state();
		void correct_RS_timer_hour_on();
		void correct_RS_timer_hour_off();
		void correct_lights_mode(uint8_t& mode);
		void correct_lights_12_mode();
		void correct_lights_23_mode();
		void correct_lights_34_mode();
		void correct_lights_timeout();
		void correct_button_mode(const uint8_t light);
		void correct_max_lights();
		void correct_light_state(const uint8_t light);
		void correct_S_connection_change_delay();
	protected:
		void correct_data() override;
	public:
		const std::string MQTT_control_unit();
		void set_MQTT_control_unit(const std::string& MQTT_control_unit);
		float automatic_temperature();
		void set_automatic_temperature(const float automatic_temperature);
		void step_down_automatic_temperature();
		void step_up_automatic_temperature();
		uint8_t power_relay_mode();
		void set_power_relay_mode(const uint8_t power_relay_mode);
		uint8_t max_heaters();
		bool heating_enabled();
		void set_max_heaters(const uint8_t max_heaters);
		uint8_t lights_12_mode();
		void set_lights_12_mode(const uint8_t lights_mode);
		uint8_t lights_23_mode();
		void set_lights_23_mode(const uint8_t lights_mode);
		uint8_t lights_34_mode();
		void set_lights_34_mode(const uint8_t lights_mode);
		ROBO_timer::__type lights_timeout();
		void set_lights_timeout(const ROBO_timer::__type lights_timeout);
		uint8_t max_lights();
		bool light_exists(const uint8_t light);
		void set_max_lights(const uint8_t max_lights);
		uint8_t heating_mode();
		void set_heating_mode(const uint8_t heating_mode);
		const std::string RS_name();
		void set_RS_name(const std::string& RS_name);
		bool RS_enabled();
		bool RS_state();
		void set_RS_state(const bool RS_state, const bool timer = false);
		void set_RS_state(const int RS_state);
		bool RS_timer_enabled();
		void set_RS_timer_enabled(const bool timer_enabled);
		void set_RS_timer_enabled(const int timer_enabled);
		uint8_t RS_timer_hour_on();
		void set_RS_timer_hour_on(const uint8_t hour_on);
		uint8_t RS_timer_hour_off();
		void set_RS_timer_hour_off(const uint8_t hour_off);
		void step_RS_timer_hour_on_up();
		void step_RS_timer_hour_on_down();
		void step_RS_timer_hour_off_up();
		void step_RS_timer_hour_off_down();
		uint8_t button_mode(const uint8_t button);
		void set_button_mode(const uint8_t button, uint8_t button_mode);
		bool light_state(const uint8_t light);
		void set_light_state(const uint8_t light, bool light_state);
		void set_light_state(const uint8_t light, const int light_state);
		uint8_t S_connection_change_delay();
		void set_S_connection_change_delay(const uint8_t S_connection_change_delay);
		void process_raw() override;
		ROOM_settings(ROBO_NVS_storage& NVS_storage):
			HOME_settings(NVS_storage)
		{
			add_data_item({sizeof(_data_3), (uint8_t*)&_data_3});
		}
};
