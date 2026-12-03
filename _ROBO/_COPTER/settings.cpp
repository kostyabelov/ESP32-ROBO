#include "settings.h"

void COPTER_settings::correct_ICM20948_SMPLRT_DIV()
{
	if (_data_3._ICM20948_SMPLRT_DIV < __ICM20948::MINIMAL_SMPLRT_DIV)
	{
		_data_3._ICM20948_SMPLRT_DIV = __ICM20948::MINIMAL_SMPLRT_DIV;
	}
	if (_data_3._ICM20948_SMPLRT_DIV > __ICM20948::MAXIMAL_SMPLRT_DIV)
	{
		_data_3._ICM20948_SMPLRT_DIV = __ICM20948::MAXIMAL_SMPLRT_DIV;
	}
}

void COPTER_settings::correct_ICM20948_GYRO_FS()
{
	if (_data_3._ICM20948_GYRO_FS < __ICM20948::MINIMAL_GYRO_FS)
	{
		_data_3._ICM20948_GYRO_FS = __ICM20948::MINIMAL_GYRO_FS;
	}
	if (_data_3._ICM20948_GYRO_FS > __ICM20948::MAXIMAL_GYRO_FS)
	{
		_data_3._ICM20948_GYRO_FS = __ICM20948::MAXIMAL_GYRO_FS;
	}
}

void COPTER_settings::correct_ICM20948_GYRO_DLPFCFG()
{
	if (_data_3._ICM20948_GYRO_DLPFCFG < __ICM20948::MINIMAL_GYRO_DLPFCFG)
	{
		_data_3._ICM20948_GYRO_DLPFCFG = __ICM20948::MINIMAL_GYRO_DLPFCFG;
	}
	if (_data_3._ICM20948_GYRO_DLPFCFG > __ICM20948::MAXIMAL_GYRO_DLPFCFG)
	{
		_data_3._ICM20948_GYRO_DLPFCFG = __ICM20948::MAXIMAL_GYRO_DLPFCFG;
	}
}

void COPTER_settings::correct_ICM20948_ACCEL_FS()
{
	if (_data_3._ICM20948_ACCEL_FS < __ICM20948::MINIMAL_ACCEL_FS)
	{
		_data_3._ICM20948_ACCEL_FS = __ICM20948::MINIMAL_ACCEL_FS;
	}
	if (_data_3._ICM20948_ACCEL_FS > __ICM20948::MAXIMAL_ACCEL_FS)
	{
		_data_3._ICM20948_ACCEL_FS = __ICM20948::MAXIMAL_ACCEL_FS;
	}
}

void COPTER_settings::correct_ICM20948_ACCEL_DLPFCFG()
{
	if (_data_3._ICM20948_ACCEL_DLPFCFG < __ICM20948::MINIMAL_ACCEL_DLPFCFG)
	{
		_data_3._ICM20948_ACCEL_DLPFCFG = __ICM20948::MINIMAL_ACCEL_DLPFCFG;
	}
	if (_data_3._ICM20948_ACCEL_DLPFCFG > __ICM20948::MAXIMAL_ACCEL_DLPFCFG)
	{
		_data_3._ICM20948_ACCEL_DLPFCFG = __ICM20948::MAXIMAL_ACCEL_DLPFCFG;
	}
}

void COPTER_settings::correct_IMU_SOR_deviation_g()
{
	if (0 == _data_3._IMU_SOR_deviation_g)
	{
		_data_3._IMU_SOR_deviation_g = __IMU::DEFAULT_SOR_DEVIATION_G;
	}
	if (_data_3._IMU_SOR_deviation_g > __IMU::MAXIMAL_SOR_DEVIATION_G)
	{
		_data_3._IMU_SOR_deviation_g = __IMU::MAXIMAL_SOR_DEVIATION_G;
	}
}

void COPTER_settings::correct_IMU_SOR_counts()
{
	if (0 == _data_3._IMU_SOR_counts)
	{
		_data_3._IMU_SOR_counts = __IMU::DEFAULT_SOR_COUNTS;
	}
	if (_data_3._IMU_SOR_counts > __IMU::MAXIMAL_SOR_COUNTS)
	{
		_data_3._IMU_SOR_counts = __IMU::MAXIMAL_SOR_COUNTS;
	}
}

void COPTER_settings::correct_IMU_K_gyroscope()
{
	if (0 == _data_3._IMU_K_gyroscope)
	{
		_data_3._IMU_K_gyroscope = __IMU::DEFAULT_K_GYROSCOPE;
	}
	if (_data_3._IMU_K_gyroscope > __IMU::MAXIMAL_K_GYROSCOPE)
	{
		_data_3._IMU_K_gyroscope = __IMU::MAXIMAL_K_GYROSCOPE;
	}
}

void COPTER_settings::correct_calmag_degrees_1()
{
	if (0 == _data_3._calmag_degrees_1)
	{
		_data_3._calmag_degrees_1 = __calmag::DEFAULT_DEGREES_1;
	}
	if (_data_3._calmag_degrees_1 > __calmag::MAXIMAL_DEGREES)
	{
		_data_3._calmag_degrees_1 = __calmag::MAXIMAL_DEGREES;
	}
	if (_data_3._calmag_degrees_2 < _data_3._calmag_degrees_1)
	{
		if (0 == _data_3._calmag_degrees_2)
		{
			_data_3._calmag_degrees_2 = __calmag::DEFAULT_DEGREES_2;
		}
		else
		{
			_data_3._calmag_degrees_2 = _data_3._calmag_degrees_1;
		}
	}
}

void COPTER_settings::correct_calmag_degrees_2()
{
	if (0 == _data_3._calmag_degrees_2)
	{
		_data_3._calmag_degrees_2 = __calmag::DEFAULT_DEGREES_2;
	}
	if (_data_3._calmag_degrees_2 > __calmag::MAXIMAL_DEGREES)
	{
		_data_3._calmag_degrees_2 = __calmag::MAXIMAL_DEGREES;
	}
	if (_data_3._calmag_degrees_1 > _data_3._calmag_degrees_2)
	{
		_data_3._calmag_degrees_1 = _data_3._calmag_degrees_2;
	}
}

void COPTER_settings::correct_calmag_vectors()
{
	if (0 == _data_3._calmag_vectors)
	{
		_data_3._calmag_vectors = __calmag::DEFAULT_VECTORS;
	}
	if (_data_3._calmag_vectors < __calmag::MINIMAL_VECTORS)
	{
		_data_3._calmag_vectors = __calmag::MINIMAL_VECTORS;
	}
	if (_data_3._calmag_vectors > __calmag::MAXIMAL_VECTORS)
	{
		_data_3._calmag_vectors = __calmag::MAXIMAL_VECTORS;
	}
}

void COPTER_settings::correct_calmag_gain_x()
{
	if (0.0 == _data_3._calmag_gain_x)
	{
		_data_3._calmag_gain_x = __calmag::DEFAULT_GAIN;
	}
}

void COPTER_settings::correct_calmag_gain_y()
{
	if (0.0 == _data_3._calmag_gain_y)
	{
		_data_3._calmag_gain_y = __calmag::DEFAULT_GAIN;
	}
}

void COPTER_settings::correct_calmag_gain_z()
{
	if (0.0 == _data_3._calmag_gain_z)
	{
		_data_3._calmag_gain_z = __calmag::DEFAULT_GAIN;
	}
}

bool COPTER_settings::ICM20948_FCHOICE() const
{
	return _data_3._ICM20948_FCHOICE;
}

void COPTER_settings::set_ICM20948_FCHOICE(const bool ICM20948_FCHOICE)
{
	const bool last_ICM20948_FCHOICE = _data_3._ICM20948_FCHOICE;
	_data_3._ICM20948_FCHOICE = ICM20948_FCHOICE;
	const bool changed = _data_3._ICM20948_FCHOICE != last_ICM20948_FCHOICE;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_SMPLRT_DIV() const
{
	return _data_3._ICM20948_SMPLRT_DIV;
}

void COPTER_settings::set_ICM20948_SMPLRT_DIV(const uint8_t ICM20948_SMPLRT_DIV)
{
	const uint8_t last_ICM20948_SMPLRT_DIV = _data_3._ICM20948_SMPLRT_DIV;
	_data_3._ICM20948_SMPLRT_DIV = ICM20948_SMPLRT_DIV;
	correct_ICM20948_SMPLRT_DIV();
	const bool changed = _data_3._ICM20948_SMPLRT_DIV != last_ICM20948_SMPLRT_DIV;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_GYRO_FS() const
{
	return _data_3._ICM20948_GYRO_FS;
}

void COPTER_settings::set_ICM20948_GYRO_FS(const uint8_t ICM20948_GYRO_FS)
{
	const uint8_t last_ICM20948_GYRO_FS = _data_3._ICM20948_GYRO_FS;
	_data_3._ICM20948_GYRO_FS = ICM20948_GYRO_FS;
	correct_ICM20948_GYRO_FS();
	const bool changed = _data_3._ICM20948_GYRO_FS != last_ICM20948_GYRO_FS;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_GYRO_DLPFCFG() const
{
	return _data_3._ICM20948_GYRO_DLPFCFG;
}

void COPTER_settings::set_ICM20948_GYRO_DLPFCFG(const uint8_t ICM20948_GYRO_DLPFCFG)
{
	const uint8_t last_ICM20948_GYRO_DLPFCFG = _data_3._ICM20948_GYRO_DLPFCFG;
	_data_3._ICM20948_GYRO_DLPFCFG = ICM20948_GYRO_DLPFCFG;
	correct_ICM20948_GYRO_DLPFCFG();
	const bool changed = _data_3._ICM20948_GYRO_DLPFCFG != last_ICM20948_GYRO_DLPFCFG;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_ACCEL_FS() const
{
	return _data_3._ICM20948_ACCEL_FS;
}

void COPTER_settings::set_ICM20948_ACCEL_FS(const uint8_t ICM20948_ACCEL_FS)
{
	const uint8_t last_ICM20948_ACCEL_FS = _data_3._ICM20948_ACCEL_FS;
	_data_3._ICM20948_ACCEL_FS = ICM20948_ACCEL_FS;
	correct_ICM20948_ACCEL_FS();
	const bool changed = _data_3._ICM20948_ACCEL_FS != last_ICM20948_ACCEL_FS;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_ACCEL_DLPFCFG() const
{
	return _data_3._ICM20948_ACCEL_DLPFCFG;
}

void COPTER_settings::set_ICM20948_ACCEL_DLPFCFG(const uint8_t ICM20948_ACCEL_DLPFCFG)
{
	const uint8_t last_ICM20948_ACCEL_DLPFCFG = _data_3._ICM20948_ACCEL_DLPFCFG;
	_data_3._ICM20948_ACCEL_DLPFCFG = ICM20948_ACCEL_DLPFCFG;
	correct_ICM20948_ACCEL_DLPFCFG();
	const bool changed = _data_3._ICM20948_ACCEL_DLPFCFG != last_ICM20948_ACCEL_DLPFCFG;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_SOR_deviation_g() const
{
	return _data_3._IMU_SOR_deviation_g;
}

float COPTER_settings::IMU_SOR_deviation_g_float() const
{
	return float(_data_3._IMU_SOR_deviation_g) / float(__IMU::MAXIMAL_SOR_DEVIATION_G);
}

void COPTER_settings::set_IMU_SOR_deviation_g(const uint16_t IMU_SOR_deviation_g)
{
	const uint16_t last_IMU_SOR_deviation_g = _data_3._IMU_SOR_deviation_g;
	_data_3._IMU_SOR_deviation_g = IMU_SOR_deviation_g;
	correct_IMU_SOR_deviation_g();
	const bool changed = _data_3._IMU_SOR_deviation_g != last_IMU_SOR_deviation_g;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_SOR_counts() const
{
	return _data_3._IMU_SOR_counts;
}

void COPTER_settings::set_IMU_SOR_counts(const uint16_t IMU_SOR_counts)
{
	const uint16_t last_IMU_SOR_counts = _data_3._IMU_SOR_counts;
	_data_3._IMU_SOR_counts = IMU_SOR_counts;
	correct_IMU_SOR_counts();
	const bool changed = _data_3._IMU_SOR_counts != last_IMU_SOR_counts;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_K_gyroscope() const
{
	return _data_3._IMU_K_gyroscope;
}

float COPTER_settings::IMU_K_gyroscope_float() const
{
	return float(_data_3._IMU_K_gyroscope) / float(__IMU::MAXIMAL_K_GYROSCOPE);
}

void COPTER_settings::set_IMU_K_gyroscope(const uint16_t IMU_K_gyroscope)
{
	const uint16_t last_IMU_K_gyroscope = _data_3._IMU_K_gyroscope;
	_data_3._IMU_K_gyroscope = IMU_K_gyroscope;
	correct_IMU_K_gyroscope();
	const bool changed = _data_3._IMU_K_gyroscope != last_IMU_K_gyroscope;
	set_changed(changed);
}

uint8_t COPTER_settings::calmag_degrees_1() const
{
	return _data_3._calmag_degrees_1;
}

void COPTER_settings::set_calmag_degrees_1(const uint8_t calmag_degrees_1)
{
	const uint8_t last_calmag_degrees_1 = _data_3._calmag_degrees_1;
	_data_3._calmag_degrees_1 = calmag_degrees_1;
	correct_calmag_degrees_1();
	const bool changed = _data_3._calmag_degrees_1 != last_calmag_degrees_1;
	set_changed(changed);
}

uint8_t COPTER_settings::calmag_degrees_2() const
{
	return _data_3._calmag_degrees_2;
}

void COPTER_settings::set_calmag_degrees_2(const uint8_t calmag_degrees_2)
{
	const uint8_t last_calmag_degrees_2 = _data_3._calmag_degrees_2;
	_data_3._calmag_degrees_2 = calmag_degrees_2;
	correct_calmag_degrees_2();
	const bool changed = _data_3._calmag_degrees_2 != last_calmag_degrees_2;
	set_changed(changed);
}

uint16_t COPTER_settings::calmag_vectors() const
{
	return _data_3._calmag_vectors;
}

void COPTER_settings::set_calmag_vectors(const uint16_t calmag_vectors)
{
	const uint16_t last_calmag_vectors = _data_3._calmag_vectors;
	_data_3._calmag_vectors = calmag_vectors;
	correct_calmag_vectors();
	const bool changed = _data_3._calmag_vectors != last_calmag_vectors;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_x() const
{
	return _data_3._calmag_offset_x;
}

void COPTER_settings::set_calmag_offset_x(const float calmag_offset_x)
{
	const float last_calmag_offset_x = _data_3._calmag_offset_x;
	_data_3._calmag_offset_x = calmag_offset_x;
	const bool changed = _data_3._calmag_offset_x != last_calmag_offset_x;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_y() const
{
	return _data_3._calmag_offset_y;
}

void COPTER_settings::set_calmag_offset_y(const float calmag_offset_y)
{
	const float last_calmag_offset_y = _data_3._calmag_offset_y;
	_data_3._calmag_offset_y = calmag_offset_y;
	const bool changed = _data_3._calmag_offset_y != last_calmag_offset_y;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_z() const
{
	return _data_3._calmag_offset_z;
}

void COPTER_settings::set_calmag_offset_z(const float calmag_offset_z)
{
	const float last_calmag_offset_z = _data_3._calmag_offset_z;
	_data_3._calmag_offset_z = calmag_offset_z;
	const bool changed = _data_3._calmag_offset_z != last_calmag_offset_z;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_x() const
{
	return _data_3._calmag_gain_x;
}

void COPTER_settings::set_calmag_gain_x(const float calmag_gain_x)
{
	const float last_calmag_gain_x = _data_3._calmag_gain_x;
	_data_3._calmag_gain_x = calmag_gain_x;
	correct_calmag_gain_x();
	const bool changed = _data_3._calmag_gain_x != last_calmag_gain_x;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_y() const
{
	return _data_3._calmag_gain_y;
}

void COPTER_settings::set_calmag_gain_y(const float calmag_gain_y)
{
	const float last_calmag_gain_y = _data_3._calmag_gain_y;
	_data_3._calmag_gain_y = calmag_gain_y;
	correct_calmag_gain_y();
	const bool changed = _data_3._calmag_gain_y != last_calmag_gain_y;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_z() const
{
	return _data_3._calmag_gain_z;
}

void COPTER_settings::set_calmag_gain_z(const float calmag_gain_z)
{
	const float last_calmag_gain_z = _data_3._calmag_gain_z;
	_data_3._calmag_gain_z = calmag_gain_z;
	correct_calmag_gain_z();
	const bool changed = _data_3._calmag_gain_z != last_calmag_gain_z;
	set_changed(changed);
}

void COPTER_settings::correct_data()
{
	ROBO_settings::correct_data();
	correct_ICM20948_SMPLRT_DIV();
	correct_ICM20948_GYRO_FS();
	correct_ICM20948_GYRO_DLPFCFG();
	correct_ICM20948_ACCEL_FS();
	correct_ICM20948_ACCEL_DLPFCFG();
	correct_IMU_SOR_deviation_g();
	correct_IMU_SOR_counts();
	correct_IMU_K_gyroscope();
	correct_IMU_K_gyroscope();
	correct_calmag_degrees_1();
	correct_calmag_degrees_2();
	correct_calmag_vectors();
	correct_calmag_gain_x();
	correct_calmag_gain_y();
	correct_calmag_gain_z();
}
