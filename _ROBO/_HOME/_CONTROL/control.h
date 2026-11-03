#pragma once

#include "_ROBO/SIM800L.h"
#include "_ROBO/_HOME/home.h"
#include "_ROBO/_HOME/_CONTROL/power_control.h"

class CONTROL: public HOME
{
	public:
		// TODO (possibly)
		static constexpr auto __maximal_measure_fails = 3;
		static constexpr auto __phase_shift_counter = 5;
		struct __ADC_channels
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
			power_on,
			up_1,
			up_2,
			up_3,
			up_1_2,
			up_1_3,
			up_2_3,
			up_1_2_3,
			down
		};
		enum class __phase_shifts
		{
			unknown,
			_0,
			_120
		};
		enum class __S_connection
		{
			unknown,
			line,
			generator
		};
	private:
		ROBO_SIM800L& _SIM800L;
		CONTROL_settings& _settings;
		CONTROL_power_control& _power_control;
		struct __amplitude
		{
			private:
				static constexpr auto __buffer_size = 20;
				int _buffer[__buffer_size] = {};
				int _current = {0};
				int _fails = {0};
				int _average = {0};
				bool _clear = {true};
			public:
				int average() const
				{
					return _average;
				}
				void clear()
				{
					_average = 0;
					for (int i = 0; i < __buffer_size; ++i)
					{
						_buffer[i] = 0;
					}
					_current = 0;
					_clear = true;
				}
				void set(const int amplitude)
				{
					if (amplitude > 0)
					{
						_fails = 0;
						_buffer[_current++] = amplitude;
						if (__buffer_size == _current)
						{
							_current = 0;
						}
						int sum = 0;
						int counter = 0;
						for (int i = 0; i < __buffer_size; ++i)
						{
							if (_buffer[i] != 0)
							{
								sum += _buffer[i];
								++counter;
							}
						}
						_average = sum / counter;
						_clear = false;
					}
					else
					{
						++_fails;
						if (_fails > __maximal_measure_fails)
						{
							if (!_clear)
							{
								clear();
							}
						}
					}
				}
		};
		__amplitude _amplitude[CONTROL_voltage_measure::__channels] = {};
		CONTROL_voltage_measure::__measure_result _measure_results[CONTROL_voltage_measure::__channels] = {};
		__L_states _L_state = {__L_states::power_on};
		__L_states _L_state_previous = {__L_states::power_on};
		ROBO_flag _L_state_changed;
		__L_states _S_state = {__L_states::power_on};
		__phase_shifts _S_phase_shift = {__phase_shifts::unknown};
		__phase_shifts _S_phase_shift_current = {__phase_shifts::unknown};
		int _S_phase_shift_counter = {0};
		__S_connection _S_connection = {__S_connection::unknown};
	public:
		inline ROBO_SIM800L& SIM800L()
		{
			return _SIM800L;
		}
		inline CONTROL_power_control& power_control()
		{
			return _power_control;
		}
		inline __L_states L_state()
		{
			return _L_state;
		}
		inline __L_states L_state_previous()
		{
			return _L_state_previous;
		}
		inline bool L_state_changed()
		{
			return _L_state_changed.is_set_reset();
		}
		inline __L_states S_state()
		{
			return _S_state;
		}
		inline __phase_shifts S_phase_shift()
		{
			return _S_phase_shift;
		}
		inline __S_connection S_connection()
		{
			return _S_connection;
		}
		int amplitude(const int channel);
		int voltage(const int channel);
		void set_power_states();
		void set_measure_results();
		CONTROL(ROBO_AHT21& AHT21, ROBO_BMP280& BMP280, ROBO_SIM800L& SIM800L, CONTROL_settings& settings, CONTROL_power_control& power_control):
			HOME(AHT21, BMP280),
			_SIM800L(SIM800L),
			_settings(settings),
			_power_control(power_control)
		{}
};
