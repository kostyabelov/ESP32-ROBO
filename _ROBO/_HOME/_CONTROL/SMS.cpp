#include "SMS.h"
#include <esp_log.h>

void CONTROL_SMS::notify(const CONTROL::__L_states L_state)
{
	const char* message = nullptr;
	switch (L_state)
	{
		case CONTROL::__L_states::power_on:
			return;
		case CONTROL::__L_states::up_1:
			message = "LINE FAILURE: L2 L3";
			break;
		case CONTROL::__L_states::up_2:
			message = "LINE FAILURE: L1 L3";
			break;
		case CONTROL::__L_states::up_3:
			message = "LINE FAILURE: L1 L2";
			break;
		case CONTROL::__L_states::up_1_2:
			message = "LINE FAILURE: L3";
			break;
		case CONTROL::__L_states::up_1_3:
			message = "LINE FAILURE: L2";
			break;
		case CONTROL::__L_states::up_2_3:
			message = "LINE FAILURE: L1";
			break;
		case CONTROL::__L_states::up_1_2_3:
			message = "LINE RESTORED";
			break;
		case CONTROL::__L_states::down:
			message = "LINE FAILURE: ALL PHASES";
			break;
	}
	if (nullptr == message)
	{
		return;
	}
	ESP_LOGI(__TAG, "%s", message);
	__notification notification;
	notification.message = message;
	bool has_phones = false;
	for (int index = 0; index < CONTROL_settings::__SMS::phones; ++index)
	{
		notification.phones[index] = _settings.SMS_phone(index);
		has_phones |= !notification.phones[index].empty();
	}
	if (!has_phones)
	{
		return;
	}
	if (_SMS_queue.size() >= __SMS_queue_max_size)
	{
		ESP_LOGE(__TAG, "SMS queue overflow");
		return;
	}
	_SMS_queue.push(notification);
}

void CONTROL_SMS::process_SMS()
{
	if (_SMS_queue.empty() || _command_SMS.busy())
	{
		return;
	}
	auto& notification = _SMS_queue.front();
	if (_SMS_active)
	{
		using states = ROBO_SIM800L::__command::__states;
		const auto state = _command_SMS.get_state();
		bool modem_error = false;
		bool SMS_reference = false;

		while (auto response = _command_SMS.get_response())
		{
			ESP_LOGI(__TAG, "SMS: %s", response->c_str());
			modem_error |= *response == "ERROR" || response->starts_with("+CMS ERROR:") || response->starts_with("+CME ERROR:");
			SMS_reference |= response->starts_with("+CMGS:");
		}
		_command_SMS.reset();
		_SMS_active = false;
		if (states::OK == state)
		{
			ESP_LOGI(__TAG, "SMS phone %d: OK", notification.index);
		}
		else
		{
			ESP_LOGW(__TAG, "SMS phone %d: failed, state=%d", notification.index, static_cast<int>(state));
			if (states::ERROR == state && modem_error && !SMS_reference && _SMS_retries < __SMS_max_retries)
			{
				++_SMS_retries;
				ESP_LOGW(__TAG, "SMS phone %d: retry %d/%d", notification.index, static_cast<int>(_SMS_retries), __SMS_max_retries);
				_SMS_wait_started_millis = ROBO_timer::millis();
				_SMS_wait_interval_millis = __SMS_retry_interval_millis;
				return;
			}
		}
		_SMS_retries = 0;
		++notification.index;
	}
	if (_SMS_wait_interval_millis != 0)
	{
		if (!ROBO_timer::exceeded(ROBO_timer::millis(), _SMS_wait_started_millis, _SMS_wait_interval_millis))
		{
			return;
		}
		_SMS_wait_interval_millis = 0;
	}
	while (notification.index < CONTROL_settings::__SMS::phones && notification.phones[notification.index].empty())
	{
		++notification.index;
	}
	if (notification.index == CONTROL_settings::__SMS::phones)
	{
		_SMS_queue.pop();
		return;
	}
	_SMS_active = _control.SIM800L().push_SMS(_command_SMS, notification.phones[notification.index], notification.message);
	if (!_SMS_active)
	{
		_SMS_wait_started_millis = ROBO_timer::millis();
		_SMS_wait_interval_millis = __SMS_push_interval_millis;
	}
}

void CONTROL_SMS::process_SMS_receive()
{
	auto& SIM800L = _control.SIM800L();
	const auto PDU = SIM800L.get_SMS_PDU();
	if (!PDU)
	{
		return;
	}
	const auto SMS = ROBO_SIM800L::decode_SMS_PDU(*PDU);
	if (SMS)
	{
		std::string text = SMS->_text;
		for (auto& c: text)
		{
			if (static_cast<unsigned char>(c) < 0x20 || c == 0x7f)
			{
				c = ' ';
			}
		}
		ESP_LOGI(__TAG, "SMS received: %s,%d, %s: %s", SMS->_memory.c_str(), SMS->_index, SMS->_phone.c_str(), text.c_str());
	}
	else
	{
		ESP_LOGW(__TAG, "SMS decode failed: %s,%d", PDU->_memory.c_str(), PDU->_index);
	}
	if (!SIM800L.acknowledge_SMS_PDU())
	{
		ESP_LOGE(__TAG, "SMS acknowledge failed");
	}
}

void CONTROL_SMS::process_raw()
{
	process_SMS_receive();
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
	process_SMS();
}
