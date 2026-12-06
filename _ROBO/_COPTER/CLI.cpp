#include "CLI.h"
#include <cstdint>
#include "_ROBO/std.h"

namespace CLI
{
	struct COPTER
	{
		struct COMMANDS
		{
			static constexpr auto CALMAG{"CALMAG"};
		};
		struct VARIABLES
		{
			static constexpr auto ICM20948_FCHOICE{"ICM20948FCHOICE"};
			static constexpr auto ICM20948_SMPLRT_DIV{"ICM20948SMPLRTDIV"};
			static constexpr auto ICM20948_GYRO_FS{"ICM20948GYROFS"};
			static constexpr auto ICM20948_GYRO_DLPFCFG{"ICM20948GYRODLPFCFG"};
			static constexpr auto ICM20948_ACCEL_FS{"ICM20948ACCELFS"};
			static constexpr auto ICM20948_ACCEL_DLPFCFG{"ICM20948ACCELDLPFCFG"};
			static constexpr auto IMU_SOR_DEVIATION_G{"IMUSORDEVIATIONG"};
			static constexpr auto IMU_SOR_COUNTS{"IMUSORCOUNTS"};
			static constexpr auto IMU_K_GYROSCOPE{"IMUKGYROSCOPE"};
			static constexpr auto CALMAG_DEGREES_1{"CALMAGDEGREES1"};
			static constexpr auto CALMAG_DEGREES_2{"CALMAGDEGREES2"};
			static constexpr auto CALMAG_VECTORS{"CALMAGVECTORS"};
		};
		struct TITLES
		{
			struct NVRAM
			{
				static constexpr auto ICM20948_FCHOICE{"ICM20948 FCHOICE"};
				static constexpr auto ICM20948_SMPLRT_DIV{"ICM20948 SMPLRT_DIV"};
				static constexpr auto ICM20948_GYRO_FS{"ICM20948 GYRO_FS"};
				static constexpr auto ICM20948_GYRO_DLPFCFG{"ICM20948 GYRO_DLPF_CFG"};
				static constexpr auto ICM20948_ACCEL_FS{"ICM20948 ACCEL_FS"};
				static constexpr auto ICM20948_ACCEL_DLPFCFG{"ICM20948 ACCEL_DLPF_CFG"};
				static constexpr auto IMU_SOR_DEVIATION_G{"IMU SOR deviation g (*1000)"};
				static constexpr auto IMU_SOR_COUNTS{"IMU SOR counts"};
				static constexpr auto IMU_K_GYROSCOPE{"IMU K gyroscope (*1000)"};
				static constexpr auto CALMAG_DEGREES_1{"calmag degrees 1"};
				static constexpr auto CALMAG_DEGREES_2{"calmag degrees 2"};
				static constexpr auto CALMAG_VECTORS{"calmag vectors"};
				static constexpr auto CALMAG_OFFSET_X{"calmag offset X"};
				static constexpr auto CALMAG_OFFSET_Y{"calmag offset Y"};
				static constexpr auto CALMAG_OFFSET_Z{"calmag offset Z"};
				static constexpr auto CALMAG_GAIN_X{"calmag gain X"};
				static constexpr auto CALMAG_GAIN_Y{"calmag gain Y"};
				static constexpr auto CALMAG_GAIN_Z{"calmag gain Z"};
			};
		};
	};
}


void COPTER_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_FCHOICE, m_settings.ICM20948_FCHOICE(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_SMPLRT_DIV, m_settings.ICM20948_SMPLRT_DIV(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_GYRO_FS, m_settings.ICM20948_GYRO_FS(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_GYRO_DLPFCFG, m_settings.ICM20948_GYRO_DLPFCFG(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_ACCEL_FS, m_settings.ICM20948_ACCEL_FS(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_ACCEL_DLPFCFG, m_settings.ICM20948_ACCEL_DLPFCFG(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::IMU_SOR_DEVIATION_G, m_settings.IMU_SOR_deviation_g(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::IMU_SOR_COUNTS, m_settings.IMU_SOR_counts(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::IMU_K_GYROSCOPE, m_settings.IMU_K_gyroscope(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::CALMAG_DEGREES_1, m_settings.calmag_degrees_1(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::CALMAG_DEGREES_2, m_settings.calmag_degrees_2(), true);
	print_parameter(CLI::COPTER::TITLES::NVRAM::CALMAG_VECTORS, m_settings.calmag_vectors(), true);
	print_parameter_precision_5(CLI::COPTER::TITLES::NVRAM::CALMAG_OFFSET_X, m_settings.calmag_offset_x(), true);
	print_parameter_precision_5(CLI::COPTER::TITLES::NVRAM::CALMAG_OFFSET_Y, m_settings.calmag_offset_y(), true);
	print_parameter_precision_5(CLI::COPTER::TITLES::NVRAM::CALMAG_OFFSET_Z, m_settings.calmag_offset_z(), true);
	print_parameter_precision_5(CLI::COPTER::TITLES::NVRAM::CALMAG_GAIN_X, m_settings.calmag_gain_x(), true);
	print_parameter_precision_5(CLI::COPTER::TITLES::NVRAM::CALMAG_GAIN_Y, m_settings.calmag_gain_y(), true);
	print_parameter_precision_5(CLI::COPTER::TITLES::NVRAM::CALMAG_GAIN_Z, m_settings.calmag_gain_z(), true);
}

void COPTER_CLI::sh_sections_override()
{
}

bool COPTER_CLI::sh_section(const std::string& name)
{
	if (ROBO_CLI::sh_section(name))
	{
		return true;
	}
	return false;
}

bool COPTER_CLI::set_parameter(const std::string& name, const std::string& value)
{
	if (ROBO_CLI::set_parameter(name, value))
	{
		return true;
	}
	if (CLI::COPTER::VARIABLES::ICM20948_FCHOICE == name)
	{
		return set_ICM20948_FCHOICE(value);
	}
	else if (CLI::COPTER::VARIABLES::ICM20948_SMPLRT_DIV == name)
	{
		return set_ICM20948_SMPLRT_DIV(value);
	}
	else if (CLI::COPTER::VARIABLES::ICM20948_GYRO_FS == name)
	{
		return set_ICM20948_GYRO_FS(value);
	}
	else if (CLI::COPTER::VARIABLES::ICM20948_GYRO_DLPFCFG == name)
	{
		return set_ICM20948_GYRO_DLPFCFG(value);
	}
	else if (CLI::COPTER::VARIABLES::ICM20948_ACCEL_FS == name)
	{
		return set_ICM20948_ACCEL_FS(value);
	}
	else if (CLI::COPTER::VARIABLES::ICM20948_ACCEL_DLPFCFG == name)
	{
		return set_ICM20948_ACCEL_DLPFCFG(value);
	}
	else if (CLI::COPTER::VARIABLES::IMU_SOR_DEVIATION_G == name)
	{
		return set_IMU_SOR_deviation_g(value);
	}
	else if (CLI::COPTER::VARIABLES::IMU_SOR_COUNTS == name)
	{
		return set_IMU_SOR_counts(value);
	}
	else if (CLI::COPTER::VARIABLES::IMU_K_GYROSCOPE == name)
	{
		return set_IMU_K_gyroscope(value);
	}
	else if (CLI::COPTER::VARIABLES::CALMAG_DEGREES_1 == name)
	{
		return set_calmag_degrees_1(value);
	}
	else if (CLI::COPTER::VARIABLES::CALMAG_DEGREES_2 == name)
	{
		return set_calmag_degrees_2(value);
	}
	else if (CLI::COPTER::VARIABLES::CALMAG_VECTORS == name)
	{
		return set_calmag_vectors(value);
	}
	return false;
}

bool COPTER_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	if (CLI::COPTER::COMMANDS::CALMAG == command)
	{
		if (token_1.length() == 0 && token_2.length() == 0)
		{
			s_commands::calmag.set();
			return true;
		}
	}
	return false;
}

void COPTER_CLI::welcome_2()
{
	m_CLI_device.print("Device name: ");
	m_CLI_device.println(DEVICE_NAME);
	m_CLI_device.print("Firmware version: ");
	m_CLI_device.println(FIRMWARE_VERSION);
}

bool COPTER_CLI::set_ICM20948_FCHOICE(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, 1);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_ICM20948_FCHOICE(static_cast<bool>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_FCHOICE, m_settings.ICM20948_FCHOICE());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_ICM20948_SMPLRT_DIV(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_ICM20948_SMPLRT_DIV(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_SMPLRT_DIV, m_settings.ICM20948_SMPLRT_DIV());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_ICM20948_GYRO_FS(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_ICM20948_GYRO_FS(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_GYRO_FS, m_settings.ICM20948_GYRO_FS());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_ICM20948_GYRO_DLPFCFG(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_ICM20948_GYRO_DLPFCFG(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_GYRO_DLPFCFG, m_settings.ICM20948_GYRO_DLPFCFG());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_ICM20948_ACCEL_FS(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_ICM20948_ACCEL_FS(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_ACCEL_FS, m_settings.ICM20948_ACCEL_FS());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_ICM20948_ACCEL_DLPFCFG(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_ICM20948_ACCEL_DLPFCFG(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::ICM20948_ACCEL_DLPFCFG, m_settings.ICM20948_ACCEL_DLPFCFG());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_IMU_SOR_deviation_g(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT16_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_IMU_SOR_deviation_g(static_cast<uint16_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::IMU_SOR_DEVIATION_G, m_settings.IMU_SOR_deviation_g());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_IMU_SOR_counts(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT16_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_IMU_SOR_counts(static_cast<uint16_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::IMU_SOR_COUNTS, m_settings.IMU_SOR_counts());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_IMU_K_gyroscope(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT16_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_IMU_K_gyroscope(static_cast<uint16_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::IMU_K_GYROSCOPE, m_settings.IMU_K_gyroscope());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_calmag_degrees_1(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_calmag_degrees_1(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::CALMAG_DEGREES_1, m_settings.calmag_degrees_1());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_calmag_degrees_2(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT8_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_calmag_degrees_2(static_cast<uint8_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::CALMAG_DEGREES_2, m_settings.calmag_degrees_2());
	message_need_to_restart();
	return true;
}

bool COPTER_CLI::set_calmag_vectors(const std::string& value)
{
	const auto parsed = ROBO_std::stoi_optional(value, 0, UINT16_MAX);
	if (!parsed)
	{
		return false;
	}
	m_settings.set_calmag_vectors(static_cast<uint16_t>(*parsed));
	print_parameter(CLI::COPTER::TITLES::NVRAM::CALMAG_VECTORS, m_settings.calmag_vectors());
	message_need_to_restart();
	return true;
}
