#include "IMU.h"
#include "debug.h"
#include <cmath>

esp_err_t ROBO_IMU::initialize()
{
	m_d_t = 1.0 / m_output_rate;
	ESP_LOGI(TAG, "Output rate: %0.3f", m_output_rate);
	ESP_LOGI(TAG, "SOR deviation g: %0.3f", m_SOR_deviation_g);
	ESP_LOGI(TAG, "SOR counts: %u", m_SOR_counts);
	ESP_LOGI(TAG, "K gyroscope: %0.3f", m_K_gyroscope);
	return ESP_OK;
}

void ROBO_IMU::process()
{
	switch (m_state)
	{
		case e_states::SOR:
			{
				if ((m_v_g - SOR_G).norm() <= m_SOR_deviation_g)
				{
					m_v_bias_DPS += m_v_DPS;
					++m_SOR_counter;
					if (m_SOR_counts == m_SOR_counter)
					{
						m_v_K_g = m_v_g.normalized();
						m_v_bias_DPS /= float(m_SOR_counts);
						ESP_LOGI(TAG, "Bias DPS: %07.3f %07.3f %07.3f", m_v_bias_DPS.x(), m_v_bias_DPS.y(), m_v_bias_DPS.z());
						m_state = e_states::RUNNING;
						break;
					}
				}
				else
				{
					m_v_bias_DPS = {0.0, 0.0, 0.0};
					m_SOR_counter = 0;
				}
				break;
			}
		case e_states::RUNNING:
			{
				ROBO_math::vector v_dt_RPS = (m_v_DPS - m_v_bias_DPS) * ROBO_math::DEGREES_TO_RADIANS * m_d_t;
				const float tan_ax = std::tan(v_dt_RPS.x());
				const float tan_ay = std::tan(v_dt_RPS.y());
				const float z_d_R = 1.0f / std::sqrt(1.0f + tan_ax * tan_ax + tan_ay * tan_ay);
				// ROBO_math::vector v_d_R{z_d_R * tan_ay, z_d_R * tan_ax, z_d_R};
				ROBO_math::vector e_z{0.0, 0.0, 1.0};
				float a_z_half = v_dt_RPS.z() / 2.0;
				ROBO_math::quaternion q_Rz(std::cos(a_z_half), e_z * std::sin(a_z_half));
				ROBO_math::vector v_Rz = ROBO_math::vector(q_Rz * m_v_K_g * q_Rz.conjugated()).normalized();

				// const float a_xy_half = std::acos(std::clamp(e_z.scalar_product(v_d_R), -1.0f, 1.0f)) / 2.0f;
				// ROBO_math::quaternion q_Rxy(cos(a_xy_half), e_z.vector_product(v_d_R).normalized() * std::sin(a_xy_half));
				const float q_xy_norm = std::sqrt(2.0f * (1.0f + z_d_R));
				const ROBO_math::quaternion q_Rxy((1.0f + z_d_R) / q_xy_norm, ROBO_math::vector{-z_d_R * tan_ax, z_d_R * tan_ay, 0.0f} / q_xy_norm);

				ROBO_math::vector v_Rxyz = ROBO_math::vector(q_Rxy * v_Rz * q_Rxy.conjugated()).normalized();
				const auto v_K_g = (v_Rxyz * m_K_gyroscope + m_v_g.normalized() * m_K_accelerometer).normalized();
				if (!v_K_g.is_null() && std::isfinite(v_K_g.x()) && std::isfinite(v_K_g.y()) && std::isfinite(v_K_g.z()))
				{
					m_v_K_g = v_K_g;
				}
				break;
			}
	}
}
