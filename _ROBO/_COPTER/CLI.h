#pragma once

#include "_ROBO/CLI.h"
#include "_ROBO/_COPTER/settings.h"
#include "globals.h"

class COPTER_CLI: public ROBO_CLI
{
	public:
		struct __commands
		{
			static ROBO_flag calmag;
		};
	private:
		static constexpr auto __TAG = "COPTER_CLI";
		struct __COPTER
		{
			struct commands
			{
				static constexpr auto calmag = "CALMAG";
			};
			struct variables
			{
				static constexpr auto ICM20948_FCHOICE = "ICM20948FCHOICE";
				static constexpr auto ICM20948_SMPLRT_DIV = "ICM20948SMPLRTDIV";
				static constexpr auto ICM20948_GYRO_FS = "ICM20948GYROFS";
				static constexpr auto ICM20948_GYRO_DLPFCFG = "ICM20948GYRODLPFCFG";
				static constexpr auto ICM20948_ACCEL_FS = "ICM20948ACCELFS";
				static constexpr auto ICM20948_ACCEL_DLPFCFG = "ICM20948ACCELDLPFCFG";
				static constexpr auto IMU_SOR_deviation_g = "IMUSORDEVIATIONG";
				static constexpr auto IMU_SOR_counts = "IMUSORCOUNTS";
				static constexpr auto IMU_K_gyroscope = "IMUKGYROSCOPE";
				static constexpr auto calmag_degrees_1 = "CALMAGDEGREES1";
				static constexpr auto calmag_degrees_2 = "CALMAGDEGREES2";
				static constexpr auto calmag_vectors = "CALMAGVECTORS";
			};
			struct titles
			{
				struct NVRAM
				{
					static constexpr auto ICM20948_FCHOICE = "ICM20948 FCHOICE";
					static constexpr auto ICM20948_SMPLRT_DIV = "ICM20948 SMPLRT_DIV";
					static constexpr auto ICM20948_GYRO_FS = "ICM20948 GYRO_FS";
					static constexpr auto ICM20948_GYRO_DLPFCFG = "ICM20948 GYRO_DLPF_CFG";
					static constexpr auto ICM20948_ACCEL_FS = "ICM20948 ACCEL_FS";
					static constexpr auto ICM20948_ACCEL_DLPFCFG = "ICM20948 ACCEL_DLPF_CFG";
					static constexpr auto IMU_SOR_deviation_g = "IMU SOR deviation g (*1000)";
					static constexpr auto IMU_SOR_counts = "IMU SOR counts";
					static constexpr auto IMU_K_gyroscope = "IMU K gyroscope (*1000)";
					static constexpr auto calmag_degrees_1 = "calmag degrees 1";
					static constexpr auto calmag_degrees_2 = "calmag degrees 2";
					static constexpr auto calmag_vectors = "calmag vectors";
					static constexpr auto calmag_offset_x = "calmag offset X";
					static constexpr auto calmag_offset_y = "calmag offset Y";
					static constexpr auto calmag_offset_z = "calmag offset Z";
					static constexpr auto calmag_gain_x = "calmag gain X";
					static constexpr auto calmag_gain_y = "calmag gain Y";
					static constexpr auto calmag_gain_z = "calmag gain Z";
				};
			};
		};
		COPTER_settings& _settings;
		void sh_NVRAM() override;
		void sh_sections_override() override;
		bool sh_section(const std::string& name) override;
		bool set_parameter(const std::string& name, const std::string& value) override;
		bool handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2) override;
		void welcome_2() override;
		void set_ICM20948_FCHOICE(const std::string& value);
		void set_ICM20948_SMPLRT_DIV(const std::string& value);
		void set_ICM20948_GYRO_FS(const std::string& value);
		void set_ICM20948_GYRO_DLPFCFG(const std::string& value);
		void set_ICM20948_ACCEL_FS(const std::string& value);
		void set_ICM20948_ACCEL_DLPFCFG(const std::string& value);
		void set_IMU_SOR_deviation_g(const std::string& value);
		void set_IMU_SOR_counts(const std::string& value);
		void set_IMU_K_gyroscope(const std::string& value);
		void set_calmag_degrees_1(const std::string& value);
		void set_calmag_degrees_2(const std::string& value);
		void set_calmag_vectors(const std::string& value);
	public:
		COPTER_CLI(COPTER_settings& settings):
			ROBO_CLI(settings),
			_settings(settings)
	{}
};
