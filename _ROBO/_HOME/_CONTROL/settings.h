#pragma once

#include "_ROBO/_HOME/settings.h"

class CONTROL_settings: public HOME_settings
{
	public:
		struct __fields
		{
			static ROBO_flag beeper_frequency;
			static ROBO_flag beeper_disabled;
		};
		struct __V
		{
			static constexpr auto channels = 8;
			static constexpr auto max_value = 4095;
		};
		struct __beeper_frequency
		{
			static constexpr auto factory = 1953;
			static constexpr auto minimal = 1024;
			static constexpr auto maximal = 4096;
		};
		struct __SMS
		{
			static constexpr auto phones = 4;
			static constexpr auto phone_size = 17;
			static constexpr auto delay_factory = 60;
			static constexpr auto delay_minimal = 1;
			static constexpr auto delay_maximal = 3600;
		};
	private:
		struct __data
		{
			uint16_t _V_calibration[__V::channels];
			uint32_t _beeper_frequency;
			bool _beeper_disabled;
			char _SMS_phones[__SMS::phones][__SMS::phone_size];
			uint16_t _SMS_delay;
		} _data{};
	public:
		uint16_t V_calibration(const int channel) const;
		void set_V_calibration(const int channel, const uint16_t V_calibration);
		uint32_t beeper_frequency() const;
		void set_beeper_frequency(const uint32_t beeper_frequency);
		bool beeper_disabled() const;
		void set_beeper_disabled(const bool beeper_disabled);
		std::string SMS_phone(const int index) const;
		bool set_SMS_phone(const int index, const std::string& phone);
		uint16_t SMS_delay() const;
		void set_SMS_delay(const uint16_t delay);
	private:
		void correct_V_calibration(const int channel);
		void correct_V_calibration();
		void correct_beeper_frequency();
		static bool valid_SMS_phone(const std::string& phone);
		void correct_SMS_phones();
		void correct_SMS_delay();
		void correct_data() override;
	public:
		CONTROL_settings(ROBO_NVS_storage& NVS_storage):
			HOME_settings(NVS_storage)
		{
			add_data_item({sizeof(_data), reinterpret_cast<uint8_t*>(&_data)});
		}
};
