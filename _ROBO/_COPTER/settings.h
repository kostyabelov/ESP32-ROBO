#pragma once

#include "_ROBO/NVS_storage.h"
#include "_ROBO/settings.h"

class COPTER_settings: public ROBO_settings
{
	private:
		struct __ICM20948
		{
			static constexpr const auto minimal_GYRO_FS = 0;
			static constexpr const auto maximal_GYRO_FS = 3;
			static constexpr const auto minimal_GYRO_DLPFCFG = 0;
			static constexpr const auto maximal_GYRO_DLPFCFG = 7;
			static constexpr const auto minimal_SMPLRT_DIV = 0;
			static constexpr const auto maximal_SMPLRT_DIV = 255;
			static constexpr const auto minimal_ACCEL_FS = 0;
			static constexpr const auto maximal_ACCEL_FS = 3;
			static constexpr const auto minimal_ACCEL_DLPFCFG = 0;
			static constexpr const auto maximal_ACCEL_DLPFCFG = 7;
		};
		struct __IMU
		{
			static constexpr const auto default_SOR_deviation_g = 30;
			static constexpr const auto maximal_SOR_deviation_g = 1000;
			static constexpr const auto default_SOR_counts = 500;
			static constexpr const auto maximal_SOR_counts = 1000;
			static constexpr const auto default_K_gyroscope = 995;
			static constexpr const auto maximal_K_gyroscope = 1000;
		};
		struct __calmag
		{
			static constexpr const auto default_degrees_1 = 5;
			static constexpr const auto default_degrees_2 = 10;
			static constexpr const auto maximal_degrees = 45;
			static constexpr const auto default_vectors = 1000;
			static constexpr const auto minimal_vectors = 100;
			static constexpr const auto maximal_vectors = 10000;
			static constexpr const auto default_gain = 1.0;
		};
		struct __data_3
		{
			uint8_t _ICM20948_SMPLRT_DIV;
			bool _ICM20948_FCHOICE;
			uint8_t _ICM20948_GYRO_FS;
			uint8_t _ICM20948_GYRO_DLPFCFG;
			uint8_t _ICM20948_ACCEL_FS;
			uint8_t _ICM20948_ACCEL_DLPFCFG;
			uint16_t _IMU_SOR_deviation_g;
			uint16_t _IMU_SOR_counts;
			uint16_t _IMU_K_gyroscope;
			uint8_t _calmag_degrees_1;
			uint8_t _calmag_degrees_2;
			uint16_t _calmag_vectors;
			float _calmag_offset_x;
			float _calmag_offset_y;
			float _calmag_offset_z;
			float _calmag_gain_x;
			float _calmag_gain_y;
			float _calmag_gain_z;
		} _data_3;
		void correct_ICM20948_SMPLRT_DIV();
		void correct_ICM20948_GYRO_FS();
		void correct_ICM20948_GYRO_DLPFCFG();
		void correct_ICM20948_ACCEL_FS();
		void correct_ICM20948_ACCEL_DLPFCFG();
		void correct_IMU_SOR_deviation_g();
		void correct_IMU_SOR_counts();
		void correct_IMU_K_gyroscope();
		void correct_calmag_degrees_1();
		void correct_calmag_degrees_2();
		void correct_calmag_vectors();
		void correct_calmag_gain_x();
		void correct_calmag_gain_y();
		void correct_calmag_gain_z();
	public:
		uint8_t ICM20948_SMPLRT_DIV() const;
		void set_ICM20948_SMPLRT_DIV(const uint8_t ICM20948_SMPLRT_DIV);
		bool ICM20948_FCHOICE() const;
		void set_ICM20948_FCHOICE(const bool ICM20948_FCHOICE);
		uint8_t ICM20948_GYRO_FS() const;
		void set_ICM20948_GYRO_FS(const uint8_t ICM20948_GYRO_FS);
		uint8_t ICM20948_GYRO_DLPFCFG() const;
		void set_ICM20948_GYRO_DLPFCFG(const uint8_t ICM20948_GYRO_DLPFCFG);
		uint8_t ICM20948_ACCEL_FS() const;
		void set_ICM20948_ACCEL_FS(const uint8_t ICM20948_ACCEL_FS);
		uint8_t ICM20948_ACCEL_DLPFCFG() const;
		void set_ICM20948_ACCEL_DLPFCFG(const uint8_t ICM20948_ACCEL_DLPFCFG);
		uint16_t IMU_SOR_deviation_g() const;
		float IMU_SOR_deviation_g_float() const;
		void set_IMU_SOR_deviation_g(const uint16_t IMU_SOR_deviation_g);
		uint16_t IMU_SOR_counts() const;
		void set_IMU_SOR_counts(const uint16_t IMU_SOR_counts);
		uint16_t IMU_K_gyroscope() const;
		float IMU_K_gyroscope_float() const;
		void set_IMU_K_gyroscope(const uint16_t IMU_K_gyroscope);
		uint8_t calmag_degrees_1() const;
		void set_calmag_degrees_1(const uint8_t calmag_degrees_1);
		uint8_t calmag_degrees_2() const;
		void set_calmag_degrees_2(const uint8_t calmag_degrees_2);
		uint16_t calmag_vectors() const;
		void set_calmag_vectors(const uint16_t calmag_vectors);
		float calmag_offset_x() const;
		void set_calmag_offset_x(const float calmag_offset_x);
		float calmag_offset_y() const;
		void set_calmag_offset_y(const float calmag_offset_y);
		float calmag_offset_z() const;
		void set_calmag_offset_z(const float calmag_offset_z);
		float calmag_gain_x() const;
		void set_calmag_gain_x(const float calmag_gain_x);
		float calmag_gain_y() const;
		void set_calmag_gain_y(const float calmag_gain_y);
		float calmag_gain_z() const;
		void set_calmag_gain_z(const float calmag_gain_z);
	private:
		void correct_data() override;
	public:
		COPTER_settings(ROBO_NVS_storage& NVS_storage):
			ROBO_settings(NVS_storage)
		{
			add_data_item({sizeof(_data_3), reinterpret_cast<uint8_t*>(&_data_3)});
		}
};
