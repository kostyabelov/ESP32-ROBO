#include "WIFI.h"

esp_err_t ROBO_DISPLAY_WIFI::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	return ROBO_DISPLAY_parameter::initialize();
}

void ROBO_DISPLAY_WIFI::process_event()
{
	reset_event();
	std::string text;
	if (ROBO_WIFI_device::connected())
	{
		set_value_color(__scale::colors::CONNECTED);
		int scale_level = 0;
		const int RSSI = ROBO_WIFI_device::RSSI();
		scale_level += RSSI >= __scale::RSSI::LEVEL_1;
		scale_level += RSSI >= __scale::RSSI::LEVEL_2;
		scale_level += RSSI >= __scale::RSSI::LEVEL_3;
		scale_level += RSSI >= __scale::RSSI::LEVEL_4;
		scale_level += RSSI >= __scale::RSSI::LEVEL_5;
		scale_level += RSSI >= __scale::RSSI::LEVEL_6;
		for (int i = 0; i < __scale::SIZE; ++i)
		{
			text += i < scale_level ? char(__scale::characters::SCALE + i) : __scale::characters::EMPTY;
		}
	}
	else
	{
		set_value_color(__scale::colors::NOT_CONNECTED);
		for (int i = 0; i < __scale::SIZE; ++i)
		{
			text += char(__scale::characters::NOT_CONNECTED + i);
		}
	}
	set_value(text);
}
