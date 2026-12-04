#pragma once

#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM: public HOME
{
	private:
		ROOM_settings& settings_;
		bool heating_state_{false};
		__S_connection S_connection_{__S_connection::UNKNOWN};
		S_connection_optional_t S_connection_delayed_{std::nullopt};
		ROBO_timer::tick_t last_S_connection_millis_{0};
		bool S_connection_overriden_{false};
	public:
		inline bool heating_state() const
		{
			return heating_state_;
		}
		void update_heating_state();
		inline __S_connection S_connection() const
		{
			return S_connection_;
		}
		void set_S_connection(const __S_connection S_connection);
		void set_S_connection(const int S_connection);
		void process_S_connection();
		inline bool S_connection_overriden() const
		{
			return S_connection_overriden_;
		}
		void set_S_connection_overriden(const bool S_connection_overriden);
		inline bool power_status() const
		{
			return (__S_connection::LINE == S_connection_) || S_connection_overriden_;
		}
		ROOM(ROOM_settings& settings, ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			HOME(AHT21, BMP280),
			settings_(settings)
		{}
};
