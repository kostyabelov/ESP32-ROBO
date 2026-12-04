#include "control.h"
#include <cstdlib>
#include <cmath>

static_assert(CONTROL_voltage_measure::CHANNELS == CONTROL_settings::V::CHANNELS);

int CONTROL::amplitude(const int channel)
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		return m_amplitude[channel].average();
	}
	return 0;
}

int CONTROL::voltage(const int channel)
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		const int calibration_amplitude = m_settings.V_calibration(channel);
		return static_cast<float>(m_amplitude[channel].average()) / static_cast<float>((calibration_amplitude != 0 ? calibration_amplitude : CONTROL_voltage_measure::CALIBRATION_DEFAULT_AMPLITUDE)) * static_cast<float>(CONTROL_voltage_measure::CALIBRATION_VOLTAGE);
	}
	return 0;
}

float_optional_t CONTROL::frequency(const int channel) const
{
	if (channel >= 0 && channel < CONTROL_voltage_measure::CHANNELS)
	{
		const auto& result = m_measure_results[channel];
		const float sample_freq_hz = ROBO_ADC::sample_freq_hz();
		if (result.m_valid && result.m_period > 0.0f && sample_freq_hz > 0.0f)
		{
			return sample_freq_hz / CONTROL_voltage_measure::CHANNELS / result.m_period;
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
		if (!A.m_valid || !B.m_valid || A.m_phase < 0 || B.m_phase < 0 || A.m_period <= 0.0f || B.m_period <= 0.0f)
		{
			return e_phase_shifts::UNKNOWN;
		}

		const float period = (A.m_period + B.m_period) / 2.0f;
		if (std::abs(A.m_period - B.m_period) > period * MAXIMAL_PERIOD_DEVIATION)
		{
			return e_phase_shifts::UNKNOWN;
		}
		const float samples = std::abs(A.m_phase - B.m_phase);
		float phase = std::fmod(samples, period) * 360.0f / period;
		if (phase > 180.0f)
		{
			phase = 360.0f - phase;
		}
		if (phase <= MAXIMAL_PHASE_DEVIATION)
		{
			return e_phase_shifts::VALUE_0;
		}
		if (std::abs(phase - 120.0f) <= MAXIMAL_PHASE_DEVIATION)
		{
			return e_phase_shifts::VALUE_120;
		}
		return e_phase_shifts::UNKNOWN;
	};
	const bool L_A_up = amplitude(CONTROL::ADC_CHANNELS::L1) != 0;
	const bool L_B_up = amplitude(CONTROL::ADC_CHANNELS::L2) != 0;
	const bool L_C_up = amplitude(CONTROL::ADC_CHANNELS::L3) != 0;
	const int L_up = static_cast<int>(L_A_up) + static_cast<int>(L_B_up) + static_cast<int>(L_C_up);
	e_L_states L_state = e_L_states::DOWN;
	switch (L_up)
	{
		case 1:
			{
				if (L_A_up)
				{
					L_state = e_L_states::UP_1;
				}
				if (L_B_up)
				{
					L_state = e_L_states::UP_2;
				}
				if (L_C_up)
				{
					L_state = e_L_states::UP_3;
				}
				break;
			}
		case 2:
			{
				if (L_A_up && L_B_up)
				{
					L_state = e_L_states::UP_1_2;
				}
				if (L_A_up && L_C_up)
				{
					L_state = e_L_states::UP_1_3;
				}
				if (L_B_up && L_C_up)
				{
					L_state = e_L_states::UP_2_3;
				}
				break;
			}
		case 3:
			{
				L_state = e_L_states::UP_1_2_3;
				break;
			}
	}
	if (m_L_state != L_state)
	{
		m_L_state_previous = m_L_state;
		m_L_state = L_state;
		m_L_state_changed.set();
	}
	const auto &S_A = m_measure_results[CONTROL::ADC_CHANNELS::S1];
	const auto &S_B = m_measure_results[CONTROL::ADC_CHANNELS::S2];
	const auto &S_C = m_measure_results[CONTROL::ADC_CHANNELS::S3];
	const bool S_A_up = amplitude(CONTROL::ADC_CHANNELS::S1) != 0;
	const bool S_B_up = amplitude(CONTROL::ADC_CHANNELS::S2) != 0;
	const bool S_C_up = amplitude(CONTROL::ADC_CHANNELS::S3) != 0;
	const int S_up = static_cast<int>(S_A_up) + static_cast<int>(S_B_up) + static_cast<int>(S_C_up);
	e_L_states S_state = e_L_states::DOWN;
	e_phase_shifts S_phase_shift = e_phase_shifts::UNKNOWN;
	switch (S_up)
	{
		case 1:
			{
				if (S_A_up)
				{
					S_state = e_L_states::UP_1;
				}
				if (S_B_up)
				{
					S_state = e_L_states::UP_2;
				}
				if (S_C_up)
				{
					S_state = e_L_states::UP_3;
				}
				break;
			}
		case 2:
			{
				if (S_A_up && S_B_up)
				{
					S_state = e_L_states::UP_1_2;
					S_phase_shift = get_phase_shift(S_A, S_B);
				}
				if (S_A_up && S_C_up)
				{
					S_state = e_L_states::UP_1_3;
					S_phase_shift = get_phase_shift(S_A, S_C);
				}
				if (S_B_up && S_C_up)
				{
					S_state = e_L_states::UP_2_3;
					S_phase_shift = get_phase_shift(S_B, S_C);
				}
				break;
			}
		case 3:
			{
				S_state = e_L_states::UP_1_2_3;
				const e_phase_shifts phase_shift_AB = get_phase_shift(S_A, S_B);
				const e_phase_shifts phase_shift_AC = get_phase_shift(S_A, S_C);
				const e_phase_shifts phase_shift_BC = get_phase_shift(S_B, S_C);
				if (e_phase_shifts::VALUE_0 == phase_shift_AB && e_phase_shifts::VALUE_0 == phase_shift_AC && e_phase_shifts::VALUE_0 == phase_shift_BC)
				{
					S_phase_shift = e_phase_shifts::VALUE_0;
				}
				else if (e_phase_shifts::VALUE_120 == phase_shift_AB && e_phase_shifts::VALUE_120 == phase_shift_AC && e_phase_shifts::VALUE_120 == phase_shift_BC)
				{
					S_phase_shift = e_phase_shifts::VALUE_120;
				}
				break;
			}
	}
	bool S_changed = false;
	if (S_phase_shift == m_S_phase_shift_current)
	{
		if (m_S_phase_shift_counter)
		{
			if (0 == --m_S_phase_shift_counter)
			{
				m_S_phase_shift = S_phase_shift;
				S_changed = true;
			}
		}
	}
	else
	{
		m_S_phase_shift_counter = PHASE_SHIFT_COUNTER;
		m_S_phase_shift_current = S_phase_shift;
	}
	if (m_S_state != S_state)
	{
		m_S_state = S_state;
		if (e_L_states::DOWN == m_S_state || e_L_states::UP_1_2_3 == m_S_state)
		{
			m_S_phase_shift = e_phase_shifts::UNKNOWN;
			m_S_phase_shift_current = e_phase_shifts::UNKNOWN;
			m_S_phase_shift_counter = 0;
		}
		S_changed = true;
	}
	if (S_changed)
	{
		switch (m_S_state)
		{
			case e_L_states::POWER_ON:
			case e_L_states::DOWN:
				{
					m_S_connection = e_S_connection_states::UNKNOWN;
					break;
				}
			case e_L_states::UP_1:
			case e_L_states::UP_2:
			case e_L_states::UP_3:
			case e_L_states::UP_1_2:
			case e_L_states::UP_1_3:
			case e_L_states::UP_2_3:
				{
					m_S_connection = e_S_connection_states::LINE;
					break;
				}
			case e_L_states::UP_1_2_3:
				{
					switch (m_S_phase_shift)
					{
						case e_phase_shifts::UNKNOWN:
							{
								m_S_connection = e_S_connection_states::UNKNOWN;
								break;
							}
						case e_phase_shifts::VALUE_0:
							{
								m_S_connection = e_S_connection_states::GENERATOR;
								break;
							}
						case e_phase_shifts::VALUE_120:
							{
								m_S_connection = e_S_connection_states::LINE;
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
		m_measure_results[channel] = power_control().measure_result(channel);
		m_amplitude[channel].set(m_measure_results[channel].m_valid ? m_measure_results[channel].m_amplitude : -1);
	}
	set_power_states();
}
