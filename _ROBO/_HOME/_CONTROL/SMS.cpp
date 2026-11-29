#include "SMS.h"
#include <esp_log.h>

void CONTROL_SMS::notify(const CONTROL::__L_states L_state)
{
	if (CONTROL::__L_states::up_1_2_3 == L_state)
	{
		ESP_LOGI(__TAG, "Line restored");
	}
	else
	{
		ESP_LOGI(__TAG, "Line failure, L_state=%d", static_cast<int>(L_state));
	}
}

void CONTROL_SMS::process_raw()
{
	const auto L_state = _control.L_state();
	if (CONTROL::__L_states::power_on == L_state)
	{
		return;
	}
	const bool L_up = CONTROL::__L_states::up_1_2_3 == L_state;
	switch (_state)
	{
		case __states::NORMAL:
			if (!L_up)
			{
				_failure_millis = ROBO_timer::millis();
				_state = __states::WAITING;
			}
			break;

		case __states::WAITING:
			if (L_up)
			{
				_state = __states::NORMAL;
			}
			else if (ROBO_timer::exceeded(ROBO_timer::millis(), _failure_millis, static_cast<ROBO_timer::__type>(_settings.SMS_delay()) * 1000))
			{
				_state = __states::FAILURE;
				notify(L_state);
			}
			break;

		case __states::FAILURE:
			if (L_up)
			{
				_state = __states::NORMAL;
				notify(L_state);
			}
			break;
	}
}
