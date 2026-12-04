#pragma once

#include "std.h"
#include "I2C.h"
#include "thread.h"
#include "settings.h"

class ROBO_BMP280: public ROBO_thread
{
	public:
		struct CTRL_MEAS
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
		struct CONFIG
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
			static constexpr auto FILTER_X2		= 0b00000100;
			static constexpr auto FILTER_X4		= 0b00001000;
			static constexpr auto FILTER_X8		= 0b00001100;
			static constexpr auto FILTER_X16	= 0b00010000;
			static constexpr auto SPI3W_EN		= 0b00000001;
		};
	private:
		static constexpr auto TAG = "ROBO_BMP280";
		static constexpr ROBO_I2C::address_t ADDRESS = ROBO_I2C::ADDRESS::BMP280;
		static constexpr auto MM_HG_PER_PA = 0.0075;
		static constexpr int32_t SKIPPED_MEASUREMENT = 0x80000;
		static constexpr uint8_t MODE_MASK = 0x03;
		static constexpr uint8_t CHIP_ID = 0x58;
		static constexpr uint8_t IM_UPDATE_MASK = 0x01;
		/* PA
		static constexpr const float PRESSURE_ALTITUDE_DLPF_K = 0.99;
		*/
		struct REGISTERS
		{
			static constexpr auto CHIP_ID		= 0xD0;
			static constexpr auto STATUS		= 0xF3;
			static constexpr auto CTRL_MEAS		= 0xF4;
			static constexpr auto CONFIG		= 0xF5;
			static constexpr auto PRESS_MSB		= 0xF7;
			static constexpr auto PRESS_LSB		= 0xF8;
			static constexpr auto PRESS_X_LSB	= 0xF9;
			static constexpr auto TEMP_MSB		= 0xFA;
			static constexpr auto TEMP_LSB		= 0xFB;
			static constexpr auto TEMP_X_LSB		= 0xFC;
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
			uint8_t m_CTRL_MEAS{CTRL_MEAS::OSRS_T_16 | CTRL_MEAS::OSRS_P_16 | CTRL_MEAS::MODE_NORMAL};
			uint8_t m_CONFIG{0x0};
		} m_defaults;
		ROBO_I2C::device_t m_device{};
		/* PA
		float m_pressure_altitude_DLPF{NAN};
		*/
		struct
		{
			uint16_t m_DIG_T1{};
			int16_t m_DIG_T2{};
			int16_t m_DIG_T3{};
			uint16_t m_DIG_P1{};
			int16_t m_DIG_P2{};
			int16_t m_DIG_P3{};
			int16_t m_DIG_P4{};
			int16_t m_DIG_P5{};
			int16_t m_DIG_P6{};
			int16_t m_DIG_P7{};
			int16_t m_DIG_P8{};
			int16_t m_DIG_P9{};
		} m_calibration;
		float_optional_t m_temperature{std::nullopt};
		float_optional_t m_pressure{std::nullopt};
		bool m_calibration_read{false};
		esp_err_t read_calibration();
		void reset();
	public:
		bool detect();
		inline float_optional_t pressure() const
		{
			return m_pressure;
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
		inline float_optional_t pressure_mmHg() const
		{
			return m_pressure ? float_optional_t(*m_pressure * MM_HG_PER_PA) : std::nullopt;
		}
		inline float_optional_t temperature() const
		{
			return m_temperature;
		}
		inline void set_CONFIG(const uint8_t byte)
		{
			if (m_defaults.m_CONFIG != byte)
			{
				m_defaults.m_CONFIG = byte;
				m_calibration_read = false;
			}
		}

		inline void set_CTRL_MEAS(const uint8_t byte)
		{
			if (m_defaults.m_CTRL_MEAS != byte)
			{
				m_defaults.m_CTRL_MEAS = byte;
				m_calibration_read = false;
			}
		}
		esp_err_t initialize() override;
		void process_event() override;
		ROBO_BMP280(ROBO_settings& settings):
			ROBO_thread(settings)
		{}
};
