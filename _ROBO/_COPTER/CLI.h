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
		static constexpr auto TAG = "COPTER_CLI";
		struct __COPTER
		{
			struct commands
			{
				static constexpr auto CALMAG = "CALMAG";
			};
			struct variables
			{
				static constexpr auto ICM20948_FCHOICE = "ICM20948FCHOICE";
				static constexpr auto ICM20948_SMPLRT_DIV = "ICM20948SMPLRTDIV";
				static constexpr auto ICM20948_GYRO_FS = "ICM20948GYROFS";
				static constexpr auto ICM20948_GYRO_DLPFCFG = "ICM20948GYRODLPFCFG";
				static constexpr auto ICM20948_ACCEL_FS = "ICM20948ACCELFS";
				static constexpr auto ICM20948_ACCEL_DLPFCFG = "ICM20948ACCELDLPFCFG";
				static constexpr auto IMU_SOR_DEVIATION_G = "IMUSORDEVIATIONG";
				static constexpr auto IMU_SOR_COUNTS = "IMUSORCOUNTS";
				static constexpr auto IMU_K_GYROSCOPE = "IMUKGYROSCOPE";
				static constexpr auto CALMAG_DEGREES_1 = "CALMAGDEGREES1";
				static constexpr auto CALMAG_DEGREES_2 = "CALMAGDEGREES2";
				static constexpr auto CALMAG_VECTORS = "CALMAGVECTORS";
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
					static constexpr auto IMU_SOR_DEVIATION_G = "IMU SOR deviation g (*1000)";
					static constexpr auto IMU_SOR_COUNTS = "IMU SOR counts";
					static constexpr auto IMU_K_GYROSCOPE = "IMU K gyroscope (*1000)";
					static constexpr auto CALMAG_DEGREES_1 = "calmag degrees 1";
					static constexpr auto CALMAG_DEGREES_2 = "calmag degrees 2";
					static constexpr auto CALMAG_VECTORS = "calmag vectors";
					static constexpr auto CALMAG_OFFSET_X = "calmag offset X";
					static constexpr auto CALMAG_OFFSET_Y = "calmag offset Y";
					static constexpr auto CALMAG_OFFSET_Z = "calmag offset Z";
					static constexpr auto CALMAG_GAIN_X = "calmag gain X";
					static constexpr auto CALMAG_GAIN_Y = "calmag gain Y";
					static constexpr auto CALMAG_GAIN_Z = "calmag gain Z";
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
