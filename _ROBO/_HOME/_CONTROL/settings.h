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
	private:
		struct __data
		{
			uint16_t _V_calibration[__V::channels];
			uint32_t _beeper_frequency;
			bool _beeper_disabled;
		} _data{};
	public:
		uint16_t V_calibration(const int channel) const;
		void set_V_calibration(const int channel, const uint16_t V_calibration);
		uint32_t beeper_frequency() const;
		void set_beeper_frequency(const uint32_t beeper_frequency);
		bool beeper_disabled() const;
		void set_beeper_disabled(const bool beeper_disabled);
	private:
		void correct_V_calibration(const int channel);
		void correct_V_calibration();
		void correct_beeper_frequency();
		void correct_data() override;
	public:
		CONTROL_settings(ROBO_NVS_storage& NVS_storage):
			HOME_settings(NVS_storage)
		{
			add_data_item({sizeof(_data), reinterpret_cast<uint8_t*>(&_data)});
		}
};
