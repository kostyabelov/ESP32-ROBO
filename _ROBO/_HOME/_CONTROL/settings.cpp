#include "settings.h"

ROBO_flag CONTROL_settings::s_fields::beeper_frequency;
ROBO_flag CONTROL_settings::s_fields::beeper_disabled;

uint16_t CONTROL_settings::V_calibration(const int channel) const
{
	if (channel < 0 || channel >= V::CHANNELS)
	{
		return 0;
	}
	return m_data.m_V_calibration[channel];
}

void CONTROL_settings::set_V_calibration(const int channel, const uint16_t V_calibration)
{
	if (channel < 0 || channel >= V::CHANNELS)
	{
		return;
	}
	const uint16_t last = m_data.m_V_calibration[channel];
	m_data.m_V_calibration[channel] = V_calibration;
	correct_V_calibration(channel);
	const bool changed = last != m_data.m_V_calibration[channel];
	set_changed(changed);
}

uint32_t CONTROL_settings::beeper_frequency() const
{
	return m_data.m_beeper_frequency;
}

void CONTROL_settings::set_beeper_frequency(const uint32_t beeper_frequency)
{
	const uint32_t last = m_data.m_beeper_frequency;
	m_data.m_beeper_frequency = beeper_frequency;
	correct_beeper_frequency();
	const bool changed = last != m_data.m_beeper_frequency;
	set_changed(changed, s_fields::beeper_frequency);
}

bool CONTROL_settings::beeper_disabled() const
{
	return m_data.m_beeper_disabled;
}

void CONTROL_settings::set_beeper_disabled(const bool beeper_disabled)
{
	const bool last = m_data.m_beeper_disabled;
	m_data.m_beeper_disabled = beeper_disabled;
	const bool changed = last != m_data.m_beeper_disabled;
	set_changed(changed, s_fields::beeper_disabled);
}

std::string CONTROL_settings::SMS_phone(const int index) const
{
	if (index < 0 || index >= SMS::PHONES)
	{
		return {};
	}
	return m_data.m_SMS_phones[index];
}

bool CONTROL_settings::set_SMS_phone(const int index, const std::string& phone)
{
	if (index < 0 || index >= SMS::PHONES || !valid_SMS_phone(phone))
	{
		return false;
	}
	const std::string last = m_data.m_SMS_phones[index];
	zero_strncpy(phone, m_data.m_SMS_phones[index], SMS::PHONE_SIZE);
	set_changed(last != m_data.m_SMS_phones[index]);
	return true;
}

uint16_t CONTROL_settings::SMS_delay() const
{
	return m_data.m_SMS_delay;
}

void CONTROL_settings::set_SMS_delay(const uint16_t delay)
{
	const uint16_t last = m_data.m_SMS_delay;
	m_data.m_SMS_delay = delay;
	correct_SMS_delay();
	set_changed(last != m_data.m_SMS_delay);
}

void CONTROL_settings::correct_V_calibration(const int channel)
{
	if (channel >= 0 && channel < V::CHANNELS && m_data.m_V_calibration[channel] > V::MAX_VALUE)
	{
		m_data.m_V_calibration[channel] = V::MAX_VALUE;
	}
}

void CONTROL_settings::correct_V_calibration()
{
	for (int channel = 0; channel < V::CHANNELS; ++channel)
	{
		correct_V_calibration(channel);
	}
}

void CONTROL_settings::correct_beeper_frequency()
{
	if (0 == m_data.m_beeper_frequency)
	{
		m_data.m_beeper_frequency = BEEPER_FREQUENCY::FACTORY;
		return;
	}
	if (m_data.m_beeper_frequency > BEEPER_FREQUENCY::MAXIMAL)
	{
		m_data.m_beeper_frequency = BEEPER_FREQUENCY::MAXIMAL;
	}
	if (m_data.m_beeper_frequency < BEEPER_FREQUENCY::MINIMAL)
	{
		m_data.m_beeper_frequency = BEEPER_FREQUENCY::MINIMAL;
	}
}

bool CONTROL_settings::valid_SMS_phone(const std::string& phone)
{
	if (phone.empty())
	{
		return true;
	}
	if (phone.size() < 2 || phone.size() >= SMS::PHONE_SIZE || phone.front() != '+' || phone[1] == '0')
	{
		return false;
	}
	for (size_t i = 1; i < phone.size(); ++i)
	{
		if (phone[i] < '0' || phone[i] > '9')
		{
			return false;
		}
	}
	return true;
}

void CONTROL_settings::correct_SMS_phones()
{
	for (auto& phone: m_data.m_SMS_phones)
	{
		if (phone[SMS::PHONE_SIZE - 1] != '\0' || !valid_SMS_phone(phone))
		{
			zero_strncpy("", phone, SMS::PHONE_SIZE);
		}
	}
}

void CONTROL_settings::correct_SMS_delay()
{
	if (0 == m_data.m_SMS_delay)
	{
		m_data.m_SMS_delay = SMS::DELAY_FACTORY;
	}
	else if (m_data.m_SMS_delay > SMS::DELAY_MAXIMAL)
	{
		m_data.m_SMS_delay = SMS::DELAY_MAXIMAL;
	}
}

void CONTROL_settings::correct_data()
{
	HOME_settings::correct_data();
	correct_V_calibration();
	correct_beeper_frequency();
	correct_SMS_phones();
	correct_SMS_delay();
}
