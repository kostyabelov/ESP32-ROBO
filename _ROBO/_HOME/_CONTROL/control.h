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
		enum class e_L_states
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
		enum class e_phase_shifts
		{
			UNKNOWN,
			VALUE_0,
			VALUE_120
		};
		enum class e_S_connection_states
		{
			UNKNOWN,
			LINE,
			GENERATOR
		};
	private:
		ROBO_SIM800L& m_SIM800L;
		CONTROL_settings& m_settings;
		CONTROL_power_control& m_power_control;
		struct __amplitude
		{
			private:
				static constexpr auto BUFFER_SIZE = 20;
				int m_buffer[BUFFER_SIZE]{};
				int m_current{0};
				int m_fails{0};
				int m_average{0};
				bool m_clear{true};
			public:
				int average() const
				{
					return m_average;
				}
				void clear()
				{
					m_average = 0;
					for (int i = 0; i < BUFFER_SIZE; ++i)
					{
						m_buffer[i] = 0;
					}
					m_current = 0;
					m_clear = true;
				}
				void set(const int amplitude)
				{
					if (amplitude > 0)
					{
						m_fails = 0;
						m_buffer[m_current++] = amplitude;
						if (BUFFER_SIZE == m_current)
						{
							m_current = 0;
						}
						int sum = 0;
						int counter = 0;
						for (int i = 0; i < BUFFER_SIZE; ++i)
						{
							if (m_buffer[i] != 0)
							{
								sum += m_buffer[i];
								++counter;
							}
						}
						m_average = sum / counter;
						m_clear = false;
					}
					else if (!m_clear)
					{
						++m_fails;
						if (m_fails > MAXIMAL_MEASURE_FAILS)
						{
							clear();
						}
					}
				}
		};
		__amplitude m_amplitude[CONTROL_voltage_measure::CHANNELS]{};
		CONTROL_voltage_measure::__measure_result m_measure_results[CONTROL_voltage_measure::CHANNELS]{};
		e_L_states m_L_state{e_L_states::POWER_ON};
		e_L_states m_L_state_previous{e_L_states::POWER_ON};
		ROBO_flag m_L_state_changed;
		e_L_states m_S_state{e_L_states::POWER_ON};
		e_phase_shifts m_S_phase_shift{e_phase_shifts::UNKNOWN};
		e_phase_shifts m_S_phase_shift_current{e_phase_shifts::UNKNOWN};
		int m_S_phase_shift_counter{0};
		e_S_connection_states m_S_connection{e_S_connection_states::UNKNOWN};
	public:
		inline ROBO_SIM800L& SIM800L()
		{
			return m_SIM800L;
		}
		inline CONTROL_power_control& power_control()
		{
			return m_power_control;
		}
		inline e_L_states L_state()
		{
			return m_L_state;
		}
		inline e_L_states L_state_previous()
		{
			return m_L_state_previous;
		}
		inline bool L_state_changed()
		{
			return m_L_state_changed.is_set_reset();
		}
		inline e_L_states S_state()
		{
			return m_S_state;
		}
		inline e_phase_shifts S_phase_shift()
		{
			return m_S_phase_shift;
		}
		inline e_S_connection_states S_connection()
		{
			return m_S_connection;
		}
		int amplitude(const int channel);
		int voltage(const int channel);
		float_optional_t frequency(const int channel) const;
		void set_power_states();
		void set_measure_results();
		CONTROL(ROBO_AHT21& AHT21, ROBO_BMP280& BMP280, ROBO_SIM800L& SIM800L, CONTROL_settings& settings, CONTROL_power_control& power_control):
			HOME(AHT21, BMP280),
			m_SIM800L(SIM800L),
			m_settings(settings),
			m_power_control(power_control)
		{}
};
