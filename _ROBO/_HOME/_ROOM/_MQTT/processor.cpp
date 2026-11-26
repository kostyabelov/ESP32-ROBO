#include "processor.h"

ROBO_flag ROOM_MQTT_processor::__publish::request;
ROBO_flag ROOM_MQTT_processor::__publish::power_status;
ROBO_flag ROOM_MQTT_processor::__publish::heating_state;
ROBO_flag ROOM_MQTT_processor::__publish::RS_state;

void ROOM_MQTT_processor::publish(const bool on_connected)
{
	bool on_connected_request = __publish::request.is_set_reset() || on_connected;
	HOME_MQTT_processor::publish(on_connected_request);
	bool power_status = __publish::power_status.is_set_reset();
	publish_topic(on_connected_request, power_status, _ROOM_topics.SITE_UNIT_PWR_SRC(), static_cast<int>(_room.S_connection()));
	publish_topic(on_connected_request, power_status, _ROOM_topics.SITE_UNIT_PWR_OVR(), _room.S_connection_overriden());
	if (_settings.heating_enabled())
	{
		publish_topic(on_connected_request, ROOM_settings::__fields::automatic_temperature.is_set_reset(), _ROOM_topics.SITE_UNIT_HTN_TMP(), _settings.automatic_temperature());
	}
	const bool heating_state_changed = __publish::heating_state.is_set_reset();
	if (on_connected_request || heating_state_changed)
	{
		std::string heating_state = std::to_string(_settings.heating_mode());
		if (ROOM_settings::__heating_modes::automatic == _settings.heating_mode())
		{
			heating_state += std::to_string(_room.heating_state());
		}
		publish_topic(on_connected_request, __publish::heating_state.is_set_reset(), _ROOM_topics.SITE_UNIT_HTN_MOD(), heating_state);
	}
	publish_topic(on_connected_request, __publish::RS_state.is_set_reset(), _ROOM_topics.SITE_UNIT_RMS(), _settings.RS_state());
	if (_settings.RS_enabled())
	{
		publish_topic(on_connected_request, ROOM_settings::__fields::RS_timer_enabled.is_set_reset(), _ROOM_topics.SITE_UNIT_RMS_TMR(), _settings.RS_timer_enabled());
		publish_topic(on_connected_request, ROOM_settings::__fields::RS_timer_hour_on.is_set_reset(), _ROOM_topics.SITE_UNIT_RMS_TMR_HON(), _settings.RS_timer_hour_on());
		publish_topic(on_connected_request, ROOM_settings::__fields::RS_timer_hour_off.is_set_reset(), _ROOM_topics.SITE_UNIT_RMS_TMR_HOF(), _settings.RS_timer_hour_off());
	}
	for (int i = 0; i < __max_lights; ++i)
	{
		publish_topic(on_connected_request, ROOM_settings::__fields::light_state[i].is_set_reset(), _ROOM_topics.SITE_UNIT_LGT(i), _settings.light_state(i));
	}
}

void ROOM_MQTT_processor::subscribe()
{
	HOME_MQTT_processor::subscribe();
	subscribe_topic(_ROOM_topics.SITE_REQ());
	subscribe_topic(_ROOM_topics.SITE_PWR_SRC());
	subscribe_topic(_ROOM_topics.SITE_HTN_MOD_CTL());
	subscribe_topic(_ROOM_topics.SITE_UNIT_PWR_OVR_CTL());
	subscribe_topic(_ROOM_topics.SITE_UNIT_HTN_MOD_CTL());
	subscribe_topic(_ROOM_topics.SITE_UNIT_HTN_TMP_INC());
	subscribe_topic(_ROOM_topics.SITE_UNIT_HTN_TMP_DEC());
	subscribe_topic(_ROOM_topics.SITE_UNIT_RMS_CTL());
	subscribe_topic(_ROOM_topics.SITE_UNIT_RMS_TMR_CTL());
	subscribe_topic(_ROOM_topics.SITE_UNIT_RMS_TMR_HON_INC());
	subscribe_topic(_ROOM_topics.SITE_UNIT_RMS_TMR_HON_DEC());
	subscribe_topic(_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_INC());
	subscribe_topic(_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_DEC());
	for (uint8_t i = 0; i < __max_lights; ++i)
	{
		subscribe_topic(_ROOM_topics.SITE_UNIT_LGT_CTL(i));
	}
}

void ROOM_MQTT_processor::on_DATA(const std::string& topic, const std::string& payload)
{
	HOME_MQTT_processor::on_DATA(topic, payload);
	if (_ROOM_topics.SITE_REQ() == topic)
	{
		__publish::request.set();
	}
	if (_ROOM_topics.SITE_PWR_SRC() == topic)
	{
		if (const auto value = ROBO_std::stoi_optional(payload, 0, 2))
		{
			_room.set_S_connection(*value);
		}
	}
	if (_ROOM_topics.SITE_UNIT_PWR_OVR_CTL() == topic)
	{
		if (const auto value = ROBO_std::stoi_optional(payload, 0, 1))
		{
			_room.set_S_connection_overriden(*value == 1);
		}
	}
	if (_settings.heating_enabled())
	{
		if (_ROOM_topics.SITE_HTN_MOD_CTL() == topic || _ROOM_topics.SITE_UNIT_HTN_MOD_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, ROOM_settings::__heating_modes::off, ROOM_settings::__heating_modes::automatic))
			{
				_settings.set_heating_mode(static_cast<uint8_t>(*value));
			}
		}
		if (_ROOM_topics.SITE_UNIT_HTN_TMP_INC() == topic)
		{
			_settings.step_up_automatic_temperature();
		}
		if (_ROOM_topics.SITE_UNIT_HTN_TMP_DEC() == topic)
		{
			_settings.step_down_automatic_temperature();
		}
	}
	if (_settings.RS_enabled())
	{
		if (_ROOM_topics.SITE_UNIT_RMS_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::__toggle))
			{
				_settings.set_RS_state(*value);
			}
		}
		if (_ROOM_topics.SITE_UNIT_RMS_TMR_CTL() == topic)
		{
			if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::__toggle))
			{
				_settings.set_RS_timer_enabled(*value);
			}
		}
		if (_ROOM_topics.SITE_UNIT_RMS_TMR_HON_INC() == topic)
		{
			_settings.step_RS_timer_hour_on_up();
		}
		if (_ROOM_topics.SITE_UNIT_RMS_TMR_HON_DEC() == topic)
		{
			_settings.step_RS_timer_hour_on_down();
		}
		if (_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_INC() == topic)
		{
			_settings.step_RS_timer_hour_off_up();
		}
		if (_ROOM_topics.SITE_UNIT_RMS_TMR_HOF_DEC() == topic)
		{
			_settings.step_RS_timer_hour_off_down();
		}
	}
	if (_settings.max_lights())
	{
		for (uint8_t i = 0; i < __max_lights; ++i)
		{
			if (_settings.light_exists(i))
			{
				if (_ROOM_topics.SITE_UNIT_LGT_CTL(i) == topic)
				{
					if (const auto value = ROBO_std::stoi_optional(payload, 0, ROBO_settings::__toggle))
					{
						_settings.set_light_state(i, *value);
					}
				}
			}
		}
	}
}
