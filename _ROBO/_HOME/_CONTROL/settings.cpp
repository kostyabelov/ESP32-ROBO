#include "settings.h"

ROBO_flag CONTROL_settings::__fields::beeper_frequency;
ROBO_flag CONTROL_settings::__fields::beeper_disabled;

uint16_t CONTROL_settings::V_calibration(const int channel) const
{
	if (channel < 0 || channel >= V::CHANNELS)
	{
		return 0;
	}
	return data_.V_calibration_[channel];
}

void CONTROL_settings::set_V_calibration(const int channel, const uint16_t V_calibration)
{
	if (channel < 0 || channel >= V::CHANNELS)
	{
		return;
	}
	const uint16_t last = data_.V_calibration_[channel];
	data_.V_calibration_[channel] = V_calibration;
	correct_V_calibration(channel);
	const bool changed = last != data_.V_calibration_[channel];
	set_changed(changed);
}

uint32_t CONTROL_settings::beeper_frequency() const
{
	return data_.beeper_frequency_;
}

void CONTROL_settings::set_beeper_frequency(const uint32_t beeper_frequency)
{
	const uint32_t last = data_.beeper_frequency_;
	data_.beeper_frequency_ = beeper_frequency;
	correct_beeper_frequency();
	const bool changed = last != data_.beeper_frequency_;
	set_changed(changed, __fields::beeper_frequency);
}

bool CONTROL_settings::beeper_disabled() const
{
	return data_.beeper_disabled_;
}

void CONTROL_settings::set_beeper_disabled(const bool beeper_disabled)
{
	const bool last = data_.beeper_disabled_;
	data_.beeper_disabled_ = beeper_disabled;
	const bool changed = last != data_.beeper_disabled_;
	set_changed(changed, __fields::beeper_disabled);
}

std::string CONTROL_settings::SMS_phone(const int index) const
{
	if (index < 0 || index >= SMS::PHONES)
	{
		return {};
	}
	return data_.SMS_phones_[index];
}

bool CONTROL_settings::set_SMS_phone(const int index, const std::string& phone)
{
	if (index < 0 || index >= SMS::PHONES || !valid_SMS_phone(phone))
	{
		return false;
	}
	const std::string last = data_.SMS_phones_[index];
	zero_strncpy(phone, data_.SMS_phones_[index], SMS::PHONE_SIZE);
	set_changed(last != data_.SMS_phones_[index]);
	return true;
}

uint16_t CONTROL_settings::SMS_delay() const
{
	return data_.SMS_delay_;
}

void CONTROL_settings::set_SMS_delay(const uint16_t delay)
{
	const uint16_t last = data_.SMS_delay_;
	data_.SMS_delay_ = delay;
	correct_SMS_delay();
	set_changed(last != data_.SMS_delay_);
}

void CONTROL_settings::correct_V_calibration(const int channel)
{
	if (channel >= 0 && channel < V::CHANNELS && data_.V_calibration_[channel] > V::MAX_VALUE)
	{
		data_.V_calibration_[channel] = V::MAX_VALUE;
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
	if (0 == data_.beeper_frequency_)
	{
		data_.beeper_frequency_ = BEEPER_FREQUENCY::FACTORY;
		return;
	}
	if (data_.beeper_frequency_ > BEEPER_FREQUENCY::MAXIMAL)
	{
		data_.beeper_frequency_ = BEEPER_FREQUENCY::MAXIMAL;
	}
	if (data_.beeper_frequency_ < BEEPER_FREQUENCY::MINIMAL)
	{
		data_.beeper_frequency_ = BEEPER_FREQUENCY::MINIMAL;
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
	for (auto& phone: data_.SMS_phones_)
	{
		if (phone[SMS::PHONE_SIZE - 1] != '\0' || !valid_SMS_phone(phone))
		{
			zero_strncpy("", phone, SMS::PHONE_SIZE);
		}
	}
}

void CONTROL_settings::correct_SMS_delay()
{
	if (0 == data_.SMS_delay_)
	{
		data_.SMS_delay_ = SMS::DELAY_FACTORY;
	}
	else if (data_.SMS_delay_ > SMS::DELAY_MAXIMAL)
	{
		data_.SMS_delay_ = SMS::DELAY_MAXIMAL;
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
