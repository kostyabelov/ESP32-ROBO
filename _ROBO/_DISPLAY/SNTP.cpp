#include "SNTP.h"

esp_err_t ROBO_DISPLAY_SNTP::initialize()
{
	set_interval_millis(__interval_millis);
	return ROBO_DISPLAY_parameter::initialize();
}

void ROBO_DISPLAY_SNTP::process_event()
{
	reset_event();
	std::string text;
	switch (_SNTP.get_state())
	{
		case ROBO_SNTP::__states::processing:
			{
				set_value_color(__status::colors::processing);
				text += __status::characters::processing;
				text += __status::characters::processing;
				break;
			}
		case ROBO_SNTP::__states::failed:
			{
				set_value_color(__status::colors::failed);
				text += __status::characters::failed;
				text += __status::characters::failed;
				break;
			}
		case ROBO_SNTP::__states::none:
			{
				set_value_color(__status::colors::none);
				text += __status::characters::none;
				text += __status::characters::none;
				break;
			}
	}
	set_value(text);
}
