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
				const ROBO_math::vector v_R{-v_dt_RPS.x(), v_dt_RPS.y(), v_dt_RPS.z()};
				const float s = v_R.scalar_product(v_R);
				float w;
				float k;
				if (s <= 0.03f)
				{
					// Taylor expansion for small rotation angles
					w = 1.0f + s * (-1.0f / 8.0f + s / 384.0f);
					k = 0.5f + s * (-1.0f / 48.0f + s / 3840.0f);
				}
				else
				{
					const float a = std::sqrt(s);
					w = std::cos(a * 0.5f);
					k = std::sin(a * 0.5f) / a;
				}
				const ROBO_math::quaternion q_R(w, v_R * k);
				const auto v_Rxyz = ROBO_math::vector(q_R * m_v_K_g * q_R.conjugated()).normalized();
				const auto v_K_g = (v_Rxyz * m_K_gyroscope + m_v_g.normalized() * m_K_accelerometer).normalized();
				if (!v_K_g.is_null() && std::isfinite(v_K_g.x()) && std::isfinite(v_K_g.y()) && std::isfinite(v_K_g.z()))
				{
					m_v_K_g = v_K_g;
				}
				break;
			}
	}
}
