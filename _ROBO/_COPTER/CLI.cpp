#include "CLI.h"

ROBO_flag COPTER_CLI::__commands::calmag;

void COPTER_CLI::sh_NVRAM()
{
	ROBO_CLI::sh_NVRAM();
	print_parameter(__COPTER::titles::NVRAM::ICM20948_FCHOICE, _settings.ICM20948_FCHOICE(), true);
	print_parameter(__COPTER::titles::NVRAM::ICM20948_SMPLRT_DIV, _settings.ICM20948_SMPLRT_DIV(), true);
	print_parameter(__COPTER::titles::NVRAM::ICM20948_GYRO_FS, _settings.ICM20948_GYRO_FS(), true);
	print_parameter(__COPTER::titles::NVRAM::ICM20948_GYRO_DLPFCFG, _settings.ICM20948_GYRO_DLPFCFG(), true);
	print_parameter(__COPTER::titles::NVRAM::ICM20948_ACCEL_FS, _settings.ICM20948_ACCEL_FS(), true);
	print_parameter(__COPTER::titles::NVRAM::ICM20948_ACCEL_DLPFCFG, _settings.ICM20948_ACCEL_DLPFCFG(), true);
	print_parameter(__COPTER::titles::NVRAM::IMU_SOR_deviation_g, _settings.IMU_SOR_deviation_g(), true);
	print_parameter(__COPTER::titles::NVRAM::IMU_SOR_counts, _settings.IMU_SOR_counts(), true);
	print_parameter(__COPTER::titles::NVRAM::IMU_K_gyroscope, _settings.IMU_K_gyroscope(), true);
	print_parameter(__COPTER::titles::NVRAM::calmag_degrees_1, _settings.calmag_degrees_1(), true);
	print_parameter(__COPTER::titles::NVRAM::calmag_degrees_2, _settings.calmag_degrees_2(), true);
	print_parameter(__COPTER::titles::NVRAM::calmag_vectors, _settings.calmag_vectors(), true);
	print_parameter_precision_5(__COPTER::titles::NVRAM::calmag_offset_x, _settings.calmag_offset_x(), true);
	print_parameter_precision_5(__COPTER::titles::NVRAM::calmag_offset_y, _settings.calmag_offset_y(), true);
	print_parameter_precision_5(__COPTER::titles::NVRAM::calmag_offset_z, _settings.calmag_offset_z(), true);
	print_parameter_precision_5(__COPTER::titles::NVRAM::calmag_gain_x, _settings.calmag_gain_x(), true);
	print_parameter_precision_5(__COPTER::titles::NVRAM::calmag_gain_y, _settings.calmag_gain_y(), true);
	print_parameter_precision_5(__COPTER::titles::NVRAM::calmag_gain_z, _settings.calmag_gain_z(), true);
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
	if (__COPTER::variables::ICM20948_FCHOICE == name)
	{
		set_ICM20948_FCHOICE(value);
	}
	else if (__COPTER::variables::ICM20948_SMPLRT_DIV == name)
	{
		set_ICM20948_SMPLRT_DIV(value);
	}
	else if (__COPTER::variables::ICM20948_GYRO_FS == name)
	{
		set_ICM20948_GYRO_FS(value);
	}
	else if (__COPTER::variables::ICM20948_GYRO_DLPFCFG == name)
	{
		set_ICM20948_GYRO_DLPFCFG(value);
	}
	else if (__COPTER::variables::ICM20948_ACCEL_FS == name)
	{
		set_ICM20948_ACCEL_FS(value);
	}
	else if (__COPTER::variables::ICM20948_ACCEL_DLPFCFG == name)
	{
		set_ICM20948_ACCEL_DLPFCFG(value);
	}
	else if (__COPTER::variables::IMU_SOR_deviation_g == name)
	{
		set_IMU_SOR_deviation_g(value);
	}
	else if (__COPTER::variables::IMU_SOR_counts == name)
	{
		set_IMU_SOR_counts(value);
	}
	else if (__COPTER::variables::IMU_K_gyroscope == name)
	{
		set_IMU_K_gyroscope(value);
	}
	else if (__COPTER::variables::calmag_degrees_1 == name)
	{
		set_calmag_degrees_1(value);
	}
	else if (__COPTER::variables::calmag_degrees_2 == name)
	{
		set_calmag_degrees_2(value);
	}
	else if (__COPTER::variables::calmag_vectors == name)
	{
		set_calmag_vectors(value);
	}
	else
	{
		return false;
	}
	return true;
}

bool COPTER_CLI::handler_commands(const std::string& command, const std::string& token_1, const std::string& token_2)
{
	if (__COPTER::commands::calmag == command)
	{
		if (token_1.length() == 0 && token_2.length() == 0)
		{
			__commands::calmag.set();
			return true;
		}
	}
	return false;
}

void COPTER_CLI::welcome_2()
{
	_CLI_device.print("Device name: ");
	_CLI_device.println(__device_name);
	_CLI_device.print("Firmware version: ");
	_CLI_device.println(__firmware_version);
}

void COPTER_CLI::set_ICM20948_FCHOICE(const std::string& value)
{
	_settings.set_ICM20948_FCHOICE(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::ICM20948_FCHOICE, _settings.ICM20948_FCHOICE());
	message_need_to_restart();
}

void COPTER_CLI::set_ICM20948_SMPLRT_DIV(const std::string& value)
{
	_settings.set_ICM20948_SMPLRT_DIV(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::ICM20948_SMPLRT_DIV, _settings.ICM20948_SMPLRT_DIV());
	message_need_to_restart();
}

void COPTER_CLI::set_ICM20948_GYRO_FS(const std::string& value)
{
	_settings.set_ICM20948_GYRO_FS(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::ICM20948_GYRO_FS, _settings.ICM20948_GYRO_FS());
	message_need_to_restart();
}

void COPTER_CLI::set_ICM20948_GYRO_DLPFCFG(const std::string& value)
{
	_settings.set_ICM20948_GYRO_DLPFCFG(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::ICM20948_GYRO_DLPFCFG, _settings.ICM20948_GYRO_DLPFCFG());
	message_need_to_restart();
}

void COPTER_CLI::set_ICM20948_ACCEL_FS(const std::string& value)
{
	_settings.set_ICM20948_ACCEL_FS(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::ICM20948_ACCEL_FS, _settings.ICM20948_ACCEL_FS());
	message_need_to_restart();
}

void COPTER_CLI::set_ICM20948_ACCEL_DLPFCFG(const std::string& value)
{
	_settings.set_ICM20948_ACCEL_DLPFCFG(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::ICM20948_ACCEL_DLPFCFG, _settings.ICM20948_ACCEL_DLPFCFG());
	message_need_to_restart();
}

void COPTER_CLI::set_IMU_SOR_deviation_g(const std::string& value)
{
	_settings.set_IMU_SOR_deviation_g(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::IMU_SOR_deviation_g, _settings.IMU_SOR_deviation_g());
	message_need_to_restart();
}

void COPTER_CLI::set_IMU_SOR_counts(const std::string& value)
{
	_settings.set_IMU_SOR_counts(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::IMU_SOR_counts, _settings.IMU_SOR_counts());
	message_need_to_restart();
}

void COPTER_CLI::set_IMU_K_gyroscope(const std::string& value)
{
	_settings.set_IMU_K_gyroscope(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::IMU_K_gyroscope, _settings.IMU_K_gyroscope());
	message_need_to_restart();
}

void COPTER_CLI::set_calmag_degrees_1(const std::string& value)
{
	_settings.set_calmag_degrees_1(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::calmag_degrees_1, _settings.calmag_degrees_1());
	message_need_to_restart();
}

void COPTER_CLI::set_calmag_degrees_2(const std::string& value)
{
	_settings.set_calmag_degrees_2(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::calmag_degrees_2, _settings.calmag_degrees_2());
	message_need_to_restart();
}

void COPTER_CLI::set_calmag_vectors(const std::string& value)
{
	_settings.set_calmag_vectors(std::stol(value));
	print_parameter(__COPTER::titles::NVRAM::calmag_vectors, _settings.calmag_vectors());
	message_need_to_restart();
}
