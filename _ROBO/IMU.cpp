#include "IMU.h"
#include "debug.h"

esp_err_t ROBO_IMU::initialize()
{
	_d_t = 1.0 / _output_rate;
	ESP_LOGI(__TAG, "Output rate: %0.3f", _output_rate);
	ESP_LOGI(__TAG, "SOR deviation g: %0.3f", _SOR_deviation_g);
	ESP_LOGI(__TAG, "SOR counts: %u", _SOR_counts);
	ESP_LOGI(__TAG, "K gyroscope: %0.3f", _K_gyroscope);
	return ESP_OK;
}

void ROBO_IMU::process()
{
	switch (_state)
	{
		case __states::SOR:
			{
				if (abs(_v_g - __SOR_g) <= _SOR_deviation_g)
				{
					_v_bias_DPS += _v_DPS;
					++_SOR_counter;
					if (_SOR_counts == _SOR_counter)
					{
						_v_K_g = _v_g.normalized();
						_v_bias_DPS /= float(_SOR_counts);
						ESP_LOGI(__TAG, "Bias DPS: %07.3f %07.3f %07.3f", _v_bias_DPS.x(), _v_bias_DPS.y(), _v_bias_DPS.z());
						_state = __states::running;
						break;
					}
				}
				else
				{
					_v_bias_DPS = {0.0, 0.0, 0.0};
					_SOR_counter = 0;
				}
				break;
			}
		case __states::running:
			{
				ROBO_math::vector v_dt_RPS = (_v_DPS - _v_bias_DPS) * ROBO_math::__degrees_to_radians * _d_t;
				const float tan_ax = std::tan(v_dt_RPS.x());
				const float tan_ay = std::tan(v_dt_RPS.y());
				const float z_d_R = 1.0 / sqrt(1.0 + tan_ax * tan_ax + tan_ay * tan_ay);
				ROBO_math::vector v_d_R{z_d_R * tan_ay, z_d_R * tan_ax, z_d_R};
				ROBO_math::vector e_z{0.0, 0.0, 1.0};
				float a_z_half = v_dt_RPS.z() / 2.0;
				ROBO_math::quaternion q_Rz(std::cos(a_z_half), e_z * std::sin(a_z_half));
				ROBO_math::vector v_Rz = ROBO_math::vector(q_Rz * _v_K_g * -q_Rz).normalized();
				const float a_xy_half = acos(e_z.scalar_product(v_d_R)) / 2.0;
				ROBO_math::quaternion q_Rxy(cos(a_xy_half), e_z.vector_product(v_d_R).normalized() * std::sin(a_xy_half));
				ROBO_math::vector v_Rxyz = ROBO_math::vector(q_Rxy * v_Rz * -q_Rxy).normalized();
				_v_K_g = (v_Rxyz * _K_gyroscope + _v_g.normalized() * _K_accelerometer).normalized();
				break;
			}
	}
}
