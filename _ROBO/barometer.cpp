#include "barometer.h"
#include <cmath>

float ROBO_barometer::get_altitude(const uint32_t pressure_0) const
{
	return __altitude_1 * (1 - std::pow(static_cast<float>(get_pressure()) / pressure_0, 1 / __altitude_2));
}

float ROBO_barometer::get_altitude_QFE() const
{
	return get_altitude(_QFE);
}

float ROBO_barometer::get_altitude_QNH() const
{
	return get_altitude(_QNH);
}

float ROBO_barometer::get_pressure_mmHg() const
{
	return get_pressure() * __mmHg_per_Pa;
}

uint32_t ROBO_barometer::get_QFE() const
{
	return _QFE;
}

uint32_t ROBO_barometer::get_QNE() const
{
	return __QNE;
}

uint32_t ROBO_barometer::get_QNH() const
{
	return _QNH;
}

int32_t ROBO_barometer::get_take_off_point_altitude() const
{
	return _take_off_point_altitude;
}

void ROBO_barometer::set_take_off_point_altitude(const int32_t take_off_point_altitude)
{
	_take_off_point_altitude = take_off_point_altitude;
}

void ROBO_barometer::set_QFE(const int32_t QFE)
{
	_QFE = QFE;
	if (_QFE == 0)
	{
		_QFE = get_pressure();
	}
}

void ROBO_barometer::set_QNH(const int32_t QNH)
{
	_QNH = QNH;
	if (_QNH == 0)
	{
		_QNH = static_cast<float>(get_pressure()) / std::pow(1 - (static_cast<float>(_take_off_point_altitude) / __altitude_1), __altitude_2);
	}
}
