#include "control.h"
#include <cstdlib>
#include <cmath>

static_assert(CONTROL_voltage_measure::CHANNELS == CONTROL_settings::v_t::CHANNELS);

int CONTROL::amplitude(const int channel)
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		return _amplitude[channel].average();
	}
	return 0;
}

int CONTROL::voltage(const int channel)
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		const int calibration_amplitude = _settings.V_calibration(channel);
		return static_cast<float>(_amplitude[channel].average()) / static_cast<float>((calibration_amplitude != 0 ? calibration_amplitude : CONTROL_voltage_measure::CALIBRATION_DEFAULT_AMPLITUDE)) * static_cast<float>(CONTROL_voltage_measure::CALIBRATION_VOLTAGE);
	}
	return 0;
}

float_optional_t CONTROL::frequency(const int channel) const
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		const auto& result = _measure_results[channel];
		const float sample_freq_hz = ROBO_ADC::sample_freq_hz();
		if (result._valid && result._period > 0.0f && sample_freq_hz > 0.0f)
		{
			return sample_freq_hz / CONTROL_voltage_measure::CHANNELS / result._period;
		}
	}
	return {};
}

void CONTROL::set_power_states()
{
	static constexpr auto MAXIMAL_PHASE_DEVIATION = 20.0f;
	static constexpr auto MAXIMAL_PERIOD_DEVIATION = 0.02f;
	const auto get_phase_shift = [](const auto& A, const auto& B)
	{
		if (!A._valid || !B._valid || A._phase < 0 || B._phase < 0 || A._period <= 0.0f || B._period <= 0.0f)
		{
			return __phase_shifts::UNKNOWN;
		}

		const float period = (A._period + B._period) / 2.0f;
		if (std::abs(A._period - B._period) > period * MAXIMAL_PERIOD_DEVIATION)
		{
			return __phase_shifts::UNKNOWN;
		}
		const float samples = std::abs(A._phase - B._phase);
		float phase = std::fmod(samples, period) * 360.0f / period;
		if (phase > 180.0f)
		{
			phase = 360.0f - phase;
		}
		if (phase <= MAXIMAL_PHASE_DEVIATION)
		{
			return __phase_shifts::VALUE_0;
		}
		if (std::abs(phase - 120.0f) <= MAXIMAL_PHASE_DEVIATION)
		{
			return __phase_shifts::VALUE_120;
		}
		return __phase_shifts::UNKNOWN;
	};
	const bool L_A_up = amplitude(CONTROL::adc_channels_t::L1) != 0;
	const bool L_B_up = amplitude(CONTROL::adc_channels_t::L2) != 0;
	const bool L_C_up = amplitude(CONTROL::adc_channels_t::L3) != 0;
	const int L_up = static_cast<int>(L_A_up) + static_cast<int>(L_B_up) + static_cast<int>(L_C_up);
	__L_states L_state = __L_states::DOWN;
	switch (L_up)
	{
		case 1:
			{
				if (L_A_up)
				{
					L_state = __L_states::UP_1;
				}
				if (L_B_up)
				{
					L_state = __L_states::UP_2;
				}
				if (L_C_up)
				{
					L_state = __L_states::UP_3;
				}
				break;
			}
		case 2:
			{
				if (L_A_up && L_B_up)
				{
					L_state = __L_states::UP_1_2;
				}
				if (L_A_up && L_C_up)
				{
					L_state = __L_states::UP_1_3;
				}
				if (L_B_up && L_C_up)
				{
					L_state = __L_states::UP_2_3;
				}
				break;
			}
		case 3:
			{
				L_state = __L_states::UP_1_2_3;
				break;
			}
	}
	if (_L_state != L_state)
	{
		_L_state_previous = _L_state;
		_L_state = L_state;
		_L_state_changed.set();
	}
	const auto &S_A = _measure_results[CONTROL::adc_channels_t::S1];
	const auto &S_B = _measure_results[CONTROL::adc_channels_t::S2];
	const auto &S_C = _measure_results[CONTROL::adc_channels_t::S3];
	const bool S_A_up = amplitude(CONTROL::adc_channels_t::S1) != 0;
	const bool S_B_up = amplitude(CONTROL::adc_channels_t::S2) != 0;
	const bool S_C_up = amplitude(CONTROL::adc_channels_t::S3) != 0;
	const int S_up = static_cast<int>(S_A_up) + static_cast<int>(S_B_up) + static_cast<int>(S_C_up);
	__L_states S_state = __L_states::DOWN;
	__phase_shifts S_phase_shift = __phase_shifts::UNKNOWN;
	switch (S_up)
	{
		case 1:
			{
				if (S_A_up)
				{
					S_state = __L_states::UP_1;
				}
				if (S_B_up)
				{
					S_state = __L_states::UP_2;
				}
				if (S_C_up)
				{
					S_state = __L_states::UP_3;
				}
				break;
			}
		case 2:
			{
				if (S_A_up && S_B_up)
				{
					S_state = __L_states::UP_1_2;
					S_phase_shift = get_phase_shift(S_A, S_B);
				}
				if (S_A_up && S_C_up)
				{
					S_state = __L_states::UP_1_3;
					S_phase_shift = get_phase_shift(S_A, S_C);
				}
				if (S_B_up && S_C_up)
				{
					S_state = __L_states::UP_2_3;
					S_phase_shift = get_phase_shift(S_B, S_C);
				}
				break;
			}
		case 3:
			{
				S_state = __L_states::UP_1_2_3;
				const __phase_shifts phase_shift_AB = get_phase_shift(S_A, S_B);
				const __phase_shifts phase_shift_AC = get_phase_shift(S_A, S_C);
				const __phase_shifts phase_shift_BC = get_phase_shift(S_B, S_C);
				if (__phase_shifts::VALUE_0 == phase_shift_AB && __phase_shifts::VALUE_0 == phase_shift_AC && __phase_shifts::VALUE_0 == phase_shift_BC)
				{
					S_phase_shift = __phase_shifts::VALUE_0;
				}
				else if (__phase_shifts::VALUE_120 == phase_shift_AB && __phase_shifts::VALUE_120 == phase_shift_AC && __phase_shifts::VALUE_120 == phase_shift_BC)
				{
					S_phase_shift = __phase_shifts::VALUE_120;
				}
				break;
			}
	}
	bool S_changed = false;
	if (S_phase_shift == _S_phase_shift_current)
	{
		if (_S_phase_shift_counter)
		{
			if (0 == --_S_phase_shift_counter)
			{
				_S_phase_shift = S_phase_shift;
				S_changed = true;
			}
		}
	}
	else
	{
		_S_phase_shift_counter = PHASE_SHIFT_COUNTER;
		_S_phase_shift_current = S_phase_shift;
	}
	if (_S_state != S_state)
	{
		_S_state = S_state;
		if (__L_states::DOWN == _S_state || __L_states::UP_1_2_3 == _S_state)
		{
			_S_phase_shift = __phase_shifts::UNKNOWN;
			_S_phase_shift_current = __phase_shifts::UNKNOWN;
			_S_phase_shift_counter = 0;
		}
		S_changed = true;
	}
	if (S_changed)
	{
		switch (_S_state)
		{
			case __L_states::POWER_ON:
			case __L_states::DOWN:
				{
					_S_connection = __S_connection::UNKNOWN;
					break;
				}
			case __L_states::UP_1:
			case __L_states::UP_2:
			case __L_states::UP_3:
			case __L_states::UP_1_2:
			case __L_states::UP_1_3:
			case __L_states::UP_2_3:
				{
					_S_connection = __S_connection::LINE;
					break;
				}
			case __L_states::UP_1_2_3:
				{
					switch (_S_phase_shift)
					{
						case __phase_shifts::UNKNOWN:
							{
								_S_connection = __S_connection::UNKNOWN;
								break;
							}
						case __phase_shifts::VALUE_0:
							{
								_S_connection = __S_connection::GENERATOR;
								break;
							}
						case __phase_shifts::VALUE_120:
							{
								_S_connection = __S_connection::LINE;
								break;
							}
					}
					break;
				}
		}

	}
}

void CONTROL::set_measure_results()
{
	for (int channel = 0; channel < CONTROL_voltage_measure::CHANNELS; ++channel)
	{
		_measure_results[channel] = power_control().measure_result(channel);
		_amplitude[channel].set(_measure_results[channel]._valid ? _measure_results[channel]._amplitude : -1);
	}
	set_power_states();
}
