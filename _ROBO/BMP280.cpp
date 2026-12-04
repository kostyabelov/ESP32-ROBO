#include "BMP280.h"

void ROBO_BMP280::reset()
{
	temperature_ = std::nullopt;
	pressure_ = std::nullopt;
	reset_event();
	set_ready();
}

esp_err_t ROBO_BMP280::read_calibration()
{
	if (!detect())
	{
		return ESP_FAIL;
	}
	if (!calibration_read_)
	{
		uint8_t chip_id = 0;
		esp_err_t err = ROBO_I2C::register_read_byte(device_, REGISTERS::CHIP_ID, chip_id);
		if (err != ESP_OK)
		{
			return err;
		}
		/*
		if (chip_id != __chip_id)
		{
			return ESP_ERR_INVALID_RESPONSE;
		}
		*/
		uint8_t ctrl_meas = 0;
		err = ROBO_I2C::register_read_byte(device_, REGISTERS::CTRL_MEAS, ctrl_meas);
		if (err != ESP_OK)
		{
			return err;
		}
		if ((ctrl_meas & MODE_MASK) != CTRL_MEAS::MODE_SLEEP)
		{
			const auto sleep_ctrl = static_cast<uint8_t>(ctrl_meas & ~MODE_MASK);
			err = ROBO_I2C::register_write_byte(device_, REGISTERS::CTRL_MEAS, sleep_ctrl);
			return err == ESP_OK ? ESP_ERR_INVALID_STATE : err;
		}
		uint8_t status = 0;
		err = ROBO_I2C::register_read_byte(device_, REGISTERS::STATUS, status);
		if (err != ESP_OK)
		{
			return err;
		}
		if ((status & IM_UPDATE_MASK) != 0)
		{
			return ESP_ERR_INVALID_STATE;
		}
		err = ROBO_I2C::register_write_byte(device_, REGISTERS::CONFIG, defaults_.CONFIG_);
		if (err != ESP_OK)
		{
			return err;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_T1, calibration_.DIG_T1_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_T2, calibration_.DIG_T2_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_T3, calibration_.DIG_T3_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P1, calibration_.DIG_P1_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P2, calibration_.DIG_P2_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P3, calibration_.DIG_P3_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P4, calibration_.DIG_P4_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P5, calibration_.DIG_P5_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P6, calibration_.DIG_P6_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P7, calibration_.DIG_P7_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P8, calibration_.DIG_P8_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		if (ROBO_I2C::register_read_LSB_MSB(device_, REGISTERS::DIG_P9, calibration_.DIG_P9_) != ESP_OK)
		{
			return ESP_FAIL;
		}
		err = ROBO_I2C::register_write_byte(device_, REGISTERS::CTRL_MEAS, defaults_.CTRL_MEAS_);
		if (err != ESP_OK)
		{
			return err;
		}
		calibration_read_ = true;
	}
	return ESP_OK;
}

bool ROBO_BMP280::detect()
{
	const bool detected = ROBO_I2C::detect(ADDRESS);
	if (!detected)
	{
		calibration_read_ = false;
	}
	return detected;
}

void ROBO_BMP280::process_event()
{
	if (device_ == nullptr)
	{
		if (initialize() != ESP_OK)
		{
			reset();
			return;
		}
	}
	if (read_calibration() != ESP_OK)
	{
		reset();
		return;
	}
	uint8_t data[6];
	if (ROBO_I2C::register_read_data(device_, REGISTERS::PRESS_MSB, data, sizeof(data)) != ESP_OK)
	{
		calibration_read_ = false;
		reset();
		return;
	}
	const int32_t raw_pressure = (static_cast<int32_t>(data[0]) << 12) | (static_cast<int32_t>(data[1]) << 4) | (static_cast<int32_t>(data[2]) >> 4);
	const int32_t raw_temperature = (static_cast<int32_t>(data[3]) << 12) |
		(static_cast<int32_t>(data[4]) << 4) | (static_cast<int32_t>(data[5]) >> 4);
	if (raw_pressure == SKIPPED_MEASUREMENT || raw_temperature == SKIPPED_MEASUREMENT)
	{
		if ((defaults_.CTRL_MEAS_ & MODE_MASK) == CTRL_MEAS::MODE_NORMAL)
		{
			uint8_t ctrl_meas = 0;
			const esp_err_t err = ROBO_I2C::register_read_byte(device_, REGISTERS::CTRL_MEAS, ctrl_meas);
			if (err == ESP_OK && (ctrl_meas & MODE_MASK) == CTRL_MEAS::MODE_SLEEP)
			{
				calibration_read_ = false;
			}
		}
		reset();
		return;
	}
	int32_t t_fine;
	{
		const auto dig_t1 = static_cast<int32_t>(calibration_.DIG_T1_);
		const int32_t delta = (raw_temperature >> 4) - dig_t1;
		const int32_t v1 = static_cast<int32_t>(((static_cast<int64_t>((raw_temperature >> 3) - (dig_t1 << 1)) *
		static_cast<int64_t>(calibration_.DIG_T2_)) >> 11));
		const int32_t v2 = static_cast<int32_t>((((static_cast<int64_t>(delta) * delta) >> 12) * static_cast<int64_t>(calibration_.DIG_T3_)) >> 14);
		t_fine = v1 + v2;
		temperature_ = t_fine / 5120.0;
	}
	{
		int64_t p;
		int64_t v1 = static_cast<int64_t>(t_fine) - 128000;
		int64_t v2 = v1 * v1 * static_cast<int64_t>(calibration_.DIG_P6_);
		v2 = v2 + ((v1 * static_cast<int64_t>(calibration_.DIG_P5_)) << 17);
		v2 = v2 + ((static_cast<int64_t>(calibration_.DIG_P4_)) << 35);
		v1 = ((v1 * v1 * static_cast<int64_t>(calibration_.DIG_P3_)) >> 8) + ((v1 * static_cast<int64_t>(calibration_.DIG_P2_)) << 12);
		v1 = (((int64_t{1} << 47) + v1)) * (static_cast<int64_t>(calibration_.DIG_P1_)) >> 33;
		if (v1 == 0)
		{
			pressure_ = std::nullopt;
		}
		else
		{
			p = 1048576 - raw_pressure;
			p = (((p << 31) - v2) * 3125) / v1;
			v1 = ((static_cast<int64_t>(calibration_.DIG_P9_)) * (p >> 13) * (p >> 13)) >> 25;
			v2 = ((static_cast<int64_t>(calibration_.DIG_P8_)) * p) >> 19;
			p = ((p + v1 + v2) >> 8) + ((static_cast<int64_t>(calibration_.DIG_P7_)) << 4);
			pressure_ = p / 256.0;
		}
	}
	reset_event();
	set_ready();
}

esp_err_t ROBO_BMP280::initialize()
{
	if (device_ == nullptr)
	{
		const esp_err_t err = ROBO_I2C::device(ADDRESS, device_);
		if (err != ESP_OK)
		{
			return err;
		}
	}
	return read_calibration();
}

/* PA
void ROBO_BMP280::process_event()
{
	measure();
	if (std::isnan(_pressure_altitude_DLPF))
	{
		_pressure_altitude_DLPF = pressure_altitude();
	}
	else
	{
		_pressure_altitude_DLPF = _pressure_altitude_DLPF * PRESSURE_ALTITUDE_DLPF_K + pressure_altitude() * (1.0 - PRESSURE_ALTITUDE_DLPF_K);
	}
}
*/
