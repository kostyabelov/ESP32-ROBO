#include "settings.h"
#include <algorithm>

uint16_t WST_settings::update_interval() const
{
	return data_.update_interval_;
}

void WST_settings::set_update_interval(const uint16_t update_interval)
{
	const uint16_t last = data_.update_interval_;
	data_.update_interval_ = update_interval;
	correct_update_interval();
	const bool changed = last != data_.update_interval_;
	set_changed(changed);
}

void WST_settings::correct_update_interval()
{
	data_.update_interval_ = std::clamp<uint16_t>(data_.update_interval_, UPDATE_INTERVAL::MINIMAL, UPDATE_INTERVAL::MAXIMAL);
}

void WST_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_update_interval();
}
