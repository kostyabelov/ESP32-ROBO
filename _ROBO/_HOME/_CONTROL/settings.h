#pragma once

#include "_ROBO/_HOME/settings.h"

class CONTROL_settings: public HOME_settings
{
	public:
		struct s_fields
		{
			inline static ROBO_flag beeper_frequency{};
			inline static ROBO_flag beeper_disabled{};
		};
		struct V
		{
			static constexpr auto CHANNELS = 8;
			static constexpr auto MAX_VALUE = 4095;
		};
		struct BEEPER_FREQUENCY
		{
			static constexpr auto FACTORY = 1953;
			static constexpr auto MINIMAL = 1024;
			static constexpr auto MAXIMAL = 4096;
		};
		struct SMS
		{
			static constexpr auto PHONES = 4;
			static constexpr auto PHONE_SIZE = 17;
			static constexpr auto DELAY_FACTORY = 60;
			static constexpr auto DELAY_MINIMAL = 1;
			static constexpr auto DELAY_MAXIMAL = 3600;
		};
	private:
		struct
		{
			uint16_t m_V_calibration[V::CHANNELS];
			uint32_t m_beeper_frequency;
			bool m_beeper_disabled;
			char m_SMS_phones[SMS::PHONES][SMS::PHONE_SIZE];
			uint16_t m_SMS_delay;
		} m_data{};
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
			add_data_item({sizeof(m_data), reinterpret_cast<uint8_t*>(&m_data)});
		}
};
