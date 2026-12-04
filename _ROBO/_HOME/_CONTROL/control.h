#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/_CONTROL/power_control.h"

class CONTROL: public HOME
{
	public:
		// TODO (possibly)
		static constexpr auto MAXIMAL_MEASURE_FAILS = 3;
		static constexpr auto PHASE_SHIFT_COUNTER = 5;
		struct ADC_CHANNELS
		{
#if CONFIG_IDF_TARGET_ESP32S2
			static constexpr auto L1 = ADC_CHANNEL_1;
			static constexpr auto L2 = ADC_CHANNEL_3;
			static constexpr auto L3 = ADC_CHANNEL_5;
			static constexpr auto G = ADC_CHANNEL_7;
			static constexpr auto S1 = ADC_CHANNEL_0;
			static constexpr auto S2 = ADC_CHANNEL_2;
			static constexpr auto S3 = ADC_CHANNEL_4;
			static constexpr auto A = ADC_CHANNEL_6;
#else
			static constexpr auto L1 = ADC_CHANNEL_2;
			static constexpr auto L2 = ADC_CHANNEL_4;
			static constexpr auto L3 = ADC_CHANNEL_5;
			static constexpr auto G = ADC_CHANNEL_6;
			static constexpr auto S1 = ADC_CHANNEL_0;
			static constexpr auto S2 = ADC_CHANNEL_1;
			static constexpr auto S3 = ADC_CHANNEL_3;
			static constexpr auto A = ADC_CHANNEL_7;
#endif
		};
		enum class __L_states
		{
			POWER_ON,
			UP_1,
			UP_2,
			UP_3,
			UP_1_2,
			UP_1_3,
			UP_2_3,
			UP_1_2_3,
			DOWN
		};
		enum class __phase_shifts
		{
			UNKNOWN,
			VALUE_0,
			VALUE_120
		};
		enum class __S_connection
		{
			UNKNOWN,
			LINE,
			GENERATOR
		};
	private:
		ROBO_SIM800L& SIM800L_;
		CONTROL_settings& settings_;
		CONTROL_power_control& power_control_;
		struct __amplitude
		{
			private:
				static constexpr auto BUFFER_SIZE = 20;
				int buffer_[BUFFER_SIZE]{};
				int current_{0};
				int fails_{0};
				int average_{0};
				bool clear_{true};
			public:
				int average() const
				{
					return average_;
				}
				void clear()
				{
					average_ = 0;
					for (int i = 0; i < BUFFER_SIZE; ++i)
					{
						buffer_[i] = 0;
					}
					current_ = 0;
					clear_ = true;
				}
				void set(const int amplitude)
				{
					if (amplitude > 0)
					{
						fails_ = 0;
						buffer_[current_++] = amplitude;
						if (BUFFER_SIZE == current_)
						{
							current_ = 0;
						}
						int sum = 0;
						int counter = 0;
						for (int i = 0; i < BUFFER_SIZE; ++i)
						{
							if (buffer_[i] != 0)
							{
								sum += buffer_[i];
								++counter;
							}
						}
						average_ = sum / counter;
						clear_ = false;
					}
					else if (!clear_)
					{
						++fails_;
						if (fails_ > MAXIMAL_MEASURE_FAILS)
						{
							clear();
						}
					}
				}
		};
		__amplitude amplitude_[CONTROL_voltage_measure::CHANNELS]{};
		CONTROL_voltage_measure::__measure_result measure_results_[CONTROL_voltage_measure::CHANNELS]{};
		__L_states L_state_{__L_states::POWER_ON};
		__L_states L_state_previous_{__L_states::POWER_ON};
		ROBO_flag L_state_changed_;
		__L_states S_state_{__L_states::POWER_ON};
		__phase_shifts S_phase_shift_{__phase_shifts::UNKNOWN};
		__phase_shifts S_phase_shift_current_{__phase_shifts::UNKNOWN};
		int S_phase_shift_counter_{0};
		__S_connection S_connection_{__S_connection::UNKNOWN};
	public:
		inline ROBO_SIM800L& SIM800L()
		{
			return SIM800L_;
		}
		inline CONTROL_power_control& power_control()
		{
			return power_control_;
		}
		inline __L_states L_state()
		{
			return L_state_;
		}
		inline __L_states L_state_previous()
		{
			return L_state_previous_;
		}
		inline bool L_state_changed()
		{
			return L_state_changed_.is_set_reset();
		}
		inline __L_states S_state()
		{
			return S_state_;
		}
		inline __phase_shifts S_phase_shift()
		{
			return S_phase_shift_;
		}
		inline __S_connection S_connection()
		{
			return S_connection_;
		}
		int amplitude(const int channel);
		int voltage(const int channel);
		float_optional_t frequency(const int channel) const;
		void set_power_states();
		void set_measure_results();
		CONTROL(ROBO_AHT21& AHT21, ROBO_BMP280& BMP280, ROBO_SIM800L& SIM800L, CONTROL_settings& settings, CONTROL_power_control& power_control):
			HOME(AHT21, BMP280),
			SIM800L_(SIM800L),
			settings_(settings),
			power_control_(power_control)
		{}
};
