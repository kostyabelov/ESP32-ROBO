#include "SNTP.h"

esp_err_t ROBO_DISPLAY_SNTP::initialize()
{
	set_interval_millis(INTERVAL_MILLIS);
	return ROBO_DISPLAY_parameter::initialize();
}

void ROBO_DISPLAY_SNTP::process_event()
{
	reset_event();
	std::string text;
	switch (m_SNTP.get_state())
	{
		case ROBO_SNTP::e_states::PROCESSING:
			{
				set_value_color(STATUS::COLORS::PROCESSING);
				text.assign(2, STATUS::CHARACTERS::PROCESSING);
				break;
			}
		case ROBO_SNTP::e_states::FAILED:
			{
				set_value_color(STATUS::COLORS::FAILED);
				text.assign(2, STATUS::CHARACTERS::FAILED);
				break;
			}
		case ROBO_SNTP::e_states::NONE:
			{
				set_value_color(STATUS::COLORS::NONE);
				text.assign(2, STATUS::CHARACTERS::NONE);
				break;
			}
	}
	set_value(text);
}
