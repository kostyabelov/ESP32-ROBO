#include "SMS.h"
#include <esp_log.h>
#include <format>
#include <cmath>
#include <utility>

void CONTROL_SMS::notify(const CONTROL::e_L_states L_state)
{
	const char* message = nullptr;
	switch (L_state)
	{
		case CONTROL::e_L_states::POWER_ON:
			return;
		case CONTROL::e_L_states::UP_1:
			message = "LINE FAILURE: L2 L3";
			break;
		case CONTROL::e_L_states::UP_2:
			message = "LINE FAILURE: L1 L3";
			break;
		case CONTROL::e_L_states::UP_3:
			message = "LINE FAILURE: L1 L2";
			break;
		case CONTROL::e_L_states::UP_1_2:
			message = "LINE FAILURE: L3";
			break;
		case CONTROL::e_L_states::UP_1_3:
			message = "LINE FAILURE: L2";
			break;
		case CONTROL::e_L_states::UP_2_3:
			message = "LINE FAILURE: L1";
			break;
		case CONTROL::e_L_states::UP_1_2_3:
			message = "LINE RESTORED";
			break;
		case CONTROL::e_L_states::DOWN:
			message = "LINE FAILURE: ALL PHASES";
			break;
	}
	if (nullptr == message)
	{
		return;
	}
	ESP_LOGI(TAG, "%s", message);
	s_notification notification;
	notification.message = message;
	bool has_phones = false;
	for (int index = 0; index < CONTROL_settings::SMS::PHONES; ++index)
	{
		notification.phones[index] = m_settings.SMS_phone(index);
		has_phones |= !notification.phones[index].empty();
	}
	if (!has_phones)
	{
		return;
	}
	if (m_SMS_queue.size() >= SMS_QUEUE_MAX_SIZE)
	{
		ESP_LOGE(TAG, "SMS queue overflow");
		return;
	}
	m_SMS_queue.push(std::move(notification));
}

void CONTROL_SMS::process_SMS()
{
	if (m_SMS_queue.empty() || m_command_SMS.busy())
	{
		return;
	}
	auto& notification = m_SMS_queue.front();
	if (m_SMS_active)
	{
		using states = ROBO_SIM800L::command::e_states;
		const auto state = m_command_SMS.get_state();
		bool modem_error = false;
		bool SMS_reference = false;

		while (auto response = m_command_SMS.get_response())
		{
			ESP_LOGI(TAG, "SMS: %s", response->c_str());
			modem_error |= *response == "ERROR" || response->starts_with("+CMS ERROR:") || response->starts_with("+CME ERROR:");
			SMS_reference |= response->starts_with("+CMGS:");
		}
		m_command_SMS.reset();
		m_SMS_active = false;
		if (states::OK == state)
		{
			ESP_LOGI(TAG, "SMS phone %d: OK", notification.index);
		}
		else
		{
			ESP_LOGW(TAG, "SMS phone %d: failed, state=%d", notification.index, static_cast<int>(state));
			if (states::ERROR == state && modem_error && !SMS_reference && m_SMS_retries < SMS_MAX_RETRIES)
			{
				++m_SMS_retries;
				ESP_LOGW(TAG, "SMS phone %d: retry %d/%d", notification.index, static_cast<int>(m_SMS_retries), SMS_MAX_RETRIES);
				m_SMS_wait_started_millis = ROBO_timer::millis();
				m_SMS_wait_interval_millis = SMS_RETRY_INTERVAL_MILLIS;
				return;
			}
		}
		m_SMS_retries = 0;
		++notification.index;
	}
	if (m_SMS_wait_interval_millis != 0)
	{
		if (!ROBO_timer::exceeded(ROBO_timer::millis(), m_SMS_wait_started_millis, m_SMS_wait_interval_millis))
		{
			return;
		}
		m_SMS_wait_interval_millis = 0;
	}
	while (notification.index < CONTROL_settings::SMS::PHONES && notification.phones[notification.index].empty())
	{
		++notification.index;
	}
	if (notification.index == CONTROL_settings::SMS::PHONES)
	{
		m_SMS_queue.pop();
		return;
	}
	m_SMS_active = m_control.SIM800L().push_SMS(m_command_SMS, notification.phones[notification.index], notification.message);
	if (!m_SMS_active)
	{
		m_SMS_wait_started_millis = ROBO_timer::millis();
		m_SMS_wait_interval_millis = SMS_PUSH_INTERVAL_MILLIS;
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
		if (m_settings.SMS_phone(index) == phone)
		{
			return true;
		}
	}
	return false;
}

std::string CONTROL_SMS::SMS_status()
{
	if (m_control.L_state() == CONTROL::e_L_states::POWER_ON)
	{
		return "POWER ON";
	}
	using channels = CONTROL::ADC_CHANNELS;
	const char* source = "UNKNOWN";
	switch (m_control.S_connection())
	{
		case CONTROL::e_S_connection_states::LINE:
			source = "LINE";
			break;

		case CONTROL::e_S_connection_states::GENERATOR:
			source = "GENERATOR";
			break;

		case CONTROL::e_S_connection_states::UNKNOWN:
			break;
	}
	return std::format(
			"L1={} L2={} L3={}\n"
			"S1={} S2={} S3={}\n"
			"G={} A={}\n"
			"SRC={}",
			m_control.voltage(channels::L1),
			m_control.voltage(channels::L2),
			m_control.voltage(channels::L3),
			m_control.voltage(channels::S1),
			m_control.voltage(channels::S2),
			m_control.voltage(channels::S3),
			m_control.voltage(channels::G),
			m_control.voltage(channels::A),
			source);
}

std::string CONTROL_SMS::SMS_float(const float_optional_t value)
{
	return value && std::isfinite(*value) ? std::format("{:.1f}", *value) : "-";
}

std::string CONTROL_SMS::SMS_frequency()
{
	if (m_control.L_state() == CONTROL::e_L_states::POWER_ON)
	{
		return "POWER ON";
	}
	using channels = CONTROL::ADC_CHANNELS;
	return std::format(
			"L1={} L2={} L3={}\n"
			"S1={} S2={} S3={}\n"
			"G={} A={}",
			SMS_float(m_control.frequency(channels::L1)),
			SMS_float(m_control.frequency(channels::L2)),
			SMS_float(m_control.frequency(channels::L3)),
			SMS_float(m_control.frequency(channels::S1)),
			SMS_float(m_control.frequency(channels::S2)),
			SMS_float(m_control.frequency(channels::S3)),
			SMS_float(m_control.frequency(channels::G)),
			SMS_float(m_control.frequency(channels::A)));
}

std::string CONTROL_SMS::SMS_climate()
{
	return std::format(
			"OUT: {} C {} %\n"
			"IN: {} C {} %\n"
			"P: {} mmHg",
			SMS_float(m_MQTT_processor.WST_temperature()),
			SMS_float(m_MQTT_processor.WST_humidity()),
			SMS_float(m_control.AHT21().temperature()),
			SMS_float(m_control.AHT21().humidity()),
			SMS_float(m_control.BMP280().pressure_mmHg()));
}

void CONTROL_SMS::process_SMS_command(const ROBO_SIM800L::s_SMS_message& SMS)
{
	if (!SMS_authorized(SMS.m_phone))
	{
		ESP_LOGW(TAG, "Unauthorized SMS");
		return;
	}
	std::string command = SMS.m_text;
	ROBO_std::trim(command);
	ROBO_std::to_upper(command);
	s_notification notification;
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
	if (m_SMS_queue.size() >= SMS_QUEUE_MAX_SIZE - 1)
	{
		ESP_LOGW(TAG, "SMS reply queue overflow");
		return;
	}
	if (notification.message.empty() || notification.message.size() > 160)
	{
		ESP_LOGE(TAG, "Invalid SMS reply length");
		return;
	}
	notification.phones[0] = SMS.m_phone;
	m_SMS_queue.push(std::move(notification));
}

void CONTROL_SMS::process_SMS_receive()
{
	auto& SIM800L = m_control.SIM800L();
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
		ESP_LOGW(TAG, "SMS decode failed: %s,%d", PDU->m_memory.c_str(), PDU->m_index);
	}
	if (!SIM800L.acknowledge_SMS_PDU())
	{
		ESP_LOGE(TAG, "SMS acknowledge failed");
	}
}

void CONTROL_SMS::process_raw()
{
	process_SMS_receive();
	const auto L_state = m_control.L_state();
	if (CONTROL::e_L_states::POWER_ON == L_state)
	{
		process_SMS();
		return;
	}
	const bool L_up = CONTROL::e_L_states::UP_1_2_3 == L_state;
	switch (m_state)
	{
		case e_states::NORMAL:
			if (!L_up)
			{
				m_failure_millis = ROBO_timer::millis();
				m_state = e_states::WAITING;
			}
			break;

		case e_states::WAITING:
			if (L_up)
			{
				m_state = e_states::NORMAL;
			}
			else if (ROBO_timer::exceeded(ROBO_timer::millis(), m_failure_millis, static_cast<ROBO_timer::tick_t>(m_settings.SMS_delay()) * 1000))
			{
				m_state = e_states::FAILURE;
				notify(L_state);
			}
			break;

		case e_states::FAILURE:
			if (L_up)
			{
				m_state = e_states::NORMAL;
				notify(L_state);
			}
			break;
	}
	process_SMS();
}
