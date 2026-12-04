#include "processor.h"

ROBO_flag ROOM_MQTT_processor::__publish::request;
ROBO_flag ROOM_MQTT_processor::__publish::power_status;
ROBO_flag ROOM_MQTT_processor::__publish::heating_state;
ROBO_flag ROOM_MQTT_processor::__publish::RS_state;

void ROOM_MQTT_processor::publish(const bool on_connected)
{
	const bool on_connected_request = __publish::request.is_set_reset() || on_connected;
	HOME_MQTT_processor::publish(on_connected_request);
	const bool power_status = __publish::power_status.is_set_reset();
	publish_topic(on_connected_request, power_status, ROOM_topics_.SITE_UNIT_PWR_SRC(), static_cast<int>(room_.S_connection()));
	publish_topic(on_connected_request, power_status, ROOM_topics_.SITE_UNIT_PWR_OVR(), room_.S_connection_overriden());
	if (settings_.heating_enabled())
	{
		publish_topic(on_connected_request, ROOM_settings::__fields::automatic_temperature.is_set_reset(), ROOM_topics_.SITE_UNIT_HTN_TMP(), settings_.automatic_temperature());
	}
	const bool heating_state_changed = __publish::heating_state.is_set_reset();
	if (on_connected_request || heating_state_changed)
	{
		std::string heating_state = std::to_string(settings_.heating_mode());
		if (ROOM_settings::HEATING_MODES::AUTOMATIC == settings_.heating_mode())
		{
			heating_state += std::to_string(room_.heating_state());
		}
		publish_topic(on_connected_request, heating_state_changed, ROOM_topics_.SITE_UNIT_HTN_MOD(), heating_state);
	}
	publish_topic(on_connected_request, __publish::RS_state.is_set_reset(), ROOM_topics_.SITE_UNIT_RMS(), settings_.RS_state());
	if (settings_.RS_enabled())
	{
		publish_topic(on_connected_request, ROOM_settings::__fields::RS_timer_enabled.is_set_reset(), ROOM_topics_.SITE_UNIT_RMS_TMR(), settings_.RS_timer_enabled());
		publish_topic(on_connected_request, ROOM_settings::__fields::RS_timer_hour_on.is_set_reset(), ROOM_topics_.SITE_UNIT_RMS_TMR_HON(), settings_.RS_timer_hour_on());
		publish_topic(on_connected_request, ROOM_settings::__fields::RS_timer_hour_off.is_set_reset(), ROOM_topics_.SITE_UNIT_RMS_TMR_HOF(), settings_.RS_timer_hour_off());
	}
	for (int i = 0; i < MAX_LIGHTS; ++i)
	{
		publish_topic(on_connected_request, ROOM_settings::__fields::light_state[i].is_set_reset(), ROOM_topics_.SITE_UNIT_LGT(i), settings_.light_state(i));
	}
}

void ROOM_MQTT_processor::subscribe()
{
	HOME_MQTT_processor::subscribe();
	subscribe_topic(ROOM_topics_.SITE_REQ());
	subscribe_topic(ROOM_topics_.SITE_PWR_SRC());
	subscribe_topic(ROOM_topics_.SITE_HTN_MOD_CTL());
	subscribe_topic(ROOM_topics_.SITE_UNIT_PWR_OVR_CTL());
	subscribe_topic(ROOM_topics_.SITE_UNIT_HTN_MOD_CTL());
	subscribe_topic(ROOM_topics_.SITE_UNIT_HTN_TMP_INC());
	subscribe_topic(ROOM_topics_.SITE_UNIT_HTN_TMP_DEC());
	subscribe_topic(ROOM_topics_.SITE_UNIT_RMS_CTL());
	subscribe_topic(ROOM_topics_.SITE_UNIT_RMS_TMR_CTL());
	subscribe_topic(ROOM_topics_.SITE_UNIT_RMS_TMR_HON_INC());
	subscribe_topic(ROOM_topics_.SITE_UNIT_RMS_TMR_HON_DEC());
	subscribe_topic(ROOM_topics_.SITE_UNIT_RMS_TMR_HOF_INC());
	subscribe_topic(ROOM_topics_.SITE_UNIT_RMS_TMR_HOF_DEC());
	for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
	{
		subscribe_topic(ROOM_topics_.SITE_UNIT_LGT_CTL(i));
	}
}

void ROOM_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	HOME_MQTT_processor::on_DATA(topic, payload);
	if (ROOM_topics_.SITE_REQ() == topic)
	{
		__publish::request.set();
	}
	if (ROOM_topics_.SITE_PWR_SRC() == topic)
	{
		if (const auto value = ROBO_std::stoi_optional(payload, 0, 2))
		{
			room_.set_S_connection(*value);
		}
	}
	if (ROOM_topics_.SITE_UNIT_PWR_OVR_CTL() == topic)
	{
		if (const auto value = ROBO_std::stoi_optional(payload, 0, 1))
		{
			room_.set_S_connection_overriden(*value == 1);
		}
	}
	if (settings_.heating_enabled())
	{
		if (ROOM_topics_.SITE_HTN_MOD_CTL() == topic || ROOM_topics_.SITE_UNIT_HTN_MOD_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, ROOM_settings::HEATING_MODES::OFF, ROOM_settings::HEATING_MODES::AUTOMATIC))
			{
				settings_.set_heating_mode(static_cast<uint8_t>(*value));
			}
		}
		if (ROOM_topics_.SITE_UNIT_HTN_TMP_INC() == topic)
		{
			settings_.step_up_automatic_temperature();
		}
		if (ROOM_topics_.SITE_UNIT_HTN_TMP_DEC() == topic)
		{
			settings_.step_down_automatic_temperature();
		}
	}
	if (settings_.RS_enabled())
	{
		if (ROOM_topics_.SITE_UNIT_RMS_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::TOGGLE))
			{
				settings_.set_RS_state(*value);
			}
		}
		if (ROOM_topics_.SITE_UNIT_RMS_TMR_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::TOGGLE))
			{
				settings_.set_RS_timer_enabled(*value);
			}
		}
		if (ROOM_topics_.SITE_UNIT_RMS_TMR_HON_INC() == topic)
		{
			settings_.step_RS_timer_hour_on_up();
		}
		if (ROOM_topics_.SITE_UNIT_RMS_TMR_HON_DEC() == topic)
		{
			settings_.step_RS_timer_hour_on_down();
		}
		if (ROOM_topics_.SITE_UNIT_RMS_TMR_HOF_INC() == topic)
		{
			settings_.step_RS_timer_hour_off_up();
		}
		if (ROOM_topics_.SITE_UNIT_RMS_TMR_HOF_DEC() == topic)
		{
			settings_.step_RS_timer_hour_off_down();
		}
	}
	if (settings_.max_lights())
	{
		for (uint8_t i = 0; i < MAX_LIGHTS; ++i)
		{
			if (settings_.light_exists(i))
			{
				if (ROOM_topics_.SITE_UNIT_LGT_CTL(i) == topic)
				{
					if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::TOGGLE))
					{
						settings_.set_light_state(i, *value);
					}
				}
			}
		}
	}
}
