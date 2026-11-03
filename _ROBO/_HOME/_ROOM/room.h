#pragma once

#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/_ROOM/settings.h"

class ROOM: public HOME
{
	private:
		ROOM_settings& _settings;
		bool _heating_state = {false};
		__S_connection _S_connection = {__S_connection::unknown};
		__type_S_connection_optional _S_connection_delayed = {std::nullopt};
		ROBO_timer::__type _last_S_connection_millis = {0};
		bool _S_connection_overriden = {false};
	public:
		inline bool heating_state() const
		{
			return _heating_state;
		}
		void update_heating_state();
		inline __S_connection S_connection() const
		{
			return _S_connection;
		}
		void set_S_connection(const __S_connection S_connection);
		void set_S_connection(const int S_connection);
		void process_S_connection();
		inline bool S_connection_overriden() const
		{
			return _S_connection_overriden;
		}
		void set_S_connection_overriden(const bool S_connection_overriden);
		inline bool power_status() const
		{
			return (__S_connection::line == _S_connection) || _S_connection_overriden;
		}
		ROOM(ROOM_settings& settings, ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			HOME(AHT21, BMP280),
			_settings(settings)
		{}
};
