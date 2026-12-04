#include "room.h"
#include <cmath>
#include "_MQTT/processor.h"

void ROOM::update_heating_state()
{
	const bool last = heating_state_;
	if (settings_.heating_enabled())
	{
		const float_optional_t T = AHT21_.temperature();
		if (T && (settings_.heating_mode() == ROOM_settings::HEATING_MODES::AUTOMATIC))
		{
			const float d_T = settings_.automatic_temperature() - *T;
			if (std::abs(d_T) >= ROOM_settings::AUTOMATIC_TEMPERATURE::HYSTERESIS)
			{
				heating_state_ = d_T > 0;
			}
		}
		else
		{
			heating_state_ = false;
		}
	}
	else
	{
		heating_state_ = false;
	}
	if (last != heating_state_)
	{
		ROOM_MQTT_processor::__publish::heating_state.set();
	}
}

void ROOM::set_S_connection(const __S_connection S_connection)
{
	S_connection_delayed_ = S_connection;
}

void ROOM::process_S_connection()
{
	if (S_connection_delayed_)
	{
		const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
		if (0 == last_S_connection_millis_ || ROBO_timer::exceeded(current_millis, last_S_connection_millis_, settings_.S_connection_change_delay() * MILLIS_IN_SECOND))
		{
			if (S_connection_ != *S_connection_delayed_)
			{
				S_connection_ = *S_connection_delayed_;
				last_S_connection_millis_ = current_millis;
				if (__S_connection::LINE == S_connection_)
				{
					set_S_connection_overriden(false);
				}
				ROOM_MQTT_processor::__publish::power_status.set();
			}
			S_connection_delayed_ = std::nullopt;
		}
	}
}

void ROOM::set_S_connection(const int S_connection)
{
	switch (static_cast<__S_connection>(S_connection))
	{
		case __S_connection::LINE:
			{
				set_S_connection(__S_connection::LINE);
				break;
			}
		case __S_connection::GENERATOR:
			{
				set_S_connection(__S_connection::GENERATOR);
				break;
			}
		default:
			{
				set_S_connection(__S_connection::UNKNOWN);
				break;
			}
	}
}

void ROOM::set_S_connection_overriden(const bool S_connection_overriden)
{
	if (S_connection_overriden != S_connection_overriden_)
	{
		const bool last = S_connection_overriden_;
		if (__S_connection::LINE == S_connection_)
		{
			S_connection_overriden_ = false;
		}
		else
		{
			S_connection_overriden_ = S_connection_overriden;
		}
		if (last != S_connection_overriden_)
		{
			ROOM_MQTT_processor::__publish::power_status.set();
		}
	}
}
