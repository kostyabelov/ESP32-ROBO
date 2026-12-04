#include "settings.h"

ROBO_flag HOME_settings::__fields::display_mode;
ROBO_flag HOME_settings::__fields::display_detect_range;
ROBO_flag HOME_settings::__fields::display_delay;

void HOME_settings::correct_display_mode()
{
	if (data_.display_mode_ != DISPLAY_MODES::OFF && data_.display_mode_ != DISPLAY_MODES::ON && data_.display_mode_ != DISPLAY_MODES::AUTOMATIC)
	{
		data_.display_mode_ = DISPLAY_MODES::OFF;
	}
}

void HOME_settings::correct_display_detect_range()
{
	if (data_.display_detect_range_ < MINIMAL_DISPLAY_DETECT_RANGE)
	{
		data_.display_detect_range_ = MINIMAL_DISPLAY_DETECT_RANGE;
	}
	if (data_.display_detect_range_ > MAXIMAL_DISPLAY_DETECT_RANGE)
	{
		data_.display_detect_range_ = MAXIMAL_DISPLAY_DETECT_RANGE;
	}
}

void HOME_settings::correct_display_delay()
{
	if (data_.display_delay_ < MINIMAL_DISPLAY_DELAY)
	{
		data_.display_delay_ = MINIMAL_DISPLAY_DELAY;
	}
	if (data_.display_delay_ > MAXIMAL_DISPLAY_DELAY)
	{
		data_.display_delay_ = MAXIMAL_DISPLAY_DELAY;
	}
}

std::string HOME_settings::MQTT_WST_unit()
{
	return data_.MQTT_WST_unit_;
}

void HOME_settings::set_MQTT_WST_unit(const std::string& MQTT_WST_unit)
{
	const std::string last = data_.MQTT_WST_unit_;
	zero_strncpy(MQTT_WST_unit, data_.MQTT_WST_unit_, __data::SIZES::MQTT_WST_UNIT);
	set_changed(last != data_.MQTT_WST_unit_);
}

uint8_t HOME_settings::display_mode()
{
	return data_.display_mode_;
}

void HOME_settings::set_display_mode(const uint8_t display_mode)
{
	const uint8_t last = data_.display_mode_;
	data_.display_mode_ = display_mode;
	correct_display_mode();
	const bool changed = last != data_.display_mode_;
	set_changed(changed, __fields::display_mode);
}

void HOME_settings::toggle_display_mode()
{
	set_display_mode(display_mode() + 1);
}

uint16_t HOME_settings::display_detect_range()
{
	return data_.display_detect_range_;
}

void HOME_settings::set_display_detect_range(const uint16_t display_detect_range)
{
	const uint16_t last = data_.display_detect_range_;
	data_.display_detect_range_ = display_detect_range;
	correct_display_detect_range();
	const bool changed = last != data_.display_detect_range_;
	set_changed(changed, __fields::display_detect_range);
}

uint8_t HOME_settings::display_delay()
{
	return data_.display_delay_;
}

void HOME_settings::set_display_delay(const uint8_t display_delay)
{
	const uint8_t last = data_.display_delay_;
	data_.display_delay_ = display_delay;
	correct_display_delay();
	const bool changed = last != data_.display_delay_;
	set_changed(changed, __fields::display_delay);
}

void HOME_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_display_mode();
	correct_display_detect_range();
	correct_display_delay();
}
