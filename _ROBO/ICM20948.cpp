#include "ICM20948.h"
#include <esp_log.h>
#include "SPI.h"

gpio_num_t ROBO_ICM20948::_INT_gpio_num{GPIO_NUM_NC};
#if CONFIG_IDF_TARGET_ESP32C3
spi_host_device_t ROBO_ICM20948::_spi_host_device{SPI2_HOST};
#else
spi_host_device_t ROBO_ICM20948::_spi_host_device{SPI3_HOST};
#endif
spi_device_handle_t ROBO_ICM20948::_spi_device_handle{};
TaskHandle_t ROBO_ICM20948::_Notify_Task_Handle{nullptr};

void IRAM_ATTR ROBO_ICM20948::ISR(void* args)
{
	vTaskNotifyGiveFromISR(_Notify_Task_Handle, nullptr);
}

uint8_t ROBO_ICM20948::SPI_register_read(const uint8_t ID)
{
	spi_transaction_t spi_transaction{};
	spi_transaction.flags = SPI_TRANS_USE_TXDATA | SPI_TRANS_USE_RXDATA;
	spi_transaction.length = 16;
	spi_transaction.tx_data[0] = (ID & 0x7f) | 0x80;
	ESP_ERROR_CHECK(spi_device_polling_transmit(_spi_device_handle, &spi_transaction));
	return spi_transaction.rx_data[1];
}

void ROBO_ICM20948::SPI_register_write(const uint8_t ID, const uint8_t value)
{
	spi_transaction_t spi_transaction{};
	spi_transaction.flags = SPI_TRANS_USE_TXDATA | SPI_TRANS_USE_RXDATA;
	spi_transaction.length = 16;
	spi_transaction.tx_data[0] = ID;
	spi_transaction.tx_data[1] = value;
	ESP_ERROR_CHECK(spi_device_polling_transmit(_spi_device_handle, &spi_transaction));
	vTaskDelay(pdMS_TO_TICKS(__DEVICE_write_delay));
}

uint8_t ROBO_ICM20948::register_read(const uint8_t REG_BANK_SEL, const uint8_t ID)
{
	SPI_register_write(__REGISTERS::REG_BANK_SEL::ID, REG_BANK_SEL);
	uint8_t value = SPI_register_read(ID);
//	ESP_LOGW(__TAG, "RDR: B: %x R: %x B<: %x", REG_BANK_SEL, ID, value);
	return value;
}

void ROBO_ICM20948::register_write(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t value)
{
//	ESP_LOGW(__TAG, "WRT: B: %x R: %x B>: %x", REG_BANK_SEL, ID, value);
	SPI_register_write(__REGISTERS::REG_BANK_SEL::ID, REG_BANK_SEL);
	SPI_register_write(ID, value);
}

void ROBO_ICM20948::register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask, const uint8_t value)
{
	SPI_register_write(__REGISTERS::REG_BANK_SEL::ID, REG_BANK_SEL);
	uint8_t byte = SPI_register_read(ID);
//	uint8_t b_read = byte;
	byte &= ~mask;
	byte |= value & mask;
//	ESP_LOGW(__TAG, "SET: B: %x R: %x B<: %x B>: %x", REG_BANK_SEL, ID, b_read, byte);
	SPI_register_write(ID, byte);
}

void ROBO_ICM20948::register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask, const bool set)
{
	register_set(REG_BANK_SEL, ID, mask, set ? mask : uint8_t(0b00000000));
}

void ROBO_ICM20948::register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask)
{
	register_set(REG_BANK_SEL, ID, mask, mask);
}

void ROBO_ICM20948::register_unset(const uint8_t REG_BANK_SEL, const uint8_t ID)
{
	register_unset(REG_BANK_SEL, ID, uint8_t(0b11111111));
}

void ROBO_ICM20948::register_unset(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask)
{
	register_set(REG_BANK_SEL, ID, mask, uint8_t(0b00000000));
}

__type_byte_optional ROBO_ICM20948::SLV4_register_read(const uint8_t address, const uint8_t ID)
{
//	ESP_LOGW(__TAG, "RD:REG:%x", ID);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::ID, __REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::I2C_SLV4_RNW | (address & __REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::I2C_ID_4_MASK));
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_REG::ID, ID);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::ID, __REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::I2C_SLV4_EN);
	int attempts = __I2C_SLV_attempts;
	bool I2C_SLV4_DONE = false;
	while (!I2C_SLV4_DONE && attempts)
	{
		I2C_SLV4_DONE = (register_read(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::I2C_MST_STATUS::ID) & __REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_SLV4_DONE) != 0;
		--attempts;
	}
//	ESP_LOGW(__TAG, "RD:DON:%d:ATT:%d", I2C_SLV4_DONE, attempts);
	return I2C_SLV4_DONE ? __type_byte_optional(register_read(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_DI::ID)) : std::nullopt;
}

bool ROBO_ICM20948::SLV4_register_write(const uint8_t address, const uint8_t ID, const uint8_t value)
{
//	ESP_LOGW(__TAG, "WR:REG:%x:VAL:%x", ID, value);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::ID, address & __REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::I2C_ID_4_MASK);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_REG::ID, ID);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_DO::ID, value);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::ID, __REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::I2C_SLV4_EN);
	int attempts = __I2C_SLV_attempts;
	bool I2C_SLV4_DONE = false;
	while (!I2C_SLV4_DONE && attempts)
	{
		I2C_SLV4_DONE = (register_read(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::I2C_MST_STATUS::ID) & __REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_SLV4_DONE) != 0;
		--attempts;
	}
//	ESP_LOGW(__TAG, "WR:DON:%d:ATT:%d", I2C_SLV4_DONE, attempts);
	return I2C_SLV4_DONE;
}

esp_err_t ROBO_ICM20948::initialize()
{
	ROBO_SPI::bus(_spi_host_device, _SCLK_gpio_num, _SDI_gpio_num, _SDO_gpio_num);
	ROBO_SPI::device(_spi_host_device, _spi_device_handle, __SPI_frequency, __SPI_mode, __SPI_queue_size, _NCS_gpio_num);
	// INT GPIO
	if (_INT_gpio_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_input_pulldown(_INT_gpio_num);
	}
	// WHOAMI request
	if (register_read(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::WHO_AM_I::ID) != __REGISTERS::USER_BANK_0::WHO_AM_I::VALUE)
	{
		ESP_LOGE(__TAG, "BAD ICM20948 WHOAMI");
		return ESP_FAIL;
	}
	// Device reset
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, __REGISTERS::USER_BANK_0::PWR_MGMT_1::DEVICE_RESET);
	vTaskDelay(pdMS_TO_TICKS(__DEVICE_startup_delay));
	// I2C slave disable
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::USER_CTRL::ID, __REGISTERS::USER_BANK_0::USER_CTRL::I2C_IF_DIS);
	// Disable sleep mode
	register_unset(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, __REGISTERS::USER_BANK_0::PWR_MGMT_1::SLEEP);
	// Disable low power
	register_unset(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, __REGISTERS::USER_BANK_0::PWR_MGMT_1::LP_EN);
	// Clock source
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, __REGISTERS::USER_BANK_0::PWR_MGMT_1::CLKSEL_MASK, __REGISTERS::USER_BANK_0::PWR_MGMT_1::CLKSEL_1);
	// I2C master setup
	register_unset(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::INT_PIN_CFG::ID, __REGISTERS::USER_BANK_0::INT_PIN_CFG::BYPASS_EN);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_MST_CTRL::ID, __REGISTERS::USER_BANK_3::I2C_MST_CTRL::I2C_MST_P_NSR);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_MST_CTRL::ID, __REGISTERS::USER_BANK_3::I2C_MST_CTRL::I2C_MST_CLK_MASK, __REGISTERS::USER_BANK_3::I2C_MST_CTRL::I2C_MST_CLK_7);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::USER_CTRL::ID, __REGISTERS::USER_BANK_0::USER_CTRL::I2C_MST_EN);
	// MAG setup
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::USER_CTRL::ID, __REGISTERS::USER_BANK_0::USER_CTRL::I2C_MST_RST);
	int RST_attempts = __MAG_RST_attempts;
	bool RST_success = false;
	while (RST_attempts && !RST_success)
	{
		if (SLV4_register_write(__AK09916_I2C_address, __AK09916_REGISTERS::CNTL3::ID, __AK09916_REGISTERS::CNTL3::SRST))
		{
			RST_success = true;
			break;
		}
		register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_0, __REGISTERS::USER_BANK_0::USER_CTRL::ID, __REGISTERS::USER_BANK_0::USER_CTRL::I2C_MST_RST);
		--RST_attempts;
	}
	if (!RST_success)
	{
		ESP_LOGE(__TAG, "COULD NOT RESET AK09916");
		return ESP_FAIL;
	}
	int WIA_attempts = __MAG_WIA_attempts;
	bool WIA_success = false;
	while (WIA_attempts && !WIA_success)
	{
		if (__AK09916_REGISTERS::WIA::VALUE == SLV4_register_read(__AK09916_I2C_address, __AK09916_REGISTERS::WIA::ID))
		{
			WIA_success = true;
			break;
		}
		--WIA_attempts;
	}
	if (!WIA_success)
	{
		ESP_LOGE(__TAG, "BAD AK09916 WIA");
		return ESP_FAIL;
	}
	// GYRO setup
	ESP_LOGI(__TAG, "FCHOICE: %d", _FCHOICE);
	ESP_LOGI(__TAG, "SMPLRT_DIV: %d", _SMPLRT_DIV);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::ID, __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FCHOICE, _FCHOICE);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::GYRO_SMPLRT_DIV::ID, _SMPLRT_DIV);
	uint8_t GYRO_FS_SEL{};
	switch (_GYRO_FS)
	{
		case __GYRO_FS::_250DPS:
			{
				_GYRO_DPS_resolution = 1.0 / 131.0;
				GYRO_FS_SEL = __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_250dps;
				ESP_LOGI(__TAG, "GYRO_FS_SEL: 250dps");
				break;
			}
		case __GYRO_FS::_500DPS:
			{
				_GYRO_DPS_resolution = 1.0 / 65.5;
				GYRO_FS_SEL = __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_500dps;
				ESP_LOGI(__TAG, "GYRO_FS_SEL: 500dps");
				break;
			}
		case __GYRO_FS::_1000DPS:
			{
				_GYRO_DPS_resolution = 1.0 / 32.8;
				GYRO_FS_SEL = __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_1000dps;
				ESP_LOGI(__TAG, "GYRO_FS_SEL: 1000dps");
				break;
			}
		case __GYRO_FS::_2000DPS:
			{
				_GYRO_DPS_resolution = 1.0 / 16.4;
				GYRO_FS_SEL = __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_2000dps;
				ESP_LOGI(__TAG, "GYRO_FS_SEL: 2000dps");
				break;
			}
	}
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::ID, __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_MASK, GYRO_FS_SEL);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::ID, __REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_DLPFCFG_MASK, uint8_t(_GYRO_DLPFCFG << 3));
	ESP_LOGI(__TAG, "GYRO_DLPFCFG: %d", _GYRO_DLPFCFG);
	// ACCEL setup
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ID, __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FCHOICE, _FCHOICE);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::ACCEL_SMPLRT_DIV_2::ID, _SMPLRT_DIV);
	uint8_t ACCEL_FS_SEL{};
	switch (_ACCEL_FS)
	{
		case __ACCEL_FS::_2g:
			{
				_ACCEL_g_resolution = 1.0 / 16384.0;
				ACCEL_FS_SEL = __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_2g;
				ESP_LOGI(__TAG, "ACCEL_FS_SEL: 2g");
				break;
			}
		case __ACCEL_FS::_4g:
			{
				_ACCEL_g_resolution = 1.0 / 8192.0;
				ACCEL_FS_SEL = __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_4g;
				ESP_LOGI(__TAG, "ACCEL_FS_SEL: 4g");
				break;
			}
		case __ACCEL_FS::_8g:
			{
				_ACCEL_g_resolution = 1.0 / 4096.0;
				ACCEL_FS_SEL = __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_8g;
				ESP_LOGI(__TAG, "ACCEL_FS_SEL: 8g");
				break;
			}
		case __ACCEL_FS::_16g:
			{
				_ACCEL_g_resolution = 1.0 / 2048.0;
				ACCEL_FS_SEL = __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_16g;
				ESP_LOGI(__TAG, "ACCEL_FS_SEL: 16g");
				break;
			}
	}
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ID, __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_MASK, ACCEL_FS_SEL);
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_2, __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ID, __REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_DLPFCFG_MASK, uint8_t(_ACCEL_DLPFCFG << 3));
	ESP_LOGI(__TAG, "ACCEL_DLPFCFG: %d", _ACCEL_DLPFCFG);
	if (_FCHOICE)
	{
		_output_rate = __DLPF_output_rate / (1.0 + _SMPLRT_DIV);
	}
	ESP_LOGI(__TAG, "Output rate: %0.3f", _output_rate);
	// MAG startup
	SLV4_register_write(__AK09916_I2C_address, __AK09916_REGISTERS::CNTL2::ID, __AK09916_REGISTERS::CNTL2::MODE_100HZ);
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV0_ADDR::ID, __REGISTERS::USER_BANK_3::I2C_SLV0_ADDR::I2C_SLV0_RNW | (__AK09916_I2C_address & __REGISTERS::USER_BANK_3::I2C_SLV0_ADDR::I2C_ID_0_MASK));
	register_write(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV0_REG::ID, __AK09916_REGISTERS::ST1::ID);
	uint8_t I2C_SLV0_CTRL =  __REGISTERS::USER_BANK_3::I2C_SLV0_CTRL::I2C_SLV0_EN;
	I2C_SLV0_CTRL |= __MAG_data_length & __REGISTERS::USER_BANK_3::I2C_SLV0_CTRL::I2C_SLV0_LENG_MASK;
	register_set(__REGISTERS::REG_BANK_SEL::USER_BANK_3, __REGISTERS::USER_BANK_3::I2C_SLV0_CTRL::ID, I2C_SLV0_CTRL);
	SPI_register_write(__REGISTERS::REG_BANK_SEL::ID, __REGISTERS::REG_BANK_SEL::USER_BANK_0);
	return ESP_OK;
}

void ROBO_ICM20948::process()
{
	static constexpr const auto __buffer_size = 12 + 2 + 9 + 1;
	uint8_t tx_buffer[__buffer_size]{};
	uint8_t rx_buffer[__buffer_size]{};
	tx_buffer[0] = __REGISTERS::USER_BANK_0::ACCEL_XOUT_H | 0x80;
	spi_transaction_t spi_transaction{};
	spi_transaction.length = __buffer_size * 8;
	spi_transaction.tx_buffer = tx_buffer;
	spi_transaction.rx_buffer = rx_buffer;
	ESP_ERROR_CHECK(spi_device_polling_transmit(_spi_device_handle, &spi_transaction));
	const uint8_t* buffer = rx_buffer + 1;
	const int16_t raw_ACCEL_x = (buffer[0] << 8) | (buffer[1] & 0xff);
	const int16_t raw_ACCEL_y = (buffer[2] << 8) | (buffer[3] & 0xff);
	const int16_t raw_ACCEL_z = (buffer[4] << 8) | (buffer[5] & 0xff);
	const int16_t raw_GYRO_x = (buffer[6] << 8) | (buffer[7] & 0xff);
	const int16_t raw_GYRO_y = (buffer[8] << 8) | (buffer[9] & 0xff);
	const int16_t raw_GYRO_z = (buffer[10] << 8) | (buffer[11] & 0xff);
// TODO: temperature conversion
//	int16_t raw_TEMP = ((buffer[12] << 8) | (buffer[13] & 0xff));
	const int16_t raw_MAG_x = (buffer[16] << 8) | (buffer[15] & 0xff);
	const int16_t raw_MAG_y = (buffer[18] << 8) | (buffer[17] & 0xff);
	const int16_t raw_MAG_z = (buffer[20] << 8) | (buffer[19] & 0xff);
	if (__accelerometer_swap_xy)
	{
		_v_g =
		{
			float(raw_ACCEL_y) * _ACCEL_g_resolution * __accelerometer_mirror::x,
			float(raw_ACCEL_x) * _ACCEL_g_resolution * __accelerometer_mirror::y,
			float(raw_ACCEL_z) * _ACCEL_g_resolution * __accelerometer_mirror::z
		};
	}
	else
	{
		_v_g =
		{
			float(raw_ACCEL_x) * _ACCEL_g_resolution * __accelerometer_mirror::x,
			float(raw_ACCEL_y) * _ACCEL_g_resolution * __accelerometer_mirror::y,
			float(raw_ACCEL_z) * _ACCEL_g_resolution * __accelerometer_mirror::z
		};
	}
	if (__gyroscope_swap_xy)
	{
		_v_DPS =
		{
			float(raw_GYRO_y) * _GYRO_DPS_resolution * __gyroscope_mirror::x,
			float(raw_GYRO_x) * _GYRO_DPS_resolution * __gyroscope_mirror::y,
			float(raw_GYRO_z) * _GYRO_DPS_resolution * __gyroscope_mirror::z
		};
	}
	else
	{
		_v_DPS =
		{
			float(raw_GYRO_x) * _GYRO_DPS_resolution * __gyroscope_mirror::x,
			float(raw_GYRO_y) * _GYRO_DPS_resolution * __gyroscope_mirror::y,
			float(raw_GYRO_z) * _GYRO_DPS_resolution * __gyroscope_mirror::z
		};
	}
	_v_uT =
	{
		float(raw_MAG_x) * __MAG_uT_resolution,
		float(raw_MAG_y) * __MAG_uT_resolution,
		float(raw_MAG_z) * __MAG_uT_resolution,
	};
}

void ROBO_ICM20948::set_Notify_Task_Handle(const TaskHandle_t Notify_Task_Handle)
{
	if (_Notify_Task_Handle != nullptr && _INT_gpio_num != GPIO_NUM_NC)
	{
		return;
	}
	_Notify_Task_Handle = Notify_Task_Handle;
	ROBO_GPIO::attach_ISR_POSEDGE(_INT_gpio_num, ISR);
	SPI_register_write(__REGISTERS::USER_BANK_0::INT_ENABLE_1::ID, __REGISTERS::USER_BANK_0::INT_ENABLE_1::RAW_DATA_0_RDY_EN);
}
