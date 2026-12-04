#pragma once

#include "common.h"
#include "base.h"
#include "math.h"
#include "ICM20948.h"

class ROBO_IMU: public ROBO_base
{
	public:
		enum class __states
		{
			SOR,
			RUNNING
		};
	private:
		static constexpr auto TAG = "ROBO_IMU";
		static constexpr float SOR_G = 1.0;
		static constexpr float SOR_DEVIATION_G = 0.030;
		static constexpr unsigned int SOR_COUNTS = 500;
		float SOR_deviation_g_{SOR_DEVIATION_G};
		unsigned int SOR_counts_{SOR_COUNTS};
		unsigned int SOR_counter_{0};
		static constexpr float K_GYROSCOPE = 0.995;
		float K_gyroscope_{K_GYROSCOPE};
		float K_accelerometer_{1.0 - K_GYROSCOPE};
		float output_rate_{1};
		__states state_{__states::SOR};
		ROBO_math::vector v_bias_DPS_;
		float d_t_{};
		ROBO_math::vector v_DPS_;
		ROBO_math::vector v_g_;
		ROBO_math::vector v_K_g_;
	public:
		inline void set_v_DPS(const ROBO_math::vector v_DPS)
		{
			v_DPS_ = v_DPS;
		}
		inline const ROBO_math::vector& v_DPS()
		{
			return v_DPS_;
		}
		inline void set_v_g(const ROBO_math::vector v_g)
		{
			v_g_ = v_g;
		}
		inline const ROBO_math::vector& v_g()
		{
			return v_g_;
		}
		inline const ROBO_math::vector& v_K_g()
		{
			return v_K_g_;
		}
		inline __states state() const
		{
			return state_;
		}
		esp_err_t initialize() override;
		void process() override;
		void set_output_rate(const float output_rate)
		{
			output_rate_ = output_rate;
		}
		void set_SOR_deviation_g(const float SOR_deviation_g)
		{
			SOR_deviation_g_ = SOR_deviation_g;
		}
		void set_SOR_counts(const float SOR_counts)
		{
			SOR_counts_ = SOR_counts;
		}
		void set_K_gyroscope(const float K_gyroscope)
		{
			K_gyroscope_ = K_gyroscope;
			K_accelerometer_ = 1 - K_gyroscope_;
		}
};
