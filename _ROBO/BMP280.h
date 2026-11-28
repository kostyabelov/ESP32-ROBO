#pragma once

#include "std.h"
#include "I2C.h"
#include "thread.h"
#include "settings.h"

class ROBO_BMP280: public ROBO_thread
{
	public:
		struct __CTRL_MEAS
		{
			static constexpr auto OSRS_P_0		= 0b00000000;
			static constexpr auto OSRS_P_1		= 0b00000100;
			static constexpr auto OSRS_P_2		= 0b00001000;
			static constexpr auto OSRS_P_4		= 0b00001100;
			static constexpr auto OSRS_P_8		= 0b00010000;
			static constexpr auto OSRS_P_16		= 0b00010100;
			static constexpr auto OSRS_T_0		= 0b00000000;
			static constexpr auto OSRS_T_1		= 0b00100000;
			static constexpr auto OSRS_T_2		= 0b01000000;
			static constexpr auto OSRS_T_4		= 0b01100000;
			static constexpr auto OSRS_T_8		= 0b10000000;
			static constexpr auto OSRS_T_16		= 0b10100000;
			static constexpr auto MODE_SLEEP	= 0b00000000;
			static constexpr auto MODE_FORCED	= 0b00000001;
			static constexpr auto MODE_NORMAL	= 0b00000011;
		};
		struct __CONFIG
		{
			static constexpr auto T_SB_0_5		= 0b00000000;
			static constexpr auto T_SB_62_5		= 0b00100000;
			static constexpr auto T_SB_125		= 0b01000000;
			static constexpr auto T_SB_250		= 0b01100000;
			static constexpr auto T_SB_500		= 0b10000000;
			static constexpr auto T_SB_1000		= 0b10100000;
			static constexpr auto T_SB_2000		= 0b11000000;
			static constexpr auto T_SB_4000		= 0b11100000;
			static constexpr auto FILTER_OFF 	= 0b00000000;
			static constexpr auto FILTER_x2		= 0b00000100;
			static constexpr auto FILTER_x4		= 0b00001000;
			static constexpr auto FILTER_x8		= 0b00001100;
			static constexpr auto FILTER_x16	= 0b00010000;
			static constexpr auto SPI3W_EN		= 0b00000001;
		};
	private:
		static constexpr auto __TAG = "ROBO_BMP280";
		static constexpr ROBO_I2C::__type_address __address = ROBO_I2C::__address::BMP280;
		static constexpr auto __mmHg_per_Pa = 0.0075;
		static constexpr int32_t __skipped_measurement = 0x80000;
		static constexpr uint8_t __mode_mask = 0x03;
		static constexpr uint8_t __chip_id = 0x58;
		static constexpr uint8_t __im_update_mask = 0x01;
		/* PA
		static constexpr const float __pressure_altitude_DLPF_K = 0.99;
		*/
		struct __REGISTERS
		{
			static constexpr auto CHIP_ID		= 0xD0;
			static constexpr auto STATUS		= 0xF3;
			static constexpr auto CTRL_MEAS		= 0xF4;
			static constexpr auto CONFIG		= 0xF5;
			static constexpr auto PRESS_MSB		= 0xF7;
			static constexpr auto PRESS_LSB		= 0xF8;
			static constexpr auto PRESS_xLSB	= 0xF9;
			static constexpr auto TEMP_MSB		= 0xFA;
			static constexpr auto TEMP_LSB		= 0xFB;
			static constexpr auto TEMP_xLSB		= 0xFC;
			static constexpr auto DIG_T1		= 0x88;
			static constexpr auto DIG_T2		= 0x8A;
			static constexpr auto DIG_T3		= 0x8C;
			static constexpr auto DIG_P1		= 0x8E;
			static constexpr auto DIG_P2		= 0x90;
			static constexpr auto DIG_P3		= 0x92;
			static constexpr auto DIG_P4		= 0x94;
			static constexpr auto DIG_P5		= 0x96;
			static constexpr auto DIG_P6		= 0x98;
			static constexpr auto DIG_P7		= 0x9A;
			static constexpr auto DIG_P8		= 0x9C;
			static constexpr auto DIG_P9		= 0x9E;
			static constexpr auto RESERVED		= 0xA0;
		};
		struct
		{
			uint8_t _CTRL_MEAS{__CTRL_MEAS::OSRS_T_16 | __CTRL_MEAS::OSRS_P_16 | __CTRL_MEAS::MODE_NORMAL};
			uint8_t _CONFIG{0x0};
		} _defaults;
		ROBO_I2C::__type_device _device{};
		/* PA
		float _pressure_altitude_DLPF{NAN};
		*/
		struct
		{
			uint16_t _DIG_T1{};
			int16_t _DIG_T2{};
			int16_t _DIG_T3{};
			uint16_t _DIG_P1{};
			int16_t _DIG_P2{};
			int16_t _DIG_P3{};
			int16_t _DIG_P4{};
			int16_t _DIG_P5{};
			int16_t _DIG_P6{};
			int16_t _DIG_P7{};
			int16_t _DIG_P8{};
			int16_t _DIG_P9{};
		} _calibration;
		__type_float_optional _temperature{std::nullopt};
		__type_float_optional _pressure{std::nullopt};
		bool _calibration_read{false};
		esp_err_t read_calibration();
		void reset();
	public:
		bool detect();
		inline __type_float_optional pressure() const
		{
			return _pressure;
		}
		/* PA
		inline float pressure_altitude() const
		{
			return 44307.69396 * (1.0 - pow(_pressure / 101325.0, 0.190284));
		}
		inline float pressure_altitude_DLPF() const
		{
			return _pressure_altitude_DLPF;
		}
		*/
		inline __type_float_optional pressure_mmHg() const
		{
			return _pressure ? __type_float_optional(*_pressure * __mmHg_per_Pa) : std::nullopt;
		}
		inline __type_float_optional temperature() const
		{
			return _temperature;
		}
		inline void set_CONFIG(const uint8_t byte)
		{
			if (_defaults._CONFIG != byte)
			{
				_defaults._CONFIG = byte;
				_calibration_read = false;
			}
		}

		inline void set_CTRL_MEAS(const uint8_t byte)
		{
			if (_defaults._CTRL_MEAS != byte)
			{
				_defaults._CTRL_MEAS = byte;
				_calibration_read = false;
			}
		}
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_BMP280(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
