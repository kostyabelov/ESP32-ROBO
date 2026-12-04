#include "barometer.h"
#include <cmath>

float ROBO_barometer::get_altitude(const uint32_t pressure_0) const
{
	return ALTITUDE_1 * (1 - std::pow(static_cast<float>(get_pressure()) / pressure_0, 1 / ALTITUDE_2));
}

float ROBO_barometer::get_altitude_QFE() const
{
	return get_altitude(QFE_);
}

float ROBO_barometer::get_altitude_QNH() const
{
	return get_altitude(QNH_);
}

float ROBO_barometer::get_pressure_mmHg() const
{
	return get_pressure() * MM_HG_PER_PA;
}

uint32_t ROBO_barometer::get_QFE() const
{
	return QFE_;
}

uint32_t ROBO_barometer::get_QNE() const
{
	return QNE;
}

uint32_t ROBO_barometer::get_QNH() const
{
	return QNH_;
}

int32_t ROBO_barometer::get_take_off_point_altitude() const
{
	return take_off_point_altitude_;
}

void ROBO_barometer::set_take_off_point_altitude(const int32_t take_off_point_altitude)
{
	take_off_point_altitude_ = take_off_point_altitude;
}

void ROBO_barometer::set_QFE(const int32_t QFE)
{
	QFE_ = QFE;
	if (QFE_ == 0)
	{
		QFE_ = get_pressure();
	}
}

void ROBO_barometer::set_QNH(const int32_t QNH)
{
	QNH_ = QNH;
	if (QNH_ == 0)
	{
		QNH_ = static_cast<float>(get_pressure()) / std::pow(1 - (static_cast<float>(take_off_point_altitude_) / ALTITUDE_1), ALTITUDE_2);
	}
}
