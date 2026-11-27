#include "room.h"
#include <cmath>
#include "_MQTT/processor.h"

void ROOM::update_heating_state()
{
	const bool last = _heating_state;
	if (_settings.heating_enabled())
	{
		const __type_float_optional T = _AHT21.temperature();
		if (T && (_settings.heating_mode() == ROOM_settings::__heating_modes::automatic))
		{
			const float d_T = _settings.automatic_temperature() - *T;
			if (std::abs(d_T) >= ROOM_settings::__automatic_temperature::hysteresis)
			{
				_heating_state = d_T > 0;
			}
		}
		else
		{
			_heating_state = false;
		}
	}
	else
	{
		_heating_state = false;
	}
	if (last != _heating_state)
	{
		ROOM_MQTT_processor::__publish::heating_state.set();
	}
}

void ROOM::set_S_connection(const __S_connection S_connection)
{
	_S_connection_delayed = S_connection;
}

void ROOM::process_S_connection()
{
	if (_S_connection_delayed)
	{
		const ROBO_timer::__type current_millis = ROBO_timer::millis();
		if (0 == _last_S_connection_millis || ROBO_timer::exceeded(current_millis, _last_S_connection_millis, _settings.S_connection_change_delay() * __millis_in_second))
		{
			if (_S_connection != *_S_connection_delayed)
			{
				_S_connection = *_S_connection_delayed;
				_last_S_connection_millis = current_millis;
				if (__S_connection::line == _S_connection)
				{
					set_S_connection_overriden(false);
				}
				ROOM_MQTT_processor::__publish::power_status.set();
			}
			_S_connection_delayed = std::nullopt;
		}
	}
}

void ROOM::set_S_connection(const int S_connection)
{
	switch (static_cast<__S_connection>(S_connection))
	{
		case __S_connection::line:
			{
				set_S_connection(__S_connection::line);
				break;
			}
		case __S_connection::generator:
			{
				set_S_connection(__S_connection::generator);
				break;
			}
		default:
			{
				set_S_connection(__S_connection::unknown);
				break;
			}
	}
}

void ROOM::set_S_connection_overriden(const bool S_connection_overriden)
{
	if (S_connection_overriden != _S_connection_overriden)
	{
		const bool last = _S_connection_overriden;
		if (__S_connection::line == _S_connection)
		{
			_S_connection_overriden = false;
		}
		else
		{
			_S_connection_overriden = S_connection_overriden;
		}
		if (last != _S_connection_overriden)
		{
			ROOM_MQTT_processor::__publish::power_status.set();
		}
	}
}
