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
	switch (_SNTP.get_state())
	{
		case ROBO_SNTP::__states::PROCESSING:
			{
				set_value_color(STATUS::colors::PROCESSING);
				text.assign(2, STATUS::characters::PROCESSING);
				break;
			}
		case ROBO_SNTP::__states::FAILED:
			{
				set_value_color(STATUS::colors::FAILED);
				text.assign(2, STATUS::characters::FAILED);
				break;
			}
		case ROBO_SNTP::__states::NONE:
			{
				set_value_color(STATUS::colors::NONE);
				text.assign(2, STATUS::characters::NONE);
				break;
			}
	}
	set_value(text);
}
