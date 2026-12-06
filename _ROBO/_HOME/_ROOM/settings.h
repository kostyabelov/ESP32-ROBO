#pragma once

#include "_ROBO/_HOME/settings.h"
#include "_ROBO/NVS_storage.h"
#include "_ROBO/_HOME/_ROOM/globals.h"

class ROOM_settings: public HOME_settings
{
	public:
		struct s_fields
		{
			inline static ROBO_flag automatic_temperature{};
			inline static ROBO_flag power_relay_mode{};
			inline static ROBO_flag heating_mode{};
			inline static ROBO_flag RS_state{};
			inline static ROBO_flag RS_timer_enabled{};
			inline static ROBO_flag RS_timer_hour_on{};
			inline static ROBO_flag RS_timer_hour_off{};
			inline static ROBO_flag light_state[MAX_LIGHTS]{};
		};
		struct AUTOMATIC_TEMPERATURE
		{
			static constexpr auto HYSTERESIS{0.2};
			static constexpr auto MINIMAL{7};
			static constexpr auto MAXIMAL{27};
			static constexpr auto STEP{0.5};
		};
		struct POWER_RELAY
		{
			static constexpr auto MAX_MODE{1};
			struct MODES
			{
				static constexpr auto HEATING{0};
				static constexpr auto RS{1};
			};
		};
		struct HEATING_MODES
		{
			static constexpr auto OFF{0};
			static constexpr auto MANUAL{1};
			static constexpr auto AUTOMATIC{2};
		};
		struct BUTTON_MODES
		{
			static constexpr auto LOW{0};
			static constexpr auto HIGH{1};
			static constexpr auto CHANGE{2};
		};
		struct LIGHTS
		{
			static constexpr auto VALUE_1{0};
			static constexpr auto VALUE_2{1};
			static constexpr auto VALUE_3{2};
			static constexpr auto VALUE_4{3};
		};
		static constexpr uint8_t RS_TIMER_MAX_HOUR{23};
		static constexpr uint8_t MINIMAL_S_CONNECTION_CHANGE_DELAY{1};
		static constexpr uint8_t MAXIMAL_S_CONNECTION_CHANGE_DELAY{60};
		static constexpr ROBO_timer::tick_t MIN_LIGHTS_TIMEOUT{500};
		static constexpr ROBO_timer::tick_t MAX_LIGHTS_TIMEOUT{5000};
	private:
		static constexpr auto TAG{"ROOM_settings"};
		static constexpr auto MAX_BUTTON_MODE{2};
		struct s_data
		{
			struct DEFAULTS
			{
				static constexpr auto RS_NAME{"RS"};
			};
			struct SIZES
			{
				static constexpr auto RS_NAME{3};
			};
			float m_automatic_temperature;
			uint8_t m_power_relay_mode;
			uint8_t m_max_heaters;
			uint8_t m_heating_mode;
			char m_RS_name[SIZES::RS_NAME];
			bool m_RS_state;
			bool m_RS_timer_enabled;
			uint8_t m_RS_timer_hour_on;
			uint8_t m_RS_timer_hour_off;
			uint8_t m_lights_12_mode;
			uint8_t m_lights_23_mode;
			uint8_t m_lights_34_mode;
			uint8_t m_button_mode[MAX_LIGHTS];
			ROBO_timer::tick_t m_lights_timeout;
			uint8_t m_max_lights;
			bool m_light_state[MAX_LIGHTS];
			uint8_t m_S_connection_change_delay;
		} m_data{};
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
		ROBO_timer::tick_t lights_timeout();
		void set_lights_timeout(const ROBO_timer::tick_t lights_timeout);
		uint8_t max_lights();
		bool light_exists(const uint8_t light);
		void set_max_lights(const uint8_t max_lights);
		uint8_t heating_mode();
		void set_heating_mode(const uint8_t heating_mode);
		std::string RS_name();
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
			add_data_item({sizeof(m_data), reinterpret_cast<uint8_t*>(&m_data)});
		}
};
