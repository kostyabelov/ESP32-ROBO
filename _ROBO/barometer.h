#pragma once

#include <cstdint>

class ROBO_barometer
{
	private:
		static constexpr auto __mmHg_per_Pa = 0.0075;
		static constexpr auto __altitude_1 = 44330;
		static constexpr auto __altitude_2 = 5.255;
		static constexpr auto __QNE = 101325;
		int32_t _take_off_point_altitude = {0};
		int32_t _QFE = {0};
		int32_t _QNH = {0};
	public:
		virtual void initialize() = 0;
		virtual float get_pressure() const = 0;
		virtual float get_temperature() const = 0;
		virtual void measure() = 0;
		float get_altitude(const uint32_t pressure_0 = __QNE) const;
		float get_altitude_QFE() const;
		float get_altitude_QNH() const;
		float get_pressure_mmHg() const;
		uint32_t get_QFE() const;
		uint32_t get_QNE() const;
		uint32_t get_QNH() const;
		int32_t get_take_off_point_altitude() const;
		void set_take_off_point_altitude(const int32_t take_off_point_altitude);
		void set_QFE(const int32_t QFE);
		void set_QNH(const int32_t QNH);
};
