#pragma once

#include "_ROBO/NVS_storage.h"
#include "_ROBO/settings.h"

class COPTER_settings: public ROBO_settings
{
	private:
		struct ICM20948
		{
			static constexpr const uint8_t MINIMAL_GYRO_FS{0};
			static constexpr const uint8_t MAXIMAL_GYRO_FS{3};
			static constexpr const uint8_t MINIMAL_GYRO_DLPFCFG{0};
			static constexpr const uint8_t MAXIMAL_GYRO_DLPFCFG{7};
			static constexpr const auto MINIMAL_SMPLRT_DIV{0};
			static constexpr const auto MAXIMAL_SMPLRT_DIV{255};
			static constexpr const uint8_t MINIMAL_ACCEL_FS{0};
			static constexpr const uint8_t MAXIMAL_ACCEL_FS{3};
			static constexpr const uint8_t MINIMAL_ACCEL_DLPFCFG{0};
			static constexpr const uint8_t MAXIMAL_ACCEL_DLPFCFG{7};
		};
		struct IMU
		{
			static constexpr float SCALE{1000.0f};
			static constexpr const auto DEFAULT_SOR_DEVIATION_G{30};
			static constexpr const auto MAXIMAL_SOR_DEVIATION_G{1000};
			static constexpr const auto DEFAULT_SOR_COUNTS{500};
			static constexpr const auto MAXIMAL_SOR_COUNTS{1000};
			static constexpr const auto DEFAULT_K_GYROSCOPE{995};
			static constexpr const auto MAXIMAL_K_GYROSCOPE{1000};
		};
		struct CALMAG
		{
			static constexpr const auto DEFAULT_DEGREES_1{5};
			static constexpr const auto DEFAULT_DEGREES_2{10};
			static constexpr const auto MAXIMAL_DEGREES{45};
			static constexpr const auto DEFAULT_VECTORS{1000};
			static constexpr const uint16_t MINIMAL_VECTORS{100};
			static constexpr const uint16_t MAXIMAL_VECTORS{10000};
			static constexpr const auto DEFAULT_GAIN{1.0};
		};
		struct
		{
			uint8_t m_ICM20948_SMPLRT_DIV;
			bool m_ICM20948_FCHOICE;
			uint8_t m_ICM20948_GYRO_FS;
			uint8_t m_ICM20948_GYRO_DLPFCFG;
			uint8_t m_ICM20948_ACCEL_FS;
			uint8_t m_ICM20948_ACCEL_DLPFCFG;
			uint16_t m_IMU_SOR_deviation_g;
			uint16_t m_IMU_SOR_counts;
			uint16_t m_IMU_K_gyroscope;
			uint8_t m_calmag_degrees_1;
			uint8_t m_calmag_degrees_2;
			uint16_t m_calmag_vectors;
			float m_calmag_offset_x;
			float m_calmag_offset_y;
			float m_calmag_offset_z;
			float m_calmag_gain_x;
			float m_calmag_gain_y;
			float m_calmag_gain_z;
		} m_data{};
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
		void correct_calmag_offset_x();
		void correct_calmag_offset_y();
		void correct_calmag_offset_z();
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
			add_data_item({sizeof(m_data), reinterpret_cast<uint8_t*>(&m_data)});
		}
};
