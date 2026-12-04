#include "IMU.h"
#include "debug.h"

esp_err_t ROBO_IMU::initialize()
{
	d_t_ = 1.0 / output_rate_;
	ESP_LOGI(TAG, "Output rate: %0.3f", output_rate_);
	ESP_LOGI(TAG, "SOR deviation g: %0.3f", SOR_deviation_g_);
	ESP_LOGI(TAG, "SOR counts: %u", SOR_counts_);
	ESP_LOGI(TAG, "K gyroscope: %0.3f", K_gyroscope_);
	return ESP_OK;
}

void ROBO_IMU::process()
{
	switch (state_)
	{
		case __states::SOR:
			{
				if (abs(v_g_ - SOR_G) <= SOR_deviation_g_)
				{
					v_bias_DPS_ += v_DPS_;
					++SOR_counter_;
					if (SOR_counts_ == SOR_counter_)
					{
						v_K_g_ = v_g_.normalized();
						v_bias_DPS_ /= float(SOR_counts_);
						ESP_LOGI(TAG, "Bias DPS: %07.3f %07.3f %07.3f", v_bias_DPS_.x(), v_bias_DPS_.y(), v_bias_DPS_.z());
						state_ = __states::RUNNING;
						break;
					}
				}
				else
				{
					v_bias_DPS_ = {0.0, 0.0, 0.0};
					SOR_counter_ = 0;
				}
				break;
			}
		case __states::RUNNING:
			{
				ROBO_math::vector v_dt_RPS = (v_DPS_ - v_bias_DPS_) * ROBO_math::DEGREES_TO_RADIANS * d_t_;
				const float tan_ax = std::tan(v_dt_RPS.x());
				const float tan_ay = std::tan(v_dt_RPS.y());
				const float z_d_R = 1.0 / sqrt(1.0 + tan_ax * tan_ax + tan_ay * tan_ay);
				ROBO_math::vector v_d_R{z_d_R * tan_ay, z_d_R * tan_ax, z_d_R};
				ROBO_math::vector e_z{0.0, 0.0, 1.0};
				float a_z_half = v_dt_RPS.z() / 2.0;
				ROBO_math::quaternion q_Rz(std::cos(a_z_half), e_z * std::sin(a_z_half));
				ROBO_math::vector v_Rz = ROBO_math::vector(q_Rz * v_K_g_ * -q_Rz).normalized();
				const float a_xy_half = acos(e_z.scalar_product(v_d_R)) / 2.0;
				ROBO_math::quaternion q_Rxy(cos(a_xy_half), e_z.vector_product(v_d_R).normalized() * std::sin(a_xy_half));
				ROBO_math::vector v_Rxyz = ROBO_math::vector(q_Rxy * v_Rz * -q_Rxy).normalized();
				v_K_g_ = (v_Rxyz * K_gyroscope_ + v_g_.normalized() * K_accelerometer_).normalized();
				break;
			}
	}
}
