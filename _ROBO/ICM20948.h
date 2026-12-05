#pragma once

#include "std.h"
#include "GPIO.h"
#include "SPI.h"
#include "base.h"
#include "settings.h"
#include "math.h"

class ROBO_ICM20948: public ROBO_base
{
	private:
		static constexpr bool GYROSCOPE_SWAP_XY = false;
		struct GYROSCOPE_MIRROR
		{
			static constexpr float X = -1;
			static constexpr float Y = -1;
			static constexpr float Z = -1;
		};
		static constexpr float ACCELEROMETER_SWAP_XY = false;
		struct ACCELEROMETER_MIRROR
		{
			static constexpr float X = -1;
			static constexpr float Y = 1;
			static constexpr float Z = -1;
		};
	public:
		static constexpr float DEFAULT_OUTPUT_RATE = 9000.0;
		static constexpr float DLPF_OUTPUT_RATE = 1125.0;
		enum class e_ACCEL_FS
		{
			VALUE_2G,
			VALUE_4G,
			VALUE_8G,
			VALUE_16G
		};
		enum class e_GYRO_FS
		{
			VALUE_250DPS,
			VALUE_500DPS,
			VALUE_1000DPS,
			VALUE_2000DPS
		};
	private:
		static constexpr auto TAG = "ROBO_ICM20948";
		static constexpr auto AK09916_I2C_ADDRESS = 0x0c;
		static constexpr auto SPI_FREQUENCY = 7000000;
		static constexpr auto SPI_MODE = 0;
		static constexpr auto SPI_QUEUE_SIZE = 1;
		static constexpr auto DEVICE_STARTUP_DELAY = 1000;
		static constexpr auto DEVICE_WRITE_DELAY = 1;
		static constexpr auto I2C_SLV_ATTEMPTS = 5;
		static constexpr auto MAG_RST_ATTEMPTS = 10;
		static constexpr auto MAG_WIA_ATTEMPTS = 10;
		static constexpr auto MAG_DATA_LENGTH = 9;
		static constexpr float MAG_U_T_RESOLUTION = 0.15;
		struct REGISTERS
		{
			struct REG_BANK_SEL
			{
				static constexpr uint8_t ID							= 0x7f;
				static constexpr uint8_t USER_BANK_0				= 0b00000000;
				static constexpr uint8_t USER_BANK_1				= 0b00010000;
				static constexpr uint8_t USER_BANK_2				= 0b00100000;
				static constexpr uint8_t USER_BANK_3				= 0b00110000;
			};
			struct USER_BANK_0
			{
				struct WHO_AM_I
				{
					static constexpr uint8_t ID						= 0x00;
					static constexpr uint8_t VALUE					= 0xea;
				};
				struct USER_CTRL
				{
					static constexpr uint8_t ID						= 0x03;
					static constexpr uint8_t DMP_EN					= 0b10000000;
					static constexpr uint8_t FIFO_EN				= 0b01000000;
					static constexpr uint8_t I2C_MST_EN				= 0b00100000;
					static constexpr uint8_t I2C_IF_DIS				= 0b00010000;
					static constexpr uint8_t DMP_RST				= 0b00001000;
					static constexpr uint8_t SRAM_RST				= 0b00000100;
					static constexpr uint8_t I2C_MST_RST			= 0b00000010;
				};
				struct LP_CONFIG
				{
					static constexpr uint8_t ID						= 0x05;
					static constexpr uint8_t I2C_MST_CYCLE			= 0b01000000;
					static constexpr uint8_t ACCEL_CYCLE			= 0b00100000;
					static constexpr uint8_t GYRO_CYCLE				= 0b00010000;
				};
				struct PWR_MGMT_1
				{
					static constexpr uint8_t ID						= 0x06;
					static constexpr uint8_t DEVICE_RESET			= 0b10000000;
					static constexpr uint8_t SLEEP					= 0b01000000;
					static constexpr uint8_t LP_EN					= 0b00100000;
					static constexpr uint8_t TEMP_DIS				= 0b00001000;
					static constexpr uint8_t CLKSEL_MASK			= 0b00000111;
					static constexpr uint8_t CLKSEL_0				= 0b00000000;
					static constexpr uint8_t CLKSEL_1				= 0b00000001;
					static constexpr uint8_t CLKSEL_2				= 0b00000010;
					static constexpr uint8_t CLKSEL_3				= 0b00000011;
					static constexpr uint8_t CLKSEL_4				= 0b00000100;
					static constexpr uint8_t CLKSEL_5				= 0b00000101;
					static constexpr uint8_t CLKSEL_6				= 0b00000110;
					static constexpr uint8_t CLKSEL_7				= 0b00000111;
				};
				struct INT_PIN_CFG
				{
					static constexpr uint8_t ID						= 0x0f;
					static constexpr uint8_t INT1_ACTL				= 0b10000000;
					static constexpr uint8_t INT1_OPEN				= 0b01000000;
					static constexpr uint8_t INT1_LATCH				= 0b00100000;
					static constexpr uint8_t INT_ANYRD_2CLEAR		= 0b00010000;
					static constexpr uint8_t ACTL_FSYNC				= 0b00001000;
					static constexpr uint8_t FSYNC_INT_MODE_EN		= 0b00000100;
					static constexpr uint8_t BYPASS_EN				= 0b00000010;
				};
				struct INT_ENABLE_1
				{
					static constexpr uint8_t ID						= 0x11;
					static constexpr uint8_t RAW_DATA_0_RDY_EN		= 0b00000001;
				};
				struct I2C_MST_STATUS
				{
					static constexpr uint8_t ID						= 0x17;
					static constexpr uint8_t PASS_THROUGH			= 0b10000000;
					static constexpr uint8_t I2C_SLV4_DONE			= 0b01000000;
					static constexpr uint8_t I2C_LOST_ARB			= 0b00100000;
					static constexpr uint8_t I2C_SLV4_NACK			= 0b00010000;
					static constexpr uint8_t I2C_SLV3_NACK			= 0b00001000;
					static constexpr uint8_t I2C_SLV2_NACK			= 0b00000100;
					static constexpr uint8_t I2C_SLV1_NACK			= 0b00000010;
					static constexpr uint8_t I2C_SLV0_NACK			= 0b00000001;
				};
				struct INT_STATUS_1
				{
					static constexpr uint8_t ID						= 0x1a;
					static constexpr uint8_t RAW_DATA_0_RDY_INT		= 0b00000001;
				};
				static constexpr uint8_t ACCEL_XOUT_H				= 0x2d;
				static constexpr uint8_t ACCEL_XOUT_L				= 0x2e;
				static constexpr uint8_t ACCEL_YOUT_H				= 0x2f;
				static constexpr uint8_t ACCEL_YOUT_L				= 0x30;
				static constexpr uint8_t ACCEL_ZOUT_H				= 0x31;
				static constexpr uint8_t ACCEL_ZOUT_L				= 0x32;
				static constexpr uint8_t GYRO_XOUT_H				= 0x33;
				static constexpr uint8_t GYRO_XOUT_L				= 0x34;
				static constexpr uint8_t GYRO_YOUT_H				= 0x35;
				static constexpr uint8_t GYRO_YOUT_L				= 0x36;
				static constexpr uint8_t GYRO_ZOUT_H				= 0x37;
				static constexpr uint8_t GYRO_ZOUT_L				= 0x38;
				static constexpr uint8_t TEMP_OUT_H					= 0x39;
				static constexpr uint8_t TEMP_OUT_L					= 0x3a;
			};
			struct USER_BANK_2
			{
				struct GYRO_SMPLRT_DIV
				{
					static constexpr uint8_t ID						= 0x00;
				};
				struct GYRO_CONFIG_1
				{
					static constexpr uint8_t ID						= 0x01;
					static constexpr uint8_t GYRO_DLPFCFG_MASK		= 0b00111000;
					static constexpr uint8_t GYRO_DLPFCFG_0			= 0b00000000;
					static constexpr uint8_t GYRO_DLPFCFG_1			= 0b00001000;
					static constexpr uint8_t GYRO_DLPFCFG_2			= 0b00010000;
					static constexpr uint8_t GYRO_DLPFCFG_3			= 0b00011000;
					static constexpr uint8_t GYRO_DLPFCFG_4			= 0b00100000;
					static constexpr uint8_t GYRO_DLPFCFG_5			= 0b00101000;
					static constexpr uint8_t GYRO_DLPFCFG_6			= 0b00110000;
					static constexpr uint8_t GYRO_DLPFCFG_7			= 0b00111000;
					static constexpr uint8_t GYRO_FS_SEL_MASK		= 0b00000110;
					static constexpr uint8_t GYRO_FS_SEL_250DPS		= 0b00000000;
					static constexpr uint8_t GYRO_FS_SEL_500DPS		= 0b00000010;
					static constexpr uint8_t GYRO_FS_SEL_1000DPS	= 0b00000100;
					static constexpr uint8_t GYRO_FS_SEL_2000DPS	= 0b00000110;
					static constexpr uint8_t GYRO_FCHOICE			= 0b00000001;
				};
				struct ACCEL_SMPLRT_DIV_1
				{
					static constexpr uint8_t ID						= 0x10;
				};
				struct ACCEL_SMPLRT_DIV_2
				{
					static constexpr uint8_t ID						= 0x11;
				};
				struct ACCEL_CONFIG
				{
					static constexpr uint8_t ID						= 0x14;
					static constexpr uint8_t ACCEL_DLPFCFG_MASK		= 0b00111000;
					static constexpr uint8_t ACCEL_DLPFCFG_0		= 0b00000000;
					static constexpr uint8_t ACCEL_DLPFCFG_1		= 0b00001000;
					static constexpr uint8_t ACCEL_DLPFCFG_2		= 0b00010000;
					static constexpr uint8_t ACCEL_DLPFCFG_3		= 0b00011000;
					static constexpr uint8_t ACCEL_DLPFCFG_4		= 0b00100000;
					static constexpr uint8_t ACCEL_DLPFCFG_5		= 0b00101000;
					static constexpr uint8_t ACCEL_DLPFCFG_6		= 0b00110000;
					static constexpr uint8_t ACCEL_DLPFCFG_7		= 0b00111000;
					static constexpr uint8_t ACCEL_FS_SEL_MASK		= 0b00000110;
					static constexpr uint8_t ACCEL_FS_SEL_2G		= 0b00000000;
					static constexpr uint8_t ACCEL_FS_SEL_4G		= 0b00000010;
					static constexpr uint8_t ACCEL_FS_SEL_8G		= 0b00000100;
					static constexpr uint8_t ACCEL_FS_SEL_16G		= 0b00000110;
					static constexpr uint8_t ACCEL_FCHOICE			= 0b00000001;
				};
			};
			struct USER_BANK_3
			{
				struct I2C_MST_CTRL
				{
					static constexpr uint8_t ID						= 0x01;
					static constexpr uint8_t MULTI_MST_EN			= 0b10000000;
					static constexpr uint8_t I2C_MST_P_NSR			= 0b00010000;
					static constexpr uint8_t I2C_MST_CLK_MASK		= 0b00001111;
					static constexpr uint8_t I2C_MST_CLK_0			= 0b00000000;
					static constexpr uint8_t I2C_MST_CLK_2			= 0b00000010;
					static constexpr uint8_t I2C_MST_CLK_3			= 0b00000011;
					static constexpr uint8_t I2C_MST_CLK_4			= 0b00000100;
					static constexpr uint8_t I2C_MST_CLK_5			= 0b00000101;
					static constexpr uint8_t I2C_MST_CLK_6			= 0b00000110;
					static constexpr uint8_t I2C_MST_CLK_7			= 0b00000111;
					static constexpr uint8_t I2C_MST_CLK_8			= 0b00001000;
					static constexpr uint8_t I2C_MST_CLK_9			= 0b00001001;
					static constexpr uint8_t I2C_MST_CLK_10			= 0b00001010;
					static constexpr uint8_t I2C_MST_CLK_11			= 0b00001011;
					static constexpr uint8_t I2C_MST_CLK_12			= 0b00001100;
					static constexpr uint8_t I2C_MST_CLK_13			= 0b00001101;
				};
				struct I2C_SLV0_ADDR
				{
					static constexpr uint8_t ID						= 0x03;
					static constexpr uint8_t I2C_SLV0_RNW			= 0b10000000;
					static constexpr uint8_t I2C_ID_0_MASK			= 0b01111111;
				};
				struct I2C_SLV0_REG
				{
					static constexpr uint8_t ID						= 0x04;
					static constexpr uint8_t I2C_SLV0_REG_MASK		= 0b11111111;
				};
				struct I2C_SLV0_CTRL
				{
					static constexpr uint8_t ID						= 0x05;
					static constexpr uint8_t I2C_SLV0_EN			= 0b10000000;
					static constexpr uint8_t I2C_SLV0_BYTE_SW		= 0b01000000;
					static constexpr uint8_t I2C_SLV0_REG_DIS		= 0b00100000;
					static constexpr uint8_t I2C_SLV0_GRP			= 0b00010000;
					static constexpr uint8_t I2C_SLV0_LENG_MASK		= 0b00001111;
				};
				struct I2C_SLV0_DO
				{
					static constexpr uint8_t ID						= 0x06;
					static constexpr uint8_t I2C_SLV9_DO_MASK		= 0b11111111;
				};
				struct I2C_SLV4_ADDR
				{
					static constexpr uint8_t ID						= 0x13;
					static constexpr uint8_t I2C_SLV4_RNW			= 0b10000000;
					static constexpr uint8_t I2C_ID_4_MASK			= 0b01111111;
				};
				struct I2C_SLV4_REG
				{
					static constexpr uint8_t ID						= 0x14;
					static constexpr uint8_t I2C_SLV4_REG_MASK		= 0b11111111;
				};
				struct I2C_SLV4_CTRL
				{
					static constexpr uint8_t ID						= 0x15;
					static constexpr uint8_t I2C_SLV4_EN			= 0b10000000;
					static constexpr uint8_t I2C_SLV4_INT_EN		= 0b01000000;
					static constexpr uint8_t I2C_SLV4_REG_DIS		= 0b00100000;
					static constexpr uint8_t I2C_SLV4_DLY_MASK		= 0b00011111;
				};
				struct I2C_SLV4_DO
				{
					static constexpr uint8_t ID						= 0x16;
					static constexpr uint8_t I2C_SLV4_DO_MASK		= 0b11111111;
				};
				struct I2C_SLV4_DI
				{
					static constexpr uint8_t ID						= 0x17;
					static constexpr uint8_t I2C_SLV4_DI_MASK		= 0b11111111;
				};
			};
		};
		struct AK09916_REGISTERS
		{
			struct WIA
			{
				static constexpr uint8_t ID					= 0x01;
				static constexpr uint8_t VALUE				= 0x09;
			};
			struct ST1
			{
				static constexpr uint8_t ID					= 0x10;
				static constexpr uint8_t DRDY				= 0x00000001;
				static constexpr uint8_t DOR				= 0x00000010;
			};
			struct CNTL2
			{
				static constexpr uint8_t ID					= 0x31;
				static constexpr uint8_t MODE_MASK			= 0b00011111;
				static constexpr uint8_t MODE_POWER_DOWN	= 0b00000000;
				static constexpr uint8_t MODE_SINGLE		= 0b00000001;
				static constexpr uint8_t MODE_10HZ			= 0b00000010;
				static constexpr uint8_t MODE_20HZ			= 0b00000100;
				static constexpr uint8_t MODE_50HZ			= 0b00000110;
				static constexpr uint8_t MODE_100HZ			= 0b00001000;
				static constexpr uint8_t MODE_SELF_TEST		= 0b00010000;
			};
			struct CNTL3
			{
				static constexpr uint8_t ID					= 0x32;
				static constexpr uint8_t SRST				= 0x00000001;
			};
		};
		gpio_num_t m_SCLK_gpio_num{GPIO_NUM_NC};
		gpio_num_t m_SDO_gpio_num{GPIO_NUM_NC};
		gpio_num_t m_SDI_gpio_num{GPIO_NUM_NC};
		gpio_num_t m_NCS_gpio_num{GPIO_NUM_NC};
		inline static gpio_num_t m_INT_gpio_num{GPIO_NUM_NC};
#if CONFIG_IDF_TARGET_ESP32C3
		inline static spi_host_device_t m_spi_host_device{SPI2_HOST};
#else
		inline static spi_host_device_t m_spi_host_device{SPI3_HOST};
#endif
		inline static spi_device_handle_t m_spi_device_handle{};
		inline static TaskHandle_t m_Notify_Task_Handle{nullptr};
		ROBO_math::vector m_v_g;
		ROBO_math::vector m_v_DPS;
		ROBO_math::vector m_v_uT;
		bool m_FCHOICE{false};
		uint8_t m_SMPLRT_DIV{};
		e_GYRO_FS m_GYRO_FS{e_GYRO_FS::VALUE_250DPS};
		uint8_t m_GYRO_DLPFCFG{};
		e_ACCEL_FS m_ACCEL_FS{e_ACCEL_FS::VALUE_2G};
		uint8_t m_ACCEL_DLPFCFG{};
		float m_ACCEL_g_resolution{};
		float m_GYRO_DPS_resolution{};
		float m_output_rate{DEFAULT_OUTPUT_RATE};
		static void IRAM_ATTR ISR(void* args);
		static uint8_t SPI_register_read(const uint8_t ID);
		static void SPI_register_write(const uint8_t ID, const uint8_t value);
		static uint8_t register_read(const uint8_t REG_BANK_SEL, const uint8_t ID);
		static void register_write(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t value);
		static void register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask, const uint8_t value);
		static void register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t mask, const bool set);
		static void register_set(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t bits);
		static void register_unset(const uint8_t REG_BANK_SEL, const uint8_t ID);
		static void register_unset(const uint8_t REG_BANK_SEL, const uint8_t ID, const uint8_t bits);
		static byte_optional_t SLV4_register_read(const uint8_t address, const uint8_t ID);
		static bool SLV4_register_write(const uint8_t address, const uint8_t ID, const uint8_t value);
	public:
		float output_rate() const
		{
			return m_output_rate;
		}
		inline const ROBO_math::vector& v_g() const
		{
			return m_v_g;
		}
		inline const ROBO_math::vector& v_DPS() const
		{
			return m_v_DPS;
		}
		inline const ROBO_math::vector& v_uT() const
		{
			return m_v_uT;
		}
		void set_FCHOICE(const bool FCHOICE)
		{
			m_FCHOICE = FCHOICE;
		}
		void set_SMPLRT_DIV(const uint8_t SMPLRT_DIV)
		{
			m_SMPLRT_DIV = SMPLRT_DIV;
		}
		void set_GYRO_FS(const e_GYRO_FS GYRO_FS)
		{
			m_GYRO_FS = GYRO_FS;
		}
		void set_GYRO_DLPFCFG(const uint8_t GYRO_DLPFCFG)
		{
		}
		void set_ACCEL_FS(const e_ACCEL_FS ACCEL_FS)
		{
			m_ACCEL_FS = ACCEL_FS;
		}
		void set_ACCEL_DLPFCFG(const uint8_t ACCEL_DLPFCFG)
		{
			m_ACCEL_DLPFCFG = ACCEL_DLPFCFG;
		}
		void set_spi_host_device(const spi_host_device_t spi_host_device)
		{
			m_spi_host_device = spi_host_device;
		}
		esp_err_t initialize() override;
		void process() override;
		static void set_Notify_Task_Handle(const TaskHandle_t Notify_Task_Handle);
		ROBO_ICM20948(const gpio_num_t SCLK_gpio_num, const gpio_num_t SDO_gpio_num, const gpio_num_t SDI_gpio_num, const gpio_num_t NCS_gpio_num, const gpio_num_t INT_gpio_num):
			m_SCLK_gpio_num(SCLK_gpio_num),
			m_SDO_gpio_num(SDO_gpio_num),
			m_SDI_gpio_num(SDI_gpio_num),
			m_NCS_gpio_num(NCS_gpio_num)
		{
			m_INT_gpio_num = INT_gpio_num;
		}
};
