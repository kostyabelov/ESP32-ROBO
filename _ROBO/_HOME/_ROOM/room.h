#pragma once

#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM: public HOME
{
	private:
		ROOM_settings& m_settings;
		bool m_heating_state{false};
		e_S_connection_states m_S_connection{e_S_connection_states::UNKNOWN};
		S_connection_optional_t m_S_connection_delayed{std::nullopt};
		ROBO_timer::tick_t m_last_S_connection_millis{0};
		bool m_S_connection_overriden{false};
	public:
		inline bool heating_state() const
		{
			return m_heating_state;
		}
		void update_heating_state();
		inline e_S_connection_states S_connection() const
		{
			return m_S_connection;
		}
		void set_S_connection(const e_S_connection_states S_connection);
		void set_S_connection(const int S_connection);
		void process_S_connection();
		inline bool S_connection_overriden() const
		{
			return m_S_connection_overriden;
		}
		void set_S_connection_overriden(const bool S_connection_overriden);
		inline bool power_status() const
		{
			return (e_S_connection_states::LINE == m_S_connection) || m_S_connection_overriden;
		}
		ROOM(ROOM_settings& settings, ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			HOME(AHT21, BMP280),
			m_settings(settings)
		{}
};
