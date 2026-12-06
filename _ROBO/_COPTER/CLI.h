#pragma once

#include "_ROBO/CLI.h"
#include "_ROBO/_COPTER/settings.h"
#include "globals.h"

class COPTER_CLI final: public ROBO_CLI
{
	public:
		struct s_commands
		{
			inline static ROBO_flag calmag{};
		};
	private:
		static constexpr auto TAG = "COPTER_CLI";
		COPTER_settings& m_settings;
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
		static COPTER_CLI& instance(COPTER_settings& settings)
		{
			static COPTER_CLI value(settings);
			return value;
		}

		COPTER_CLI(const COPTER_CLI&) = delete;
		COPTER_CLI& operator=(const COPTER_CLI&) = delete;

	private:
		COPTER_CLI(COPTER_settings& settings):
			ROBO_CLI(settings),
			m_settings(settings)
	{}
};
