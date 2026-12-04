#include "room.h"
#include <cmath>
#include "_MQTT/processor.h"

void ROOM::update_heating_state()
{
	const bool last = m_heating_state;
	if (m_settings.heating_enabled())
	{
		const float_optional_t T = m_AHT21.temperature();
		if (T && (m_settings.heating_mode() == ROOM_settings::HEATING_MODES::AUTOMATIC))
		{
			const float d_T = m_settings.automatic_temperature() - *T;
			if (std::abs(d_T) >= ROOM_settings::AUTOMATIC_TEMPERATURE::HYSTERESIS)
			{
				m_heating_state = d_T > 0;
			}
		}
		else
		{
			m_heating_state = false;
		}
	}
	else
	{
		m_heating_state = false;
	}
	if (last != m_heating_state)
	{
		ROOM_MQTT_processor::__publish::heating_state.set();
	}
}

void ROOM::set_S_connection(const e_S_connection_states S_connection)
{
	m_S_connection_delayed = S_connection;
}

void ROOM::process_S_connection()
{
	if (m_S_connection_delayed)
	{
		const ROBO_timer::tick_t current_millis = ROBO_timer::millis();
		if (0 == m_last_S_connection_millis || ROBO_timer::exceeded(current_millis, m_last_S_connection_millis, m_settings.S_connection_change_delay() * MILLIS_IN_SECOND))
		{
			if (m_S_connection != *m_S_connection_delayed)
			{
				m_S_connection = *m_S_connection_delayed;
				m_last_S_connection_millis = current_millis;
				if (e_S_connection_states::LINE == m_S_connection)
				{
					set_S_connection_overriden(false);
				}
				ROOM_MQTT_processor::__publish::power_status.set();
			}
			m_S_connection_delayed = std::nullopt;
		}
	}
}

void ROOM::set_S_connection(const int S_connection)
{
	switch (static_cast<e_S_connection_states>(S_connection))
	{
		case e_S_connection_states::LINE:
			{
				set_S_connection(e_S_connection_states::LINE);
				break;
			}
		case e_S_connection_states::GENERATOR:
			{
				set_S_connection(e_S_connection_states::GENERATOR);
				break;
			}
		default:
			{
				set_S_connection(e_S_connection_states::UNKNOWN);
				break;
			}
	}
}

void ROOM::set_S_connection_overriden(const bool S_connection_overriden)
{
	if (S_connection_overriden != m_S_connection_overriden)
	{
		const bool last = m_S_connection_overriden;
		if (e_S_connection_states::LINE == m_S_connection)
		{
			m_S_connection_overriden = false;
		}
		else
		{
			m_S_connection_overriden = S_connection_overriden;
		}
		if (last != m_S_connection_overriden)
		{
			ROOM_MQTT_processor::__publish::power_status.set();
		}
	}
}
