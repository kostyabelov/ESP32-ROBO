#include "settings.h"

void COPTER_settings::correct_ICM20948_SMPLRT_DIV()
{
	if (data_3_.ICM20948_SMPLRT_DIV_ < ICM20948::MINIMAL_SMPLRT_DIV)
	{
		data_3_.ICM20948_SMPLRT_DIV_ = ICM20948::MINIMAL_SMPLRT_DIV;
	}
	if (data_3_.ICM20948_SMPLRT_DIV_ > ICM20948::MAXIMAL_SMPLRT_DIV)
	{
		data_3_.ICM20948_SMPLRT_DIV_ = ICM20948::MAXIMAL_SMPLRT_DIV;
	}
}

void COPTER_settings::correct_ICM20948_GYRO_FS()
{
	if (data_3_.ICM20948_GYRO_FS_ < ICM20948::MINIMAL_GYRO_FS)
	{
		data_3_.ICM20948_GYRO_FS_ = ICM20948::MINIMAL_GYRO_FS;
	}
	if (data_3_.ICM20948_GYRO_FS_ > ICM20948::MAXIMAL_GYRO_FS)
	{
		data_3_.ICM20948_GYRO_FS_ = ICM20948::MAXIMAL_GYRO_FS;
	}
}

void COPTER_settings::correct_ICM20948_GYRO_DLPFCFG()
{
	if (data_3_.ICM20948_GYRO_DLPFCFG_ < ICM20948::MINIMAL_GYRO_DLPFCFG)
	{
		data_3_.ICM20948_GYRO_DLPFCFG_ = ICM20948::MINIMAL_GYRO_DLPFCFG;
	}
	if (data_3_.ICM20948_GYRO_DLPFCFG_ > ICM20948::MAXIMAL_GYRO_DLPFCFG)
	{
		data_3_.ICM20948_GYRO_DLPFCFG_ = ICM20948::MAXIMAL_GYRO_DLPFCFG;
	}
}

void COPTER_settings::correct_ICM20948_ACCEL_FS()
{
	if (data_3_.ICM20948_ACCEL_FS_ < ICM20948::MINIMAL_ACCEL_FS)
	{
		data_3_.ICM20948_ACCEL_FS_ = ICM20948::MINIMAL_ACCEL_FS;
	}
	if (data_3_.ICM20948_ACCEL_FS_ > ICM20948::MAXIMAL_ACCEL_FS)
	{
		data_3_.ICM20948_ACCEL_FS_ = ICM20948::MAXIMAL_ACCEL_FS;
	}
}

void COPTER_settings::correct_ICM20948_ACCEL_DLPFCFG()
{
	if (data_3_.ICM20948_ACCEL_DLPFCFG_ < ICM20948::MINIMAL_ACCEL_DLPFCFG)
	{
		data_3_.ICM20948_ACCEL_DLPFCFG_ = ICM20948::MINIMAL_ACCEL_DLPFCFG;
	}
	if (data_3_.ICM20948_ACCEL_DLPFCFG_ > ICM20948::MAXIMAL_ACCEL_DLPFCFG)
	{
		data_3_.ICM20948_ACCEL_DLPFCFG_ = ICM20948::MAXIMAL_ACCEL_DLPFCFG;
	}
}

void COPTER_settings::correct_IMU_SOR_deviation_g()
{
	if (0 == data_3_.IMU_SOR_deviation_g_)
	{
		data_3_.IMU_SOR_deviation_g_ = IMU::DEFAULT_SOR_DEVIATION_G;
	}
	if (data_3_.IMU_SOR_deviation_g_ > IMU::MAXIMAL_SOR_DEVIATION_G)
	{
		data_3_.IMU_SOR_deviation_g_ = IMU::MAXIMAL_SOR_DEVIATION_G;
	}
}

void COPTER_settings::correct_IMU_SOR_counts()
{
	if (0 == data_3_.IMU_SOR_counts_)
	{
		data_3_.IMU_SOR_counts_ = IMU::DEFAULT_SOR_COUNTS;
	}
	if (data_3_.IMU_SOR_counts_ > IMU::MAXIMAL_SOR_COUNTS)
	{
		data_3_.IMU_SOR_counts_ = IMU::MAXIMAL_SOR_COUNTS;
	}
}

void COPTER_settings::correct_IMU_K_gyroscope()
{
	if (0 == data_3_.IMU_K_gyroscope_)
	{
		data_3_.IMU_K_gyroscope_ = IMU::DEFAULT_K_GYROSCOPE;
	}
	if (data_3_.IMU_K_gyroscope_ > IMU::MAXIMAL_K_GYROSCOPE)
	{
		data_3_.IMU_K_gyroscope_ = IMU::MAXIMAL_K_GYROSCOPE;
	}
}

void COPTER_settings::correct_calmag_degrees_1()
{
	if (0 == data_3_.calmag_degrees_1_)
	{
		data_3_.calmag_degrees_1_ = CALMAG::DEFAULT_DEGREES_1;
	}
	if (data_3_.calmag_degrees_1_ > CALMAG::MAXIMAL_DEGREES)
	{
		data_3_.calmag_degrees_1_ = CALMAG::MAXIMAL_DEGREES;
	}
	if (data_3_.calmag_degrees_2_ < data_3_.calmag_degrees_1_)
	{
		if (0 == data_3_.calmag_degrees_2_)
		{
			data_3_.calmag_degrees_2_ = CALMAG::DEFAULT_DEGREES_2;
		}
		else
		{
			data_3_.calmag_degrees_2_ = data_3_.calmag_degrees_1_;
		}
	}
}

void COPTER_settings::correct_calmag_degrees_2()
{
	if (0 == data_3_.calmag_degrees_2_)
	{
		data_3_.calmag_degrees_2_ = CALMAG::DEFAULT_DEGREES_2;
	}
	if (data_3_.calmag_degrees_2_ > CALMAG::MAXIMAL_DEGREES)
	{
		data_3_.calmag_degrees_2_ = CALMAG::MAXIMAL_DEGREES;
	}
	if (data_3_.calmag_degrees_1_ > data_3_.calmag_degrees_2_)
	{
		data_3_.calmag_degrees_1_ = data_3_.calmag_degrees_2_;
	}
}

void COPTER_settings::correct_calmag_vectors()
{
	if (0 == data_3_.calmag_vectors_)
	{
		data_3_.calmag_vectors_ = CALMAG::DEFAULT_VECTORS;
	}
	if (data_3_.calmag_vectors_ < CALMAG::MINIMAL_VECTORS)
	{
		data_3_.calmag_vectors_ = CALMAG::MINIMAL_VECTORS;
	}
	if (data_3_.calmag_vectors_ > CALMAG::MAXIMAL_VECTORS)
	{
		data_3_.calmag_vectors_ = CALMAG::MAXIMAL_VECTORS;
	}
}

void COPTER_settings::correct_calmag_gain_x()
{
	if (0.0 == data_3_.calmag_gain_x_)
	{
		data_3_.calmag_gain_x_ = CALMAG::DEFAULT_GAIN;
	}
}

void COPTER_settings::correct_calmag_gain_y()
{
	if (0.0 == data_3_.calmag_gain_y_)
	{
		data_3_.calmag_gain_y_ = CALMAG::DEFAULT_GAIN;
	}
}

void COPTER_settings::correct_calmag_gain_z()
{
	if (0.0 == data_3_.calmag_gain_z_)
	{
		data_3_.calmag_gain_z_ = CALMAG::DEFAULT_GAIN;
	}
}

bool COPTER_settings::ICM20948_FCHOICE() const
{
	return data_3_.ICM20948_FCHOICE_;
}

void COPTER_settings::set_ICM20948_FCHOICE(const bool ICM20948_FCHOICE)
{
	const bool last_ICM20948_FCHOICE = data_3_.ICM20948_FCHOICE_;
	data_3_.ICM20948_FCHOICE_ = ICM20948_FCHOICE;
	const bool changed = data_3_.ICM20948_FCHOICE_ != last_ICM20948_FCHOICE;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_SMPLRT_DIV() const
{
	return data_3_.ICM20948_SMPLRT_DIV_;
}

void COPTER_settings::set_ICM20948_SMPLRT_DIV(const uint8_t ICM20948_SMPLRT_DIV)
{
	const uint8_t last_ICM20948_SMPLRT_DIV = data_3_.ICM20948_SMPLRT_DIV_;
	data_3_.ICM20948_SMPLRT_DIV_ = ICM20948_SMPLRT_DIV;
	correct_ICM20948_SMPLRT_DIV();
	const bool changed = data_3_.ICM20948_SMPLRT_DIV_ != last_ICM20948_SMPLRT_DIV;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_GYRO_FS() const
{
	return data_3_.ICM20948_GYRO_FS_;
}

void COPTER_settings::set_ICM20948_GYRO_FS(const uint8_t ICM20948_GYRO_FS)
{
	const uint8_t last_ICM20948_GYRO_FS = data_3_.ICM20948_GYRO_FS_;
	data_3_.ICM20948_GYRO_FS_ = ICM20948_GYRO_FS;
	correct_ICM20948_GYRO_FS();
	const bool changed = data_3_.ICM20948_GYRO_FS_ != last_ICM20948_GYRO_FS;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_GYRO_DLPFCFG() const
{
	return data_3_.ICM20948_GYRO_DLPFCFG_;
}

void COPTER_settings::set_ICM20948_GYRO_DLPFCFG(const uint8_t ICM20948_GYRO_DLPFCFG)
{
	const uint8_t last_ICM20948_GYRO_DLPFCFG = data_3_.ICM20948_GYRO_DLPFCFG_;
	data_3_.ICM20948_GYRO_DLPFCFG_ = ICM20948_GYRO_DLPFCFG;
	correct_ICM20948_GYRO_DLPFCFG();
	const bool changed = data_3_.ICM20948_GYRO_DLPFCFG_ != last_ICM20948_GYRO_DLPFCFG;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_ACCEL_FS() const
{
	return data_3_.ICM20948_ACCEL_FS_;
}

void COPTER_settings::set_ICM20948_ACCEL_FS(const uint8_t ICM20948_ACCEL_FS)
{
	const uint8_t last_ICM20948_ACCEL_FS = data_3_.ICM20948_ACCEL_FS_;
	data_3_.ICM20948_ACCEL_FS_ = ICM20948_ACCEL_FS;
	correct_ICM20948_ACCEL_FS();
	const bool changed = data_3_.ICM20948_ACCEL_FS_ != last_ICM20948_ACCEL_FS;
	set_changed(changed);
}

uint8_t COPTER_settings::ICM20948_ACCEL_DLPFCFG() const
{
	return data_3_.ICM20948_ACCEL_DLPFCFG_;
}

void COPTER_settings::set_ICM20948_ACCEL_DLPFCFG(const uint8_t ICM20948_ACCEL_DLPFCFG)
{
	const uint8_t last_ICM20948_ACCEL_DLPFCFG = data_3_.ICM20948_ACCEL_DLPFCFG_;
	data_3_.ICM20948_ACCEL_DLPFCFG_ = ICM20948_ACCEL_DLPFCFG;
	correct_ICM20948_ACCEL_DLPFCFG();
	const bool changed = data_3_.ICM20948_ACCEL_DLPFCFG_ != last_ICM20948_ACCEL_DLPFCFG;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_SOR_deviation_g() const
{
	return data_3_.IMU_SOR_deviation_g_;
}

float COPTER_settings::IMU_SOR_deviation_g_float() const
{
	return float(data_3_.IMU_SOR_deviation_g_) / float(IMU::MAXIMAL_SOR_DEVIATION_G);
}

void COPTER_settings::set_IMU_SOR_deviation_g(const uint16_t IMU_SOR_deviation_g)
{
	const uint16_t last_IMU_SOR_deviation_g = data_3_.IMU_SOR_deviation_g_;
	data_3_.IMU_SOR_deviation_g_ = IMU_SOR_deviation_g;
	correct_IMU_SOR_deviation_g();
	const bool changed = data_3_.IMU_SOR_deviation_g_ != last_IMU_SOR_deviation_g;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_SOR_counts() const
{
	return data_3_.IMU_SOR_counts_;
}

void COPTER_settings::set_IMU_SOR_counts(const uint16_t IMU_SOR_counts)
{
	const uint16_t last_IMU_SOR_counts = data_3_.IMU_SOR_counts_;
	data_3_.IMU_SOR_counts_ = IMU_SOR_counts;
	correct_IMU_SOR_counts();
	const bool changed = data_3_.IMU_SOR_counts_ != last_IMU_SOR_counts;
	set_changed(changed);
}

uint16_t COPTER_settings::IMU_K_gyroscope() const
{
	return data_3_.IMU_K_gyroscope_;
}

float COPTER_settings::IMU_K_gyroscope_float() const
{
	return float(data_3_.IMU_K_gyroscope_) / float(IMU::MAXIMAL_K_GYROSCOPE);
}

void COPTER_settings::set_IMU_K_gyroscope(const uint16_t IMU_K_gyroscope)
{
	const uint16_t last_IMU_K_gyroscope = data_3_.IMU_K_gyroscope_;
	data_3_.IMU_K_gyroscope_ = IMU_K_gyroscope;
	correct_IMU_K_gyroscope();
	const bool changed = data_3_.IMU_K_gyroscope_ != last_IMU_K_gyroscope;
	set_changed(changed);
}

uint8_t COPTER_settings::calmag_degrees_1() const
{
	return data_3_.calmag_degrees_1_;
}

void COPTER_settings::set_calmag_degrees_1(const uint8_t calmag_degrees_1)
{
	const uint8_t last_calmag_degrees_1 = data_3_.calmag_degrees_1_;
	data_3_.calmag_degrees_1_ = calmag_degrees_1;
	correct_calmag_degrees_1();
	const bool changed = data_3_.calmag_degrees_1_ != last_calmag_degrees_1;
	set_changed(changed);
}

uint8_t COPTER_settings::calmag_degrees_2() const
{
	return data_3_.calmag_degrees_2_;
}

void COPTER_settings::set_calmag_degrees_2(const uint8_t calmag_degrees_2)
{
	const uint8_t last_calmag_degrees_2 = data_3_.calmag_degrees_2_;
	data_3_.calmag_degrees_2_ = calmag_degrees_2;
	correct_calmag_degrees_2();
	const bool changed = data_3_.calmag_degrees_2_ != last_calmag_degrees_2;
	set_changed(changed);
}

uint16_t COPTER_settings::calmag_vectors() const
{
	return data_3_.calmag_vectors_;
}

void COPTER_settings::set_calmag_vectors(const uint16_t calmag_vectors)
{
	const uint16_t last_calmag_vectors = data_3_.calmag_vectors_;
	data_3_.calmag_vectors_ = calmag_vectors;
	correct_calmag_vectors();
	const bool changed = data_3_.calmag_vectors_ != last_calmag_vectors;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_x() const
{
	return data_3_.calmag_offset_x_;
}

void COPTER_settings::set_calmag_offset_x(const float calmag_offset_x)
{
	const float last_calmag_offset_x = data_3_.calmag_offset_x_;
	data_3_.calmag_offset_x_ = calmag_offset_x;
	const bool changed = data_3_.calmag_offset_x_ != last_calmag_offset_x;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_y() const
{
	return data_3_.calmag_offset_y_;
}

void COPTER_settings::set_calmag_offset_y(const float calmag_offset_y)
{
	const float last_calmag_offset_y = data_3_.calmag_offset_y_;
	data_3_.calmag_offset_y_ = calmag_offset_y;
	const bool changed = data_3_.calmag_offset_y_ != last_calmag_offset_y;
	set_changed(changed);
}

float COPTER_settings::calmag_offset_z() const
{
	return data_3_.calmag_offset_z_;
}

void COPTER_settings::set_calmag_offset_z(const float calmag_offset_z)
{
	const float last_calmag_offset_z = data_3_.calmag_offset_z_;
	data_3_.calmag_offset_z_ = calmag_offset_z;
	const bool changed = data_3_.calmag_offset_z_ != last_calmag_offset_z;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_x() const
{
	return data_3_.calmag_gain_x_;
}

void COPTER_settings::set_calmag_gain_x(const float calmag_gain_x)
{
	const float last_calmag_gain_x = data_3_.calmag_gain_x_;
	data_3_.calmag_gain_x_ = calmag_gain_x;
	correct_calmag_gain_x();
	const bool changed = data_3_.calmag_gain_x_ != last_calmag_gain_x;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_y() const
{
	return data_3_.calmag_gain_y_;
}

void COPTER_settings::set_calmag_gain_y(const float calmag_gain_y)
{
	const float last_calmag_gain_y = data_3_.calmag_gain_y_;
	data_3_.calmag_gain_y_ = calmag_gain_y;
	correct_calmag_gain_y();
	const bool changed = data_3_.calmag_gain_y_ != last_calmag_gain_y;
	set_changed(changed);
}

float COPTER_settings::calmag_gain_z() const
{
	return data_3_.calmag_gain_z_;
}

void COPTER_settings::set_calmag_gain_z(const float calmag_gain_z)
{
	const float last_calmag_gain_z = data_3_.calmag_gain_z_;
	data_3_.calmag_gain_z_ = calmag_gain_z;
	correct_calmag_gain_z();
	const bool changed = data_3_.calmag_gain_z_ != last_calmag_gain_z;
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
