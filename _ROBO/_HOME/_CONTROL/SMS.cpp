#include "SMS.h"
#include <esp_log.h>
#include <format>
#include <cmath>

void CONTROL_SMS::notify(const CONTROL::__L_states L_state)
{
	const char* message = nullptr;
	switch (L_state)
	{
		case CONTROL::__L_states::POWER_ON:
			return;
		case CONTROL::__L_states::UP_1:
			message = "LINE FAILURE: L2 L3";
			break;
		case CONTROL::__L_states::UP_2:
			message = "LINE FAILURE: L1 L3";
			break;
		case CONTROL::__L_states::UP_3:
			message = "LINE FAILURE: L1 L2";
			break;
		case CONTROL::__L_states::UP_1_2:
			message = "LINE FAILURE: L3";
			break;
		case CONTROL::__L_states::UP_1_3:
			message = "LINE FAILURE: L2";
			break;
		case CONTROL::__L_states::UP_2_3:
			message = "LINE FAILURE: L1";
			break;
		case CONTROL::__L_states::UP_1_2_3:
			message = "LINE RESTORED";
			break;
		case CONTROL::__L_states::DOWN:
			message = "LINE FAILURE: ALL PHASES";
			break;
	}
	if (nullptr == message)
	{
		return;
	}
	ESP_LOGI(TAG, "%s", message);
	__notification notification;
	notification.message = message;
	bool has_phones = false;
	for (int index = 0; index < CONTROL_settings::SMS::PHONES; ++index)
	{
		notification.phones[index] = settings_.SMS_phone(index);
		has_phones |= !notification.phones[index].empty();
	}
	if (!has_phones)
	{
		return;
	}
	if (SMS_queue_.size() >= SMS_QUEUE_MAX_SIZE)
	{
		ESP_LOGE(TAG, "SMS queue overflow");
		return;
	}
	SMS_queue_.push(notification);
}

void CONTROL_SMS::process_SMS()
{
	if (SMS_queue_.empty() || command_SMS_.busy())
	{
		return;
	}
	auto& notification = SMS_queue_.front();
	if (SMS_active_)
	{
		using states = ROBO_SIM800L::__command::__states;
		const auto state = command_SMS_.get_state();
		bool modem_error = false;
		bool SMS_reference = false;

		while (auto response = command_SMS_.get_response())
		{
			ESP_LOGI(TAG, "SMS: %s", response->c_str());
			modem_error |= *response == "ERROR" || response->starts_with("+CMS ERROR:") || response->starts_with("+CME ERROR:");
			SMS_reference |= response->starts_with("+CMGS:");
		}
		command_SMS_.reset();
		SMS_active_ = false;
		if (states::OK == state)
		{
			ESP_LOGI(TAG, "SMS phone %d: OK", notification.index);
		}
		else
		{
			ESP_LOGW(TAG, "SMS phone %d: failed, state=%d", notification.index, static_cast<int>(state));
			if (states::ERROR == state && modem_error && !SMS_reference && SMS_retries_ < SMS_MAX_RETRIES)
			{
				++SMS_retries_;
				ESP_LOGW(TAG, "SMS phone %d: retry %d/%d", notification.index, static_cast<int>(SMS_retries_), SMS_MAX_RETRIES);
				SMS_wait_started_millis_ = ROBO_timer::millis();
				SMS_wait_interval_millis_ = SMS_RETRY_INTERVAL_MILLIS;
				return;
			}
		}
		SMS_retries_ = 0;
		++notification.index;
	}
	if (SMS_wait_interval_millis_ != 0)
	{
		if (!ROBO_timer::exceeded(ROBO_timer::millis(), SMS_wait_started_millis_, SMS_wait_interval_millis_))
		{
			return;
		}
		SMS_wait_interval_millis_ = 0;
	}
	while (notification.index < CONTROL_settings::SMS::PHONES && notification.phones[notification.index].empty())
	{
		++notification.index;
	}
	if (notification.index == CONTROL_settings::SMS::PHONES)
	{
		SMS_queue_.pop();
		return;
	}
	SMS_active_ = control_.SIM800L().push_SMS(command_SMS_, notification.phones[notification.index], notification.message);
	if (!SMS_active_)
	{
		SMS_wait_started_millis_ = ROBO_timer::millis();
		SMS_wait_interval_millis_ = SMS_PUSH_INTERVAL_MILLIS;
	}
}

bool CONTROL_SMS::SMS_authorized(const std::string& phone) const
{
	if (phone.empty())
	{
		return false;
	}
	for (int index = 0; index < CONTROL_settings::SMS::PHONES; ++index)
	{
		if (settings_.SMS_phone(index) == phone)
		{
			return true;
		}
	}
	return false;
}

std::string CONTROL_SMS::SMS_status()
{
	if (control_.L_state() == CONTROL::__L_states::POWER_ON)
	{
		return "POWER ON";
	}
	using channels = CONTROL::ADC_CHANNELS;
	const char* source = "UNKNOWN";
	switch (control_.S_connection())
	{
		case CONTROL::__S_connection::LINE:
			source = "LINE";
			break;

		case CONTROL::__S_connection::GENERATOR:
			source = "GENERATOR";
			break;

		case CONTROL::__S_connection::UNKNOWN:
			break;
	}
	return std::format(
			"L1={} L2={} L3={}\n"
			"S1={} S2={} S3={}\n"
			"G={} A={}\n"
			"SRC={}",
			control_.voltage(channels::L1),
			control_.voltage(channels::L2),
			control_.voltage(channels::L3),
			control_.voltage(channels::S1),
			control_.voltage(channels::S2),
			control_.voltage(channels::S3),
			control_.voltage(channels::G),
			control_.voltage(channels::A),
			source);
}

std::string CONTROL_SMS::SMS_float(const float_optional_t value)
{
	return value && std::isfinite(*value) ? std::format("{:.1f}", *value) : "-";
}

std::string CONTROL_SMS::SMS_frequency()
{
	if (control_.L_state() == CONTROL::__L_states::POWER_ON)
	{
		return "POWER ON";
	}
	using channels = CONTROL::ADC_CHANNELS;
	return std::format(
			"L1={} L2={} L3={}\n"
			"S1={} S2={} S3={}\n"
			"G={} A={}",
			SMS_float(control_.frequency(channels::L1)),
			SMS_float(control_.frequency(channels::L2)),
			SMS_float(control_.frequency(channels::L3)),
			SMS_float(control_.frequency(channels::S1)),
			SMS_float(control_.frequency(channels::S2)),
			SMS_float(control_.frequency(channels::S3)),
			SMS_float(control_.frequency(channels::G)),
			SMS_float(control_.frequency(channels::A)));
}

std::string CONTROL_SMS::SMS_climate()
{
	return std::format(
			"OUT: {} C {} %\n"
			"IN: {} C {} %\n"
			"P: {} mmHg",
			SMS_float(MQTT_processor_.WST_temperature()),
			SMS_float(MQTT_processor_.WST_humidity()),
			SMS_float(control_.AHT21().temperature()),
			SMS_float(control_.AHT21().humidity()),
			SMS_float(control_.BMP280().pressure_mmHg()));
}

void CONTROL_SMS::process_SMS_command(const ROBO_SIM800L::__SMS_message& SMS)
{
	if (!SMS_authorized(SMS.phone_))
	{
		ESP_LOGW(TAG, "Unauthorized SMS");
		return;
	}
	std::string command = SMS.text_;
	ROBO_std::trim(command);
	ROBO_std::to_upper(command);
	__notification notification;
	if (command == "PING")
	{
		notification.message = "PONG";
	}
	else if (command == "STATUS")
	{
		notification.message = SMS_status();
	}
	else if (command == "FREQUENCY")
	{
		notification.message = SMS_frequency();
	}
	else if (command == "CLIMATE")
	{
		notification.message = SMS_climate();
	}
	else
	{
		return;
	}
	if (SMS_queue_.size() >= SMS_QUEUE_MAX_SIZE - 1)
	{
		ESP_LOGW(TAG, "SMS reply queue overflow");
		return;
	}
	if (notification.message.empty() || notification.message.size() > 160)
	{
		ESP_LOGE(TAG, "Invalid SMS reply length");
		return;
	}
	notification.phones[0] = SMS.phone_;
	SMS_queue_.push(notification);
}

void CONTROL_SMS::process_SMS_receive()
{
	auto& SIM800L = control_.SIM800L();
	const auto PDU = SIM800L.get_SMS_PDU();
	if (!PDU)
	{
		return;
	}
	const auto SMS = ROBO_SIM800L::decode_SMS_PDU(*PDU);
	if (SMS)
	{
		process_SMS_command(*SMS);
	}
	else
	{
		ESP_LOGW(TAG, "SMS decode failed: %s,%d", PDU->memory_.c_str(), PDU->index_);
	}
	if (!SIM800L.acknowledge_SMS_PDU())
	{
		ESP_LOGE(TAG, "SMS acknowledge failed");
	}
}

void CONTROL_SMS::process_raw()
{
	process_SMS_receive();
	const auto L_state = control_.L_state();
	if (CONTROL::__L_states::POWER_ON == L_state)
	{
		process_SMS();
		return;
	}
	const bool L_up = CONTROL::__L_states::UP_1_2_3 == L_state;
	switch (state_)
	{
		case __states::NORMAL:
			if (!L_up)
			{
				failure_millis_ = ROBO_timer::millis();
				state_ = __states::WAITING;
			}
			break;

		case __states::WAITING:
			if (L_up)
			{
				state_ = __states::NORMAL;
			}
			else if (ROBO_timer::exceeded(ROBO_timer::millis(), failure_millis_, static_cast<ROBO_timer::tick_t>(settings_.SMS_delay()) * 1000))
			{
				state_ = __states::FAILURE;
				notify(L_state);
			}
			break;

		case __states::FAILURE:
			if (L_up)
			{
				state_ = __states::NORMAL;
				notify(L_state);
			}
			break;
	}
	process_SMS();
}
