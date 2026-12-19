#include "processor.h"
#include "_ROBO/std.h"
#include <charconv>
#include <optional>
#include <string_view>


void ROOM_MQTT_processor::publish(const bool on_connected)
{
	const bool requested = s_publish::request.is_set_reset();
	const bool on_connected_request = requested || on_connected;
	HOME_MQTT_processor::publish(on_connected_request);
	const bool power_status = s_publish::power_status.is_set_reset();
	publish_topic(on_connected_request, power_status, m_ROOM_topics.SITE_UNIT_PWR_SRC(), static_cast<int>(m_room.S_connection()));
	publish_topic(on_connected_request, power_status, m_ROOM_topics.SITE_UNIT_PWR_OVR(), m_room.S_connection_overriden());
	if (m_settings.heating_enabled())
	{
		publish_topic(on_connected_request, ROOM_settings::s_fields::automatic_temperature.is_set_reset(), m_ROOM_topics.SITE_UNIT_HTN_TMP(), m_settings.automatic_temperature());
	}
	const bool heating_state_changed = s_publish::heating_state.is_set_reset();
	if (on_connected_request || heating_state_changed)
	{
		std::string heating_state = std::to_string(m_settings.heating_mode());
		if (ROOM_settings::HEATING_MODES::AUTOMATIC == m_settings.heating_mode())
		{
			heating_state += std::to_string(m_room.heating_state());
		}
		publish_topic(on_connected_request, heating_state_changed, m_ROOM_topics.SITE_UNIT_HTN_MOD(), heating_state);
	}
	publish_topic(on_connected_request, s_publish::RS_state.is_set_reset(), m_ROOM_topics.SITE_UNIT_RMS(), m_settings.RS_state());
	if (m_settings.RS_enabled())
	{
		publish_topic(on_connected_request, ROOM_settings::s_fields::RS_timer_enabled.is_set_reset(), m_ROOM_topics.SITE_UNIT_RMS_TMR(), m_settings.RS_timer_enabled());
		publish_topic(on_connected_request, ROOM_settings::s_fields::RS_timer_hour_on.is_set_reset(), m_ROOM_topics.SITE_UNIT_RMS_TMR_HON(), m_settings.RS_timer_hour_on());
		publish_topic(on_connected_request, ROOM_settings::s_fields::RS_timer_hour_off.is_set_reset(), m_ROOM_topics.SITE_UNIT_RMS_TMR_HOF(), m_settings.RS_timer_hour_off());
	}
	publish_topic(on_connected, requested, m_ROOM_topics.SITE_UNIT_LGT_MAX(), static_cast<int>(m_settings.max_lights()));
	for (int i = 0; i < MAX_LIGHTS; ++i)
	{
		publish_topic(on_connected_request, ROOM_settings::s_fields::light_state[i].is_set_reset(), m_ROOM_topics.SITE_UNIT_LGT(i), m_settings.light_state(i));
	}
}

void ROOM_MQTT_processor::subscribe()
{
	HOME_MQTT_processor::subscribe();
	subscribe_topic(m_ROOM_topics.SITE_LGT_CTL());
	subscribe_topic(m_ROOM_topics.SITE_REQ());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_REQ());
	subscribe_topic(m_ROOM_topics.SITE_PWR_SRC());
	subscribe_topic(m_ROOM_topics.SITE_HTN_MOD_CTL());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_PWR_OVR_CTL());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_HTN_MOD_CTL());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_HTN_TMP_CTL());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_HTN_TMP_INC());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_HTN_TMP_DEC());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_RMS_CTL());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_RMS_TMR_CTL());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_RMS_TMR_HON_INC());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_RMS_TMR_HON_DEC());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_INC());
	subscribe_topic(m_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_DEC());
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		subscribe_topic(m_ROOM_topics.SITE_UNIT_LGT_CTL(i));
	}
}

void ROOM_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	HOME_MQTT_processor::on_DATA(topic, payload);
	if (m_ROOM_topics.SITE_LGT_CTL() == topic)
	{
		std::optional<unsigned> mask;
		if (payload == "ALL:0" || payload == "ALL:1")
		{
			mask = payload.back() == '1' ? 15u : 0u;
		}
		else
		{
			std::string_view remaining(payload);
			while (true)
			{
				const auto comma = remaining.find(',');
				const auto item = remaining.substr(0, comma);
				const auto colon = item.find(':');
				if (colon == 0 || colon == std::string_view::npos)
				{
					return;
				}
				const auto unit = item.substr(0, colon);
				const auto value = item.substr(colon + 1);
				if (unit == "ALL" || unit.find_first_of(" /\t\r\n") != std::string_view::npos || value.empty())
				{
					return;
				}
				unsigned parsed{};
				const auto end = value.data() + value.size();
				const auto result = std::from_chars(value.data(), end, parsed);
				if (result.ec != std::errc{} || result.ptr != end || parsed > 15)
				{
					return;
				}
				if (unit == m_ROOM_topics.UNIT())
				{
					mask = parsed;
				}
				if (comma == std::string_view::npos)
				{
					break;
				}
				remaining.remove_prefix(comma + 1);
			}
		}
		if (mask)
		{
			for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
			{
				if (m_settings.light_exists(i))
				{
					m_settings.set_light_state(i, (*mask >> i) & 1u);
				}
			}
		}
		return;
	}
	if (m_ROOM_topics.SITE_REQ() == topic || m_ROOM_topics.SITE_UNIT_REQ() == topic)
	{
		s_publish::request.set();
	}
	if (m_ROOM_topics.SITE_PWR_SRC() == topic)
	{
		if (const auto value = ROBO_std::stoi_optional(payload, 0, 2))
		{
			m_room.set_S_connection(*value);
		}
	}
	if (m_ROOM_topics.SITE_UNIT_PWR_OVR_CTL() == topic)
	{
		if (const auto value = ROBO_std::stoi_optional(payload, 0, 1))
		{
			m_room.set_S_connection_overriden(*value == 1);
		}
	}
	if (m_settings.heating_enabled())
	{
		if (m_ROOM_topics.SITE_HTN_MOD_CTL() == topic || m_ROOM_topics.SITE_UNIT_HTN_MOD_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, ROOM_settings::HEATING_MODES::OFF, ROOM_settings::HEATING_MODES::AUTOMATIC))
			{
				m_settings.set_heating_mode(static_cast<uint8_t>(*value));
			}
		}
		if (m_ROOM_topics.SITE_UNIT_HTN_TMP_CTL() == topic)
		{
			if (const auto temperature = ROBO_std::stof_optional(payload, ROOM_settings::AUTOMATIC_TEMPERATURE::MINIMAL, ROOM_settings::AUTOMATIC_TEMPERATURE::MAXIMAL))
			{
				m_settings.set_automatic_temperature(*temperature);
			}
		}
		if (m_ROOM_topics.SITE_UNIT_HTN_TMP_INC() == topic)
		{
			m_settings.step_up_automatic_temperature();
		}
		if (m_ROOM_topics.SITE_UNIT_HTN_TMP_DEC() == topic)
		{
			m_settings.step_down_automatic_temperature();
		}
	}
	if (m_settings.RS_enabled())
	{
		if (m_ROOM_topics.SITE_UNIT_RMS_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::TOGGLE))
			{
				m_settings.set_RS_state(*value);
			}
		}
		if (m_ROOM_topics.SITE_UNIT_RMS_TMR_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::TOGGLE))
			{
				m_settings.set_RS_timer_enabled(*value);
			}
		}
		if (m_ROOM_topics.SITE_UNIT_RMS_TMR_HON_INC() == topic)
		{
			m_settings.step_RS_timer_hour_on_up();
		}
		if (m_ROOM_topics.SITE_UNIT_RMS_TMR_HON_DEC() == topic)
		{
			m_settings.step_RS_timer_hour_on_down();
		}
		if (m_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_INC() == topic)
		{
			m_settings.step_RS_timer_hour_off_up();
		}
		if (m_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_DEC() == topic)
		{
			m_settings.step_RS_timer_hour_off_down();
		}
	}
	if (m_settings.max_lights())
	{
		for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
		{
			if (m_settings.light_exists(i))
			{
				if (m_ROOM_topics.SITE_UNIT_LGT_CTL(i) == topic)
				{
					if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::TOGGLE))
					{
						m_settings.set_light_state(i, *value);
					}
				}
			}
		}
	}
}
