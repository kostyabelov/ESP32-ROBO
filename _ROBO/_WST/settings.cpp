#include "settings.h"

uint16_t WST_settings::update_interval() const
{
	return _data._update_interval;
}

void WST_settings::set_update_interval(const uint16_t update_interval)
{
	const uint16_t last = _data._update_interval;
	_data._update_interval = update_interval;
	correct_update_interval();
	const bool changed = last != _data._update_interval;
	set_changed(changed);
}

void WST_settings::correct_update_interval()
{
	if (_data._update_interval < __update_interval::minimal)
	{
		_data._update_interval = __update_interval::minimal;
	}
	if (_data._update_interval > __update_interval::maximal)
	{
		_data._update_interval = __update_interval::maximal;
	}
}

void WST_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_update_interval();
}
