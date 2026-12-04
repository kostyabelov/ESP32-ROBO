#include "control.h"
#include <cstdlib>
#include <cmath>

static_assert(CONTROL_voltage_measure::CHANNELS == CONTROL_settings::V::CHANNELS);

int CONTROL::amplitude(const int channel)
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		return amplitude_[channel].average();
	}
	return 0;
}

int CONTROL::voltage(const int channel)
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		const int calibration_amplitude = settings_.V_calibration(channel);
		return static_cast<float>(amplitude_[channel].average()) / static_cast<float>((calibration_amplitude != 0 ? calibration_amplitude : CONTROL_voltage_measure::CALIBRATION_DEFAULT_AMPLITUDE)) * static_cast<float>(CONTROL_voltage_measure::CALIBRATION_VOLTAGE);
	}
	return 0;
}

float_optional_t CONTROL::frequency(const int channel) const
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		const auto& result = measure_results_[channel];
		const float sample_freq_hz = ROBO_ADC::sample_freq_hz();
		if (result.valid_ && result.period_ > 0.0f && sample_freq_hz > 0.0f)
		{
			return sample_freq_hz / CONTROL_voltage_measure::CHANNELS / result.period_;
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
		if (!A.valid_ || !B.valid_ || A.phase_ < 0 || B.phase_ < 0 || A.period_ <= 0.0f || B.period_ <= 0.0f)
		{
			return __phase_shifts::UNKNOWN;
		}

		const float period = (A.period_ + B.period_) / 2.0f;
		if (std::abs(A.period_ - B.period_) > period * MAXIMAL_PERIOD_DEVIATION)
		{
			return __phase_shifts::UNKNOWN;
		}
		const float samples = std::abs(A.phase_ - B.phase_);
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
	const bool L_A_up = amplitude(CONTROL::ADC_CHANNELS::L1) != 0;
	const bool L_B_up = amplitude(CONTROL::ADC_CHANNELS::L2) != 0;
	const bool L_C_up = amplitude(CONTROL::ADC_CHANNELS::L3) != 0;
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
	if (L_state_ != L_state)
	{
		L_state_previous_ = L_state_;
		L_state_ = L_state;
		L_state_changed_.set();
	}
	const auto &S_A = measure_results_[CONTROL::ADC_CHANNELS::S1];
	const auto &S_B = measure_results_[CONTROL::ADC_CHANNELS::S2];
	const auto &S_C = measure_results_[CONTROL::ADC_CHANNELS::S3];
	const bool S_A_up = amplitude(CONTROL::ADC_CHANNELS::S1) != 0;
	const bool S_B_up = amplitude(CONTROL::ADC_CHANNELS::S2) != 0;
	const bool S_C_up = amplitude(CONTROL::ADC_CHANNELS::S3) != 0;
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
	if (S_phase_shift == S_phase_shift_current_)
	{
		if (S_phase_shift_counter_)
		{
			if (0 == --S_phase_shift_counter_)
			{
				S_phase_shift_ = S_phase_shift;
				S_changed = true;
			}
		}
	}
	else
	{
		S_phase_shift_counter_ = PHASE_SHIFT_COUNTER;
		S_phase_shift_current_ = S_phase_shift;
	}
	if (S_state_ != S_state)
	{
		S_state_ = S_state;
		if (__L_states::DOWN == S_state_ || __L_states::UP_1_2_3 == S_state_)
		{
			S_phase_shift_ = __phase_shifts::UNKNOWN;
			S_phase_shift_current_ = __phase_shifts::UNKNOWN;
			S_phase_shift_counter_ = 0;
		}
		S_changed = true;
	}
	if (S_changed)
	{
		switch (S_state_)
		{
			case __L_states::POWER_ON:
			case __L_states::DOWN:
				{
					S_connection_ = __S_connection::UNKNOWN;
					break;
				}
			case __L_states::UP_1:
			case __L_states::UP_2:
			case __L_states::UP_3:
			case __L_states::UP_1_2:
			case __L_states::UP_1_3:
			case __L_states::UP_2_3:
				{
					S_connection_ = __S_connection::LINE;
					break;
				}
			case __L_states::UP_1_2_3:
				{
					switch (S_phase_shift_)
					{
						case __phase_shifts::UNKNOWN:
							{
								S_connection_ = __S_connection::UNKNOWN;
								break;
							}
						case __phase_shifts::VALUE_0:
							{
								S_connection_ = __S_connection::GENERATOR;
								break;
							}
						case __phase_shifts::VALUE_120:
							{
								S_connection_ = __S_connection::LINE;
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
		measure_results_[channel] = power_control().measure_result(channel);
		amplitude_[channel].set(measure_results_[channel].valid_ ? measure_results_[channel].amplitude_ : -1);
	}
	set_power_states();
}
