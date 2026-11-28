#include "WIFI.h"

esp_err_t ROBO_DISPLAY_WIFI::initialize()
{
	set_interval_millis(__interval_millis);
	return ROBO_DISPLAY_parameter::initialize();
}

void ROBO_DISPLAY_WIFI::process_event()
{
	reset_event();
	std::string text;
	if (ROBO_WIFI_device::connected())
	{
		set_value_color(__scale::colors::connected);
		int scale_level = 0;
		const int RSSI = ROBO_WIFI_device::RSSI();
		scale_level += RSSI >= __scale::RSSI::level_1;
		scale_level += RSSI >= __scale::RSSI::level_2;
		scale_level += RSSI >= __scale::RSSI::level_3;
		scale_level += RSSI >= __scale::RSSI::level_4;
		scale_level += RSSI >= __scale::RSSI::level_5;
		scale_level += RSSI >= __scale::RSSI::level_6;
		for (int i = 0; i < __scale::size; ++i)
		{
			text += i < scale_level ? char(__scale::characters::scale + i) : __scale::characters::empty;
		}
	}
	else
	{
		set_value_color(__scale::colors::not_connected);
		for (int i = 0; i < __scale::size; ++i)
		{
			text += char(__scale::characters::not_connected + i);
		}
	}
	set_value(text);
}
