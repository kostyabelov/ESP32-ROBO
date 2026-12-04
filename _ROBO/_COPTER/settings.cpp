#include "settings.h"

void COPTER_settings::correct_ICM20948_SMPLRT_DIV()
{
	if (m_data_3.m_ICM20948_SMPLRT_DIV < ICM20948::MINIMAL_SMPLRT_DIV)
	{
		m_data_3.m_ICM20948_SMPLRT_DIV = ICM20948::MINIMAL_SMPLRT_DIV;
	}
	if (m_data_3.m_ICM20948_SMPLRT_DIV > ICM20948::MAXIMAL_SMPLRT_DIV)
	{
		m_data_3.m_ICM20948_SMPLRT_DIV = ICM20948::MAXIMAL_SMPLRT_DIV;
	}
}

void COPTER_settings::correct_ICM20948_GYRO_FS()
{
	if (m_data_3.m_ICM20948_GYRO_FS < ICM20948::MINIMAL_GYRO_FS)
	{
		m_data_3.m_ICM20948_GYRO_FS = ICM20948::MINIMAL_GYRO_FS;
	}
	if (m_data_3.m_ICM20948_GYRO_FS > ICM20948::MAXIMAL_GYRO_FS)
	{
		m_data_3.m_ICM20948_GYRO_FS = ICM20948::MAXIMAL_GYRO_FS;
	}
}

void COPTER_settings::correct_ICM20948_GYRO_DLPFCFG()
{
	if (m_data_3.m_ICM20948_GYRO_DLPFCFG < ICM20948::MINIMAL_GYRO_DLPFCFG)
	{
		m_data_3.m_ICM20948_GYRO_DLPFCFG = ICM20948::MINIMAL_GYRO_DLPFCFG;
	}
	if (m_data_3.m_ICM20948_GYRO_DLPFCFG > ICM20948::MAXIMAL_GYRO_DLPFCFG)
	{
		m_data_3.m_ICM20948_GYRO_DLPFCFG = ICM20948::MAXIMAL_GYRO_DLPFCFG;
	}
}

void COPTER_settings::correct_ICM20948_ACCEL_FS()
{
	if (m_data_3.m_ICM20948_ACCEL_FS < ICM20948::MINIMAL_ACCEL_FS)
	{
		m_data_3.m_ICM20948_ACCEL_FS = ICM20948::MINIMAL_ACCEL_FS;
	}
	if (m_data_3.m_ICM20948_ACCEL_FS > ICM20948::MAXIMAL_ACCEL_FS)
	{
		m_data_3.m_ICM20948_ACCEL_FS = ICM20948::MAXIMAL_ACCEL_FS;
	}
}

void COPTER_settings::correct_ICM20948_ACCEL_DLPFCFG()
{
	if (m_data_3.m_ICM20948_ACCEL_DLPFCFG < ICM20948::MINIMAL_ACCEL_DLPFCFG)
	{
		m_data_3.m_ICM20948_ACCEL_DLPFCFG = ICM20948::MINIMAL_ACCEL_DLPFCFG;
	}
	if (m_data_3.m_ICM20948_ACCEL_DLPFCFG > ICM20948::MAXIMAL_ACCEL_DLPFCFG)
	{
		m_data_3.m_ICM20948_ACCEL_DLPFCFG = ICM20948::MAXIMAL_ACCEL_DLPFCFG;
	}
}

void COPTER_settings::correct_IMU_SOR_deviation_g()
{
	if (0 == m_data_3.m_IMU_SOR_deviation_g)
	{
		m_data_3.m_IMU_SOR_deviation_g = IMU::DEFAULT_SOR_DEVIATION_G;
	}
	if (m_data_3.m_IMU_SOR_deviation_g > IMU::MAXIMAL_SOR_DEVIATION_G)
	{
		m_data_3.m_IMU_SOR_deviation_g = IMU::MAXIMAL_SOR_DEVIATION_G;
	}
}

void COPTER_settings::correct_IMU_SOR_counts()
{
	if (0 == m_data_3.m_IMU_SOR_counts)
	{
		m_data_3.m_IMU_SOR_counts = IMU::DEFAULT_SOR_COUNTS;
	}
	if (m_data_3.m_IMU_SOR_counts > IMU::MAXIMAL_SOR_COUNTS)
	{
		m_data_3.m_IMU_SOR_counts = IMU::MAXIMAL_SOR_COUNTS;
	}
}

void COPTER_settings::correct_IMU_K_gyroscope()
{
	if (0 == m_data_3.m_IMU_K_gyroscope)
	{
		m_data_3.m_IMU_K_gyroscope = IMU::DEFAULT_K_GYROSCOPE;
	}
	if (m_data_3.m_IMU_K_gyroscope > IMU::MAXIMAL_K_GYROSCOPE)
	{
		m_data_3.m_IMU_K_gyroscope = IMU::MAXIMAL_K_GYROSCOPE;
	}
}

void COPTER_settings::correct_calmag_degrees_1()
{
	if (0 == m_data_3.m_calmag_degrees_1)
	{
		m_data_3.m_calmag_degrees_1 = CALMAG::DEFAULT_DEGREES_1;
	}
	if (m_data_3.m_calmag_degrees_1 > CALMAG::MAXIMAL_DEGREES)
	{
		m_data_3.m_calmag_degrees_1 = CALMAG::MAXIMAL_DEGREES;
	}
	if (m_data_3.m_calmag_degrees_2 < m_data_3.m_calmag_degrees_1)
	{
		if (0 == m_data_3.m_calmag_degrees_2)
		{
			m_data_3.m_calmag_degrees_2 = CALMAG::DEFAULT_DEGREES_2;
		}
		else
		{
			m_data_3.m_calmag_degrees_2 = m_data_3.m_calmag_degrees_1;
		}
	}
}

void COPTER_settings::correct_calmag_degrees_2()
{
	if (0 == m_data_3.m_calmag_degrees_2)
	{
		m_data_3.m_calmag_degrees_2 = CALMAG::DEFAULT_DEGREES_2;
	}
	if (m_data_3.m_calmag_degrees_2 > CALMAG::MAXIMAL_DEGREES)
	{
		m_data_3.m_calmag_degrees_2 = CALMAG::MAXIMAL_DEGREES;
	}
	if (m_data_3.m_calmag_degrees_1 > m_data_3.m_calmag_degrees_2)
	{
		m_data_3.m_calmag_degrees_1 = m_data_3.m_calmag_degrees_2;
	}
}

void COPTER_settings::correct_calmag_vectors()
{
	if (0 == m_data_3.m_calmag_vectors)
	{
		m_data_3.m_calmag_vectors = CALMAG::DEFAULT_VECTORS;
	}
	if (m_data_3.m_calmag_vectors < CALMAG::MINIMAL_VECTORS)
	{
		m_data_3.m_calmag_vectors = CALMAG::MINIMAL_VECTORS;
	}
	if (m_data_3.m_calmag_vectors > CALMAG::MAXIMAL_VECTORS)
	{
		m_data_3.m_calmag_vectors = CALMAG::MAXIMAL_VECTORS;
	}
}

void COPTER_settings::correct_calmag_gain_x()
{
	if (0.0 == m_data_3.m_calmag_gain_x)
	{
		m_data_3.m_calmag_gain_x = CALMAG::DEFAULT_GAIN;
	}
}

void COPTER_settings::correct_calmag_gain_y()
{
	if (0.0 == m_data_3.m_calmag_gain_y)
	{
		m_data_3.m_calmag_gain_y = CALMAG::DEFAULT_GAIN;
	}
}

void COPTER_settings::correct_calmag_gain_z()
{
	if (0.0 == m_data_3.m_calmag_gain_z)
	{
		m_data_3.m_calmag_gain_z = CALMAG::DEFAULT_GAIN;
	}
}

bool COPTER_settings::ICM20948_FCHOICE() const
{
	return m_data_3.m_ICM20948_FCHOICE;
}

void COPTER_settings::set_ICM20948_FCHOICE(const bool ICM20948_FCHOICE)
{
	const bool last_ICM20948_FCHOICE = m_data_3.m_ICM20948_FCHOICE;
	m_data_3.m_ICM20948_FCHOICE = ICM20948_FCHOICE;
	const bool changed = m_data_3.m_ICM20948_FCHOICE != last_ICM20948_FCHOICE;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_SMPLRT_DIV() const
{
	return m_data_3.m_ICM20948_SMPLRT_DIV;
}

void COPTER_settings::set_ICM20948_SMPLRT_DIV(const uint8_t ICM20948_SMPLRT_DIV)
{
	const uint8_t last_ICM20948_SMPLRT_DIV = m_data_3.m_ICM20948_SMPLRT_DIV;
	m_data_3.m_ICM20948_SMPLRT_DIV = ICM20948_SMPLRT_DIV;
	correct_ICM20948_SMPLRT_DIV();
	const bool changed = m_data_3.m_ICM20948_SMPLRT_DIV != last_ICM20948_SMPLRT_DIV;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_GYRO_FS() const
{
	return m_data_3.m_ICM20948_GYRO_FS;
}

void COPTER_settings::set_ICM20948_GYRO_FS(const uint8_t ICM20948_GYRO_FS)
{
	const uint8_t last_ICM20948_GYRO_FS = m_data_3.m_ICM20948_GYRO_FS;
	m_data_3.m_ICM20948_GYRO_FS = ICM20948_GYRO_FS;
	correct_ICM20948_GYRO_FS();
	const bool changed = m_data_3.m_ICM20948_GYRO_FS != last_ICM20948_GYRO_FS;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_GYRO_DLPFCFG() const
{
	return m_data_3.m_ICM20948_GYRO_DLPFCFG;
}

void COPTER_settings::set_ICM20948_GYRO_DLPFCFG(const uint8_t ICM20948_GYRO_DLPFCFG)
{
	const uint8_t last_ICM20948_GYRO_DLPFCFG = m_data_3.m_ICM20948_GYRO_DLPFCFG;
	m_data_3.m_ICM20948_GYRO_DLPFCFG = ICM20948_GYRO_DLPFCFG;
	correct_ICM20948_GYRO_DLPFCFG();
	const bool changed = m_data_3.m_ICM20948_GYRO_DLPFCFG != last_ICM20948_GYRO_DLPFCFG;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_ACCEL_FS() const
{
	return m_data_3.m_ICM20948_ACCEL_FS;
}

void COPTER_settings::set_ICM20948_ACCEL_FS(const uint8_t ICM20948_ACCEL_FS)
{
	const uint8_t last_ICM20948_ACCEL_FS = m_data_3.m_ICM20948_ACCEL_FS;
	m_data_3.m_ICM20948_ACCEL_FS = ICM20948_ACCEL_FS;
	correct_ICM20948_ACCEL_FS();
	const bool changed = m_data_3.m_ICM20948_ACCEL_FS != last_ICM20948_ACCEL_FS;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_ACCEL_DLPFCFG() const
{
	return m_data_3.m_ICM20948_ACCEL_DLPFCFG;
}

void COPTER_settings::set_ICM20948_ACCEL_DLPFCFG(const uint8_t ICM20948_ACCEL_DLPFCFG)
{
	const uint8_t last_ICM20948_ACCEL_DLPFCFG = m_data_3.m_ICM20948_ACCEL_DLPFCFG;
	m_data_3.m_ICM20948_ACCEL_DLPFCFG = ICM20948_ACCEL_DLPFCFG;
	correct_ICM20948_ACCEL_DLPFCFG();
	const bool changed = m_data_3.m_ICM20948_ACCEL_DLPFCFG != last_ICM20948_ACCEL_DLPFCFG;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_SOR_deviation_g() const
{
	return m_data_3.m_IMU_SOR_deviation_g;
}

float COPTER_settings::IMU_SOR_deviation_g_float() const
{
	return float(m_data_3.m_IMU_SOR_deviation_g) / float(IMU::MAXIMAL_SOR_DEVIATION_G);
}

void COPTER_settings::set_IMU_SOR_deviation_g(const uint16_t IMU_SOR_deviation_g)
{
	const uint16_t last_IMU_SOR_deviation_g = m_data_3.m_IMU_SOR_deviation_g;
	m_data_3.m_IMU_SOR_deviation_g = IMU_SOR_deviation_g;
	correct_IMU_SOR_deviation_g();
	const bool changed = m_data_3.m_IMU_SOR_deviation_g != last_IMU_SOR_deviation_g;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_SOR_counts() const
{
	return m_data_3.m_IMU_SOR_counts;
}

void COPTER_settings::set_IMU_SOR_counts(const uint16_t IMU_SOR_counts)
{
	const uint16_t last_IMU_SOR_counts = m_data_3.m_IMU_SOR_counts;
	m_data_3.m_IMU_SOR_counts = IMU_SOR_counts;
	correct_IMU_SOR_counts();
	const bool changed = m_data_3.m_IMU_SOR_counts != last_IMU_SOR_counts;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_K_gyroscope() const
{
	return m_data_3.m_IMU_K_gyroscope;
}

float COPTER_settings::IMU_K_gyroscope_float() const
{
	return float(m_data_3.m_IMU_K_gyroscope) / float(IMU::MAXIMAL_K_GYROSCOPE);
}

void COPTER_settings::set_IMU_K_gyroscope(const uint16_t IMU_K_gyroscope)
{
	const uint16_t last_IMU_K_gyroscope = m_data_3.m_IMU_K_gyroscope;
	m_data_3.m_IMU_K_gyroscope = IMU_K_gyroscope;
	correct_IMU_K_gyroscope();
	const bool changed = m_data_3.m_IMU_K_gyroscope != last_IMU_K_gyroscope;
	set_changed(changed);
}

uint8_t COPTER_settings::calmag_degrees_1() const
{
	return m_data_3.m_calmag_degrees_1;
}

void COPTER_settings::set_calmag_degrees_1(const uint8_t calmag_degrees_1)
{
	const uint8_t last_calmag_degrees_1 = m_data_3.m_calmag_degrees_1;
	m_data_3.m_calmag_degrees_1 = calmag_degrees_1;
	correct_calmag_degrees_1();
	const bool changed = m_data_3.m_calmag_degrees_1 != last_calmag_degrees_1;
	set_changed(changed);
}

uint8_t COPTER_settings::calmag_degrees_2() const
{
	return m_data_3.m_calmag_degrees_2;
}

void COPTER_settings::set_calmag_degrees_2(const uint8_t calmag_degrees_2)
{
	const uint8_t last_calmag_degrees_2 = m_data_3.m_calmag_degrees_2;
	m_data_3.m_calmag_degrees_2 = calmag_degrees_2;
	correct_calmag_degrees_2();
	const bool changed = m_data_3.m_calmag_degrees_2 != last_calmag_degrees_2;
	set_changed(changed);
}

uint16_t COPTER_settings::calmag_vectors() const
{
	return m_data_3.m_calmag_vectors;
}

void COPTER_settings::set_calmag_vectors(const uint16_t calmag_vectors)
{
	const uint16_t last_calmag_vectors = m_data_3.m_calmag_vectors;
	m_data_3.m_calmag_vectors = calmag_vectors;
	correct_calmag_vectors();
	const bool changed = m_data_3.m_calmag_vectors != last_calmag_vectors;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_x() const
{
	return m_data_3.m_calmag_offset_x;
}

void COPTER_settings::set_calmag_offset_x(const float calmag_offset_x)
{
	const float last_calmag_offset_x = m_data_3.m_calmag_offset_x;
	m_data_3.m_calmag_offset_x = calmag_offset_x;
	const bool changed = m_data_3.m_calmag_offset_x != last_calmag_offset_x;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_y() const
{
	return m_data_3.m_calmag_offset_y;
}

void COPTER_settings::set_calmag_offset_y(const float calmag_offset_y)
{
	const float last_calmag_offset_y = m_data_3.m_calmag_offset_y;
	m_data_3.m_calmag_offset_y = calmag_offset_y;
	const bool changed = m_data_3.m_calmag_offset_y != last_calmag_offset_y;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_z() const
{
	return m_data_3.m_calmag_offset_z;
}

void COPTER_settings::set_calmag_offset_z(const float calmag_offset_z)
{
	const float last_calmag_offset_z = m_data_3.m_calmag_offset_z;
	m_data_3.m_calmag_offset_z = calmag_offset_z;
	const bool changed = m_data_3.m_calmag_offset_z != last_calmag_offset_z;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_x() const
{
	return m_data_3.m_calmag_gain_x;
}

void COPTER_settings::set_calmag_gain_x(const float calmag_gain_x)
{
	const float last_calmag_gain_x = m_data_3.m_calmag_gain_x;
	m_data_3.m_calmag_gain_x = calmag_gain_x;
	correct_calmag_gain_x();
	const bool changed = m_data_3.m_calmag_gain_x != last_calmag_gain_x;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_y() const
{
	return m_data_3.m_calmag_gain_y;
}

void COPTER_settings::set_calmag_gain_y(const float calmag_gain_y)
{
	const float last_calmag_gain_y = m_data_3.m_calmag_gain_y;
	m_data_3.m_calmag_gain_y = calmag_gain_y;
	correct_calmag_gain_y();
	const bool changed = m_data_3.m_calmag_gain_y != last_calmag_gain_y;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_z() const
{
	return m_data_3.m_calmag_gain_z;
}

void COPTER_settings::set_calmag_gain_z(const float calmag_gain_z)
{
	const float last_calmag_gain_z = m_data_3.m_calmag_gain_z;
	m_data_3.m_calmag_gain_z = calmag_gain_z;
	correct_calmag_gain_z();
	const bool changed = m_data_3.m_calmag_gain_z != last_calmag_gain_z;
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
