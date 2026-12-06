#pragma once

#include "common.h"
#include "base.h"
#include "math.h"
#include "ICM20948.h"

class ROBO_IMU: public ROBO_base
{
	public:
		enum class e_states
		{
			SOR,
			RUNNING
		};
	private:
		static constexpr auto TAG{"ROBO_IMU"};
		static constexpr float SOR_G{1.0f};
		static constexpr float SOR_DEVIATION_G{0.030f};
		static constexpr unsigned int SOR_COUNTS{500};
		float m_SOR_deviation_g{SOR_DEVIATION_G};
		unsigned int m_SOR_counts{SOR_COUNTS};
		unsigned int m_SOR_counter{0};
		static constexpr float K_GYROSCOPE{0.995f};
		float m_K_gyroscope{K_GYROSCOPE};
		float m_K_accelerometer{1.0f - K_GYROSCOPE};
		float m_output_rate{1};
		e_states m_state{e_states::SOR};
		ROBO_math::vector m_v_bias_DPS;
		float m_d_t{};
		ROBO_math::vector m_v_DPS;
		ROBO_math::vector m_v_g;
		ROBO_math::vector m_v_K_g;
	public:
		inline void set_v_DPS(const ROBO_math::vector v_DPS)
		{
			m_v_DPS = v_DPS;
		}
		inline const ROBO_math::vector& v_DPS()
		{
			return m_v_DPS;
		}
		inline void set_v_g(const ROBO_math::vector v_g)
		{
			m_v_g = v_g;
		}
		inline const ROBO_math::vector& v_g()
		{
			return m_v_g;
		}
		inline const ROBO_math::vector& v_K_g()
		{
			return m_v_K_g;
		}
		inline e_states state() const
		{
			return m_state;
		}
		esp_err_t initialize() override;
		void process() override;
		void set_output_rate(const float output_rate)
		{
			m_output_rate = output_rate;
		}
		void set_SOR_deviation_g(const float SOR_deviation_g)
		{
			m_SOR_deviation_g = SOR_deviation_g;
		}
		void set_SOR_counts(const unsigned int SOR_counts)
		{
			m_SOR_counts = SOR_counts;
		}
		void set_K_gyroscope(const float K_gyroscope)
		{
			m_K_gyroscope = K_gyroscope;
			m_K_accelerometer = 1 - m_K_gyroscope;
		}
};
