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
			running
		};
	private:
		static constexpr auto __TAG = "ROBO_IMU";
		static constexpr float __SOR_g = 1.0;
		static constexpr float __SOR_deviation_g = 0.030;
		static constexpr unsigned int __SOR_counts = 500;
		float _SOR_deviation_g = {__SOR_deviation_g};
		unsigned int _SOR_counts = {__SOR_counts};
		unsigned int _SOR_counter = {0};
		static constexpr float __K_gyroscope = 0.995;
		float _K_gyroscope = {__K_gyroscope};
		float _K_accelerometer = {1.0 - __K_gyroscope};
		float _output_rate = {1};
		__states _state = {__states::SOR};
		ROBO_math::vector _v_bias_DPS;
		float _d_t = {};
		ROBO_math::vector _v_DPS;
		ROBO_math::vector _v_g;
		ROBO_math::vector _v_K_g;
	public:
		inline void set_v_DPS(const ROBO_math::vector v_DPS)
		{
			_v_DPS = v_DPS;
		}
		inline const ROBO_math::vector& v_DPS()
		{
			return _v_DPS;
		}
		inline void set_v_g(const ROBO_math::vector v_g)
		{
			_v_g = v_g;
		}
		inline const ROBO_math::vector& v_g()
		{
			return _v_g;
		}
		inline const ROBO_math::vector& v_K_g()
		{
			return _v_K_g;
		}
		inline __states state() const
		{
			return _state;
		}
		esp_err_t initialize() override;
		void process() override;
		void set_output_rate(const float output_rate)
		{
			_output_rate = output_rate;
		}
		void set_SOR_deviation_g(const float SOR_deviation_g)
		{
			_SOR_deviation_g = SOR_deviation_g;
		}
		void set_SOR_counts(const float SOR_counts)
		{
			_SOR_counts = SOR_counts;
		}
		void set_K_gyroscope(const float K_gyroscope)
		{
			_K_gyroscope = K_gyroscope;
			_K_accelerometer = 1 - _K_gyroscope;
		}
};
