#include "ICM20948.h"
#include "esp.h"
#include <esp_log.h>
#include "SPI.h"


void IRAM_ATTR ROBO_ICM20948::ISR(void* args)
{
	BaseType_t higher_priority_task_woken = pdFALSE;
	vTaskNotifyGiveFromISR(m_Notify_Task_Handle, &higher_priority_task_woken);
	if (higher_priority_task_woken == pdTRUE)
	{
		portYIELD_FROM_ISR();
	}
}

uint8_t ROBO_ICM20948::SPI_register_read(const uint8_t ID)
{
	spi_transaction_t spi_transaction{};
	spi_transaction.flags = SPI_TRANS_USE_TXDATA | SPI_TRANS_USE_RXDATA;
	spi_transaction.length = 16;
	spi_transaction.tx_data[0] = (ID & 0x7f) | 0x80;
	ROBO_ERROR_CHECK(spi_device_polling_transmit(m_spi_device_handle, &spi_transaction));
	return spi_transaction.rx_data[1];
}

void ROBO_ICM20948::SPI_register_write(const uint8_t ID, const uint8_t value)
{
	spi_transaction_t spi_transaction{};
	spi_transaction.flags = SPI_TRANS_USE_TXDATA | SPI_TRANS_USE_RXDATA;
	spi_transaction.length = 16;
	spi_transaction.tx_data[0] = ID;
	spi_transaction.tx_data[1] = value;
	ROBO_ERROR_CHECK(spi_device_polling_transmit(m_spi_device_handle, &spi_transaction));
	vTaskDelay(pdMS_TO_TICKS(DEVICE_WRITE_DELAY));
}

uint8_t ROBO_ICM20948::register_read(const uint8_t REG_BANK_SEL, const uint8_t ID)
{
	SPI_register_write(REGISTERS::REG_BANK_SEL::ID, REG_BANK_SEL);
	uint8_t value = SPI_register_read(ID);
//	ESP_LOGW(TAG, "RDR: B: %x R: %x B<: %x", REG_BANK_SEL, ID, value);
	return value;
}

void ROBO_ICM20948::register_write(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t value)
{
//	ESP_LOGW(TAG, "WRT: B: %x R: %x B>: %x", REG_BANK_SEL, ID, value);
	SPI_register_write(REGISTERS::REG_BANK_SEL::ID, REG_BANK_SEL);
	SPI_register_write(ID, value);
}

void ROBO_ICM20948::register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask, const uint8_t value)
{
	SPI_register_write(REGISTERS::REG_BANK_SEL::ID, REG_BANK_SEL);
	uint8_t byte = SPI_register_read(ID);
//	uint8_t b_read = byte;
	byte &= ~mask;
	byte |= value & mask;
//	ESP_LOGW(TAG, "SET: B: %x R: %x B<: %x B>: %x", REG_BANK_SEL, ID, b_read, byte);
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

byte_optional_t ROBO_ICM20948::SLV4_register_read(const uint8_t address, const uint8_t ID)
{
//	ESP_LOGW(TAG, "RD:REG:%x", ID);
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::ID, REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::I2C_SLV4_RNW | (address & REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::I2C_ID_4_MASK));
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_REG::ID, ID);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::ID, REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::I2C_SLV4_EN);
	int attempts = I2C_SLV_ATTEMPTS;
	bool I2C_SLV4_DONE = false;
	while (!I2C_SLV4_DONE && attempts)
	{
		const uint8_t status = register_read(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::I2C_MST_STATUS::ID);
		if (status & (REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_SLV4_NACK | REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_LOST_ARB))
		{
			return std::nullopt;
		}
		I2C_SLV4_DONE = (status & REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_SLV4_DONE) != 0;
		--attempts;
	}
//	ESP_LOGW(TAG, "RD:DON:%d:ATT:%d", I2C_SLV4_DONE, attempts);
	return I2C_SLV4_DONE ? byte_optional_t(register_read(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_DI::ID)) : std::nullopt;
}

bool ROBO_ICM20948::SLV4_register_write(const uint8_t address, const uint8_t ID, const uint8_t value)
{
//	ESP_LOGW(TAG, "WR:REG:%x:VAL:%x", ID, value);
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::ID, address & REGISTERS::USER_BANK_3::I2C_SLV4_ADDR::I2C_ID_4_MASK);
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_REG::ID, ID);
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_DO::ID, value);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::ID, REGISTERS::USER_BANK_3::I2C_SLV4_CTRL::I2C_SLV4_EN);
	int attempts = I2C_SLV_ATTEMPTS;
	bool I2C_SLV4_DONE = false;
	while (!I2C_SLV4_DONE && attempts)
	{
		const uint8_t status = register_read(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::I2C_MST_STATUS::ID);
		if (status & (REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_SLV4_NACK | REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_LOST_ARB))
		{
			return false;
		}
		I2C_SLV4_DONE = (status & REGISTERS::USER_BANK_0::I2C_MST_STATUS::I2C_SLV4_DONE) != 0;
		--attempts;
	}
//	ESP_LOGW(TAG, "WR:DON:%d:ATT:%d", I2C_SLV4_DONE, attempts);
	return I2C_SLV4_DONE;
}

esp_err_t ROBO_ICM20948::initialize()
{
	ROBO_SPI::bus(m_spi_host_device, m_SCLK_gpio_num, m_SDI_gpio_num, m_SDO_gpio_num);
	ROBO_SPI::device(m_spi_host_device, m_spi_device_handle, SPI_FREQUENCY, SPI_MODE, SPI_QUEUE_SIZE, m_NCS_gpio_num);
	// INT GPIO
	if (m_INT_gpio_num != GPIO_NUM_NC)
	{
		ROBO_GPIO::set_input_pulldown(m_INT_gpio_num);
	}
	// WHOAMI request
	if (register_read(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::WHO_AM_I::ID) != REGISTERS::USER_BANK_0::WHO_AM_I::VALUE)
	{
		ESP_LOGE(TAG, "BAD ICM20948 WHOAMI");
		return ESP_FAIL;
	}
	// Device reset
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, REGISTERS::USER_BANK_0::PWR_MGMT_1::DEVICE_RESET);
	vTaskDelay(pdMS_TO_TICKS(DEVICE_STARTUP_DELAY));
	// I2C slave disable
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::USER_CTRL::ID, REGISTERS::USER_BANK_0::USER_CTRL::I2C_IF_DIS);
	// Disable sleep mode
	register_unset(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, REGISTERS::USER_BANK_0::PWR_MGMT_1::SLEEP);
	// Disable low power
	register_unset(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, REGISTERS::USER_BANK_0::PWR_MGMT_1::LP_EN);
	// Clock source
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::PWR_MGMT_1::ID, REGISTERS::USER_BANK_0::PWR_MGMT_1::CLKSEL_MASK, REGISTERS::USER_BANK_0::PWR_MGMT_1::CLKSEL_1);
	// I2C master setup
	register_unset(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::INT_PIN_CFG::ID, REGISTERS::USER_BANK_0::INT_PIN_CFG::BYPASS_EN);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_MST_CTRL::ID, REGISTERS::USER_BANK_3::I2C_MST_CTRL::I2C_MST_P_NSR);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_MST_CTRL::ID, REGISTERS::USER_BANK_3::I2C_MST_CTRL::I2C_MST_CLK_MASK, REGISTERS::USER_BANK_3::I2C_MST_CTRL::I2C_MST_CLK_7);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::USER_CTRL::ID, REGISTERS::USER_BANK_0::USER_CTRL::I2C_MST_EN);
	// MAG setup
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::USER_CTRL::ID, REGISTERS::USER_BANK_0::USER_CTRL::I2C_MST_RST);
	int RST_attempts = MAG_RST_ATTEMPTS;
	bool RST_success = false;
	while (RST_attempts && !RST_success)
	{
		if (SLV4_register_write(AK09916_I2C_ADDRESS, AK09916_REGISTERS::CNTL3::ID, AK09916_REGISTERS::CNTL3::SRST))
		{
			RST_success = true;
			break;
		}
		register_set(REGISTERS::REG_BANK_SEL::USER_BANK_0, REGISTERS::USER_BANK_0::USER_CTRL::ID, REGISTERS::USER_BANK_0::USER_CTRL::I2C_MST_RST);
		--RST_attempts;
	}
	if (!RST_success)
	{
		ESP_LOGE(TAG, "COULD NOT RESET AK09916");
		return ESP_FAIL;
	}
	int WIA_attempts = MAG_WIA_ATTEMPTS;
	bool WIA_success = false;
	while (WIA_attempts && !WIA_success)
	{
		if (AK09916_REGISTERS::WIA::VALUE == SLV4_register_read(AK09916_I2C_ADDRESS, AK09916_REGISTERS::WIA::ID))
		{
			WIA_success = true;
			break;
		}
		--WIA_attempts;
	}
	if (!WIA_success)
	{
		ESP_LOGE(TAG, "BAD AK09916 WIA");
		return ESP_FAIL;
	}
	// GYRO setup
	ESP_LOGI(TAG, "FCHOICE: %d", m_FCHOICE);
	ESP_LOGI(TAG, "SMPLRT_DIV: %d", m_SMPLRT_DIV);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::GYRO_CONFIG_1::ID, REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FCHOICE, m_FCHOICE);
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::GYRO_SMPLRT_DIV::ID, m_SMPLRT_DIV);
	uint8_t GYRO_FS_SEL{};
	switch (m_GYRO_FS)
	{
		case e_GYRO_FS::VALUE_250DPS:
			{
				m_GYRO_DPS_resolution = 1.0 / 131.0;
				GYRO_FS_SEL = REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_250DPS;
				ESP_LOGI(TAG, "GYRO_FS_SEL: 250dps");
				break;
			}
		case e_GYRO_FS::VALUE_500DPS:
			{
				m_GYRO_DPS_resolution = 1.0 / 65.5;
				GYRO_FS_SEL = REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_500DPS;
				ESP_LOGI(TAG, "GYRO_FS_SEL: 500dps");
				break;
			}
		case e_GYRO_FS::VALUE_1000DPS:
			{
				m_GYRO_DPS_resolution = 1.0 / 32.8;
				GYRO_FS_SEL = REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_1000DPS;
				ESP_LOGI(TAG, "GYRO_FS_SEL: 1000dps");
				break;
			}
		case e_GYRO_FS::VALUE_2000DPS:
			{
				m_GYRO_DPS_resolution = 1.0 / 16.4;
				GYRO_FS_SEL = REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_2000DPS;
				ESP_LOGI(TAG, "GYRO_FS_SEL: 2000dps");
				break;
			}
	}
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::GYRO_CONFIG_1::ID, REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_FS_SEL_MASK, GYRO_FS_SEL);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::GYRO_CONFIG_1::ID, REGISTERS::USER_BANK_2::GYRO_CONFIG_1::GYRO_DLPFCFG_MASK, uint8_t(m_GYRO_DLPFCFG << 3));
	ESP_LOGI(TAG, "GYRO_DLPFCFG: %d", m_GYRO_DLPFCFG);
	// ACCEL setup
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::ACCEL_CONFIG::ID, REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FCHOICE, m_FCHOICE);
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::ACCEL_SMPLRT_DIV_2::ID, m_SMPLRT_DIV);
	uint8_t ACCEL_FS_SEL{};
	switch (m_ACCEL_FS)
	{
		case e_ACCEL_FS::VALUE_2G:
			{
				m_ACCEL_g_resolution = 1.0 / 16384.0;
				ACCEL_FS_SEL = REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_2G;
				ESP_LOGI(TAG, "ACCEL_FS_SEL: 2g");
				break;
			}
		case e_ACCEL_FS::VALUE_4G:
			{
				m_ACCEL_g_resolution = 1.0 / 8192.0;
				ACCEL_FS_SEL = REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_4G;
				ESP_LOGI(TAG, "ACCEL_FS_SEL: 4g");
				break;
			}
		case e_ACCEL_FS::VALUE_8G:
			{
				m_ACCEL_g_resolution = 1.0 / 4096.0;
				ACCEL_FS_SEL = REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_8G;
				ESP_LOGI(TAG, "ACCEL_FS_SEL: 8g");
				break;
			}
		case e_ACCEL_FS::VALUE_16G:
			{
				m_ACCEL_g_resolution = 1.0 / 2048.0;
				ACCEL_FS_SEL = REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_16G;
				ESP_LOGI(TAG, "ACCEL_FS_SEL: 16g");
				break;
			}
	}
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::ACCEL_CONFIG::ID, REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_FS_SEL_MASK, ACCEL_FS_SEL);
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_2, REGISTERS::USER_BANK_2::ACCEL_CONFIG::ID, REGISTERS::USER_BANK_2::ACCEL_CONFIG::ACCEL_DLPFCFG_MASK, uint8_t(m_ACCEL_DLPFCFG << 3));
	ESP_LOGI(TAG, "ACCEL_DLPFCFG: %d", m_ACCEL_DLPFCFG);
	if (m_FCHOICE)
	{
		m_output_rate = DLPF_OUTPUT_RATE;
		if (m_GYRO_DLPFCFG > 0 && m_GYRO_DLPFCFG < 7)
		{
			m_output_rate /= 1.0f + m_SMPLRT_DIV;
		}
	}
	else
	{
		m_output_rate = DEFAULT_OUTPUT_RATE;
	}
	ESP_LOGI(TAG, "Output rate: %0.3f", m_output_rate);
	// MAG startup
	if (!SLV4_register_write(AK09916_I2C_ADDRESS, AK09916_REGISTERS::CNTL2::ID, AK09916_REGISTERS::CNTL2::MODE_100HZ))
	{
		ESP_LOGE(TAG, "COULD NOT START AK09916");
		return ESP_FAIL;
	}
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV0_ADDR::ID, REGISTERS::USER_BANK_3::I2C_SLV0_ADDR::I2C_SLV0_RNW | (AK09916_I2C_ADDRESS & REGISTERS::USER_BANK_3::I2C_SLV0_ADDR::I2C_ID_0_MASK));
	register_write(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV0_REG::ID, AK09916_REGISTERS::ST1::ID);
	uint8_t I2C_SLV0_CTRL =  REGISTERS::USER_BANK_3::I2C_SLV0_CTRL::I2C_SLV0_EN;
	I2C_SLV0_CTRL |= MAG_DATA_LENGTH & REGISTERS::USER_BANK_3::I2C_SLV0_CTRL::I2C_SLV0_LENG_MASK;
	register_set(REGISTERS::REG_BANK_SEL::USER_BANK_3, REGISTERS::USER_BANK_3::I2C_SLV0_CTRL::ID, I2C_SLV0_CTRL);
	SPI_register_write(REGISTERS::REG_BANK_SEL::ID, REGISTERS::REG_BANK_SEL::USER_BANK_0);
	return ESP_OK;
}

void ROBO_ICM20948::process()
{
	static constexpr const auto BUFFER_SIZE{12 + 2 + 9 + 1};
	alignas(4) uint8_t tx_buffer[BUFFER_SIZE]{};
	alignas(4) uint8_t rx_buffer[BUFFER_SIZE]{};
	tx_buffer[0] = REGISTERS::USER_BANK_0::ACCEL_XOUT_H | 0x80;
	spi_transaction_t spi_transaction{};
	spi_transaction.length = BUFFER_SIZE * 8;
	spi_transaction.tx_buffer = tx_buffer;
	spi_transaction.rx_buffer = rx_buffer;
	ROBO_ERROR_CHECK(spi_device_polling_transmit(m_spi_device_handle, &spi_transaction));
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
	if (ACCELEROMETER_SWAP_XY)
	{
		m_v_g =
		{
			float(raw_ACCEL_y) * m_ACCEL_g_resolution * ACCELEROMETER_MIRROR::X,
			float(raw_ACCEL_x) * m_ACCEL_g_resolution * ACCELEROMETER_MIRROR::Y,
			float(raw_ACCEL_z) * m_ACCEL_g_resolution * ACCELEROMETER_MIRROR::Z
		};
	}
	else
	{
		m_v_g =
		{
			float(raw_ACCEL_x) * m_ACCEL_g_resolution * ACCELEROMETER_MIRROR::X,
			float(raw_ACCEL_y) * m_ACCEL_g_resolution * ACCELEROMETER_MIRROR::Y,
			float(raw_ACCEL_z) * m_ACCEL_g_resolution * ACCELEROMETER_MIRROR::Z
		};
	}
	if (GYROSCOPE_SWAP_XY)
	{
		m_v_DPS =
		{
			float(raw_GYRO_y) * m_GYRO_DPS_resolution * GYROSCOPE_MIRROR::X,
			float(raw_GYRO_x) * m_GYRO_DPS_resolution * GYROSCOPE_MIRROR::Y,
			float(raw_GYRO_z) * m_GYRO_DPS_resolution * GYROSCOPE_MIRROR::Z
		};
	}
	else
	{
		m_v_DPS =
		{
			float(raw_GYRO_x) * m_GYRO_DPS_resolution * GYROSCOPE_MIRROR::X,
			float(raw_GYRO_y) * m_GYRO_DPS_resolution * GYROSCOPE_MIRROR::Y,
			float(raw_GYRO_z) * m_GYRO_DPS_resolution * GYROSCOPE_MIRROR::Z
		};
	}
	m_v_uT_valid = !(buffer[22] & AK09916_REGISTERS::ST2::HOFL);
	if (m_v_uT_valid)
	{
		m_v_uT =
		{
			float(raw_MAG_x) * MAG_U_T_RESOLUTION,
			float(raw_MAG_y) * MAG_U_T_RESOLUTION,
			float(raw_MAG_z) * MAG_U_T_RESOLUTION,
		};
	}
}

void ROBO_ICM20948::set_Notify_Task_Handle(const TaskHandle_t Notify_Task_Handle)
{
	if (m_Notify_Task_Handle != nullptr || m_INT_gpio_num == GPIO_NUM_NC || Notify_Task_Handle == nullptr)
	{
		return;
	}
	m_Notify_Task_Handle = Notify_Task_Handle;
	ROBO_GPIO::attach_ISR_POSEDGE(m_INT_gpio_num, ISR);
	SPI_register_write(REGISTERS::USER_BANK_0::INT_ENABLE_1::ID, REGISTERS::USER_BANK_0::INT_ENABLE_1::RAW_DATA_0_RDY_EN);
}
