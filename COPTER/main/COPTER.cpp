#include <esp_task_wdt.h>
#include <esp_log.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/GPIO.h"
#include "_ROBO/flags.h"
#include "_ROBO/math.h"
#include "_ROBO/SPIFFS.h"
#include "_ROBO/NVS.h"
#include "_ROBO/NVS_SPIFFS.h"
#include "_ROBO/date_time.h"
#include "_ROBO/WIFI.h"
#include "_ROBO/IPS_240x240_SPI.h"
#include "_ROBO/BMP280.h"
#include "_ROBO/FC.h"
#include "_ROBO/debug.h"
#include "_ROBO/_DISPLAY/WIFI.h"
#include "_ROBO/_DISPLAY/MQTT.h"
#include "_ROBO/_COPTER/settings.h"
#include "_ROBO/_COPTER/CLI.h"
#include "_ROBO/_COPTER/_MQTT/processor.h"

static constexpr auto TAG = "COPTER";
const char* FIRMWARE_VERSION = "0.0.2";

static constexpr TickType_t MAIN_DELAY_MILLIS = 1;
static constexpr bool ESP_LOG_OFF = false;
static constexpr bool ESP_LOG_GPIO_OFF = true;
static constexpr gpio_num_t I2C_SDA_GPIO_NUM = GPIO_NUM_18;
static constexpr gpio_num_t I2C_SCL_GPIO_NUM = GPIO_NUM_1; // ***
static constexpr gpio_num_t DISPLAY_SCK_GPIO_NUM = GPIO_NUM_17;
static constexpr gpio_num_t DISPLAY_SDA_GPIO_NUM = GPIO_NUM_16;
static constexpr gpio_num_t DISPLAY_RES_GPIO_NUM = GPIO_NUM_6;
static constexpr gpio_num_t DISPLAY_DC_GPIO_NUM = GPIO_NUM_5;
static constexpr gpio_num_t DISPLAY_BLK_GPIO_NUM = GPIO_NUM_4;
static constexpr gpio_num_t ICM20948_SCLK_GPIO_NUM = GPIO_NUM_8;
static constexpr gpio_num_t ICM20948_SDO_GPIO_NUM = GPIO_NUM_14;
static constexpr gpio_num_t ICM20948_SDI_GPIO_NUM = GPIO_NUM_3;
static constexpr gpio_num_t ICM20948_NCS_GPIO_NUM = GPIO_NUM_12;
static constexpr gpio_num_t ICM20948_INT_GPIO_NUM = GPIO_NUM_13;
static constexpr ROBO_timer::tick_t BMP280_UPDATE_INTERVAL_MILLIS = 10;

// BASE
static ROBO_NVS_SPIFFS BASE_NVS;
static COPTER_settings BASE_settings(BASE_NVS);

extern "C" void app_main()
{
	// SYSTEM
	static COPTER SYSTEM_copter;
	COPTER_CLI& SYSTEM_CLI = COPTER_CLI::instance(BASE_settings);
	auto& SYSTEM_MQTT_topics = COPTER_MQTT_topics::instance();
	auto& SYSTEM_MQTT_processor = COPTER_MQTT_processor::instance(BASE_settings, SYSTEM_MQTT_topics, SYSTEM_copter);
	ROBO_BMP280 SYSTEM_BMP280(BASE_settings);
	ROBO_FC SYSTEM_FC;

	// DISPLAY
	ROBO_IPS_240x240_SPI DISPLAY(BASE_settings, DISPLAY_SCK_GPIO_NUM, DISPLAY_SDA_GPIO_NUM, DISPLAY_RES_GPIO_NUM, DISPLAY_DC_GPIO_NUM, DISPLAY_BLK_GPIO_NUM);
	ROBO_DISPLAY_WIFI DISPLAY_WIFI(BASE_settings, DISPLAY);
	ROBO_DISPLAY_MQTT DISPLAY_MQTT(BASE_settings, DISPLAY, SYSTEM_MQTT_processor);
	ROBO_IPS_240x240::position_t last_x_g{};
	ROBO_IPS_240x240::position_t last_y_g{};
	ROBO_IPS_240x240::position_t last_x_K_g{};
	ROBO_IPS_240x240::position_t last_y_K_g{};
	ROBO_IPS_240x240::position_t last_x_azimuth{};
	ROBO_IPS_240x240::position_t last_y_azimuth{};

	if (ESP_LOG_GPIO_OFF)
	{
		esp_log_level_set("gpio", ESP_LOG_NONE);
	}
	if (ESP_LOG_OFF)
	{
		esp_log_level_set("*", ESP_LOG_NONE);
	}

	// INITIALIZATION
	
	// BASE
	ROBO_GPIO::initialize();
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
//	ROBO_I2C::initialize(I2C_SDA_gpio_num, I2C_SCL_gpio_num);
	ESP_ERROR_CHECK(BASE_NVS.initialize());
	ESP_ERROR_CHECK(BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	ROBO_WIFI::connect(BASE_settings.WIFI_SSID(), BASE_settings.WIFI_password(), BASE_settings.device_name());
	SYSTEM_CLI.initialize();
	SYSTEM_MQTT_topics.set_SITE_UNIT(BASE_settings.MQTT_site(), BASE_settings.MQTT_unit());
	SYSTEM_MQTT_processor.initialize();
	/*
	SYSTEM_BMP280.set_interval_millis(BMP280_update_interval_millis);
	SYSTEM_BMP280.set_CONFIG(ROBO_BMP280::CONFIG::T_SB_0_5 | ROBO_BMP280::CONFIG::FILTER_x4);
	SYSTEM_BMP280.set_CTRL_MEAS(ROBO_BMP280::CTRL_MEAS::OSRS_T_16 | ROBO_BMP280::CTRL_MEAS::OSRS_P_16 | ROBO_BMP280::CTRL_MEAS::MODE_NORMAL);
	SYSTEM_BMP280.initialize();
	*/

	// DISPLAY
	DISPLAY.initialize();
	DISPLAY.clear();
	DISPLAY.set_font_scale(2);
	DISPLAY.set_rotation(1);
	DISPLAY.on();
	DISPLAY_WIFI.initialize();
	DISPLAY_MQTT.initialize();

	// CPU1 Task
	SYSTEM_FC.m_settings.m_SPI.m_SCLK_gpio_num = ICM20948_SCLK_GPIO_NUM;
	SYSTEM_FC.m_settings.m_SPI.m_SDO_gpio_num = ICM20948_SDO_GPIO_NUM;
	SYSTEM_FC.m_settings.m_SPI.m_SDI_gpio_num = ICM20948_SDI_GPIO_NUM;
	SYSTEM_FC.m_settings.m_SPI_ICM20948.m_NCS_gpio_num = ICM20948_NCS_GPIO_NUM;
	SYSTEM_FC.m_settings.m_SPI_ICM20948.m_INT_gpio_num = ICM20948_INT_GPIO_NUM;
	SYSTEM_FC.m_settings.m_ICM20948.m_SMPLRT_DIV = BASE_settings.ICM20948_SMPLRT_DIV();
	SYSTEM_FC.m_settings.m_ICM20948.m_FCHOICE = BASE_settings.ICM20948_FCHOICE();
	SYSTEM_FC.m_settings.m_ICM20948.m_GYRO_FS = BASE_settings.ICM20948_GYRO_FS();
	SYSTEM_FC.m_settings.m_ICM20948.m_GYRO_DLPFCFG = BASE_settings.ICM20948_GYRO_DLPFCFG();
	SYSTEM_FC.m_settings.m_ICM20948.m_ACCEL_FS = BASE_settings.ICM20948_ACCEL_FS();
	SYSTEM_FC.m_settings.m_ICM20948.m_ACCEL_DLPFCFG = BASE_settings.ICM20948_ACCEL_DLPFCFG();
	SYSTEM_FC.m_settings.m_IMU.m_SOR_deviation_g_float = BASE_settings.IMU_SOR_deviation_g_float();
	SYSTEM_FC.m_settings.m_IMU.m_SOR_counts = BASE_settings.IMU_SOR_counts();
	SYSTEM_FC.m_settings.m_IMU.m_K_gyroscope_float = BASE_settings.IMU_K_gyroscope_float();
	SYSTEM_FC.m_settings.m_calmag.m_degrees_1 = BASE_settings.calmag_degrees_1();
	SYSTEM_FC.m_settings.m_calmag.m_degrees_2 = BASE_settings.calmag_degrees_2();
	SYSTEM_FC.m_settings.m_calmag.m_vectors = BASE_settings.calmag_vectors();
	SYSTEM_FC.m_settings.m_calmag.m_offset_x = BASE_settings.calmag_offset_x();
	SYSTEM_FC.m_settings.m_calmag.m_offset_y = BASE_settings.calmag_offset_y();
	SYSTEM_FC.m_settings.m_calmag.m_offset_z = BASE_settings.calmag_offset_z();
	SYSTEM_FC.m_settings.m_calmag.m_gain_x = BASE_settings.calmag_gain_x();
	SYSTEM_FC.m_settings.m_calmag.m_gain_y = BASE_settings.calmag_gain_y();
	SYSTEM_FC.m_settings.m_calmag.m_gain_z = BASE_settings.calmag_gain_z();
	SYSTEM_FC.start();
	
	// MAIN LOOP
	for (;;)
	{
		// PROCESS

		// BASE
		if (BASE_settings.idle())
		{
			if (ROBO_flags::settings_changed.is_set_reset())
			{
				BASE_settings.write();
			}
		}
		BASE_settings.process();
		ROBO_date_time::set();

		// SYSTEM
		SYSTEM_CLI.process();
		SYSTEM_MQTT_processor.process();
//		SYSTEM_BMP280.process();

		// EVENTS
		if (SYSTEM_FC.idle())
		{
			ESP_LOGI(TAG, "FC: idle");
		}
		if (COPTER_CLI::s_commands::calmag.is_set_reset())
		{
			SYSTEM_FC.calmag();
		}
		if (SYSTEM_FC.calmag_started())
		{
			ESP_LOGI(TAG, "Magnetometer calibration started");
		}
		if (SYSTEM_FC.calmag_refused())
		{
			ESP_LOGI(TAG, "Magnetometer calibration refused");
		}
		if (SYSTEM_FC.calmag_done())
		{
			BASE_settings.set_calmag_offset_x(SYSTEM_FC.m_settings.m_calmag.m_offset_x);
			BASE_settings.set_calmag_offset_y(SYSTEM_FC.m_settings.m_calmag.m_offset_y);
			BASE_settings.set_calmag_offset_z(SYSTEM_FC.m_settings.m_calmag.m_offset_z);
			BASE_settings.set_calmag_gain_x(SYSTEM_FC.m_settings.m_calmag.m_gain_x);
			BASE_settings.set_calmag_gain_y(SYSTEM_FC.m_settings.m_calmag.m_gain_y);
			BASE_settings.set_calmag_gain_z(SYSTEM_FC.m_settings.m_calmag.m_gain_z);
			ESP_LOGI(TAG, "Magnetometer calibration done");
		}
		ROBO_FC::s_vectors FC_vectors;
		if (SYSTEM_FC.vectors(FC_vectors))
		{
			static constexpr const bool G_ENABLED = false;
			static constexpr const bool K_G_ENABLED = true;
			static constexpr const bool AZIMUTH_ENABLED = true;
			static constexpr const auto OFFSET_PIXELS = 120;
			static constexpr const auto MAX_PIXELS = 96;
			static constexpr const auto MAX_PIXELS_AZIMUTH = 100;
			static constexpr const auto SPOT_R_PIXELS = 1;
			const ROBO_math::vector v_g_pixels = FC_vectors.m_v_g.normalized() * float(MAX_PIXELS) + ROBO_math::vector(OFFSET_PIXELS, OFFSET_PIXELS, 0);
			const ROBO_math::vector v_K_g_pixels = FC_vectors.m_v_K_g * float(MAX_PIXELS) + ROBO_math::vector(OFFSET_PIXELS, OFFSET_PIXELS, 0);
			const ROBO_math::vector v_azimuth_pixels = FC_vectors.m_v_azimuth * float(MAX_PIXELS_AZIMUTH) + ROBO_math::vector(OFFSET_PIXELS, OFFSET_PIXELS, 0);
			const ROBO_IPS_240x240::position_t x_g = v_g_pixels.x();
			const ROBO_IPS_240x240::position_t y_g = v_g_pixels.y();
			const ROBO_IPS_240x240::position_t x_K_g = v_K_g_pixels.x();
			const ROBO_IPS_240x240::position_t y_K_g = v_K_g_pixels.y();
			const ROBO_IPS_240x240::position_t x_azimuth = v_azimuth_pixels.x();
			const ROBO_IPS_240x240::position_t y_azimuth = v_azimuth_pixels.y();
			if (x_g != last_x_g || y_g != last_y_g)
			{
				if (G_ENABLED && (x_g != last_x_g || y_g != last_y_g))
				{
					if (last_x_g != 0)
					{
						DISPLAY.fill_rectangle(last_x_g - SPOT_R_PIXELS, last_y_g - SPOT_R_PIXELS, SPOT_R_PIXELS * 2 + 1, SPOT_R_PIXELS * 2 + 1, ROBO_IPS_240x240::COLOR_BLACK);
					}
					DISPLAY.fill_rectangle(x_g - SPOT_R_PIXELS, y_g - SPOT_R_PIXELS, SPOT_R_PIXELS * 2 + 1, SPOT_R_PIXELS * 2 + 1, ROBO_IPS_240x240::COLOR_RED);
					last_x_g = x_g;
					last_y_g = y_g;
				}
			}
			if (x_K_g != last_x_K_g || y_K_g != last_y_K_g)
			{
				if (K_G_ENABLED && (x_K_g != last_x_K_g || y_K_g != last_y_K_g))
				{
					if (last_x_K_g != 0)
					{
						DISPLAY.fill_rectangle(last_x_K_g - SPOT_R_PIXELS, last_y_K_g - SPOT_R_PIXELS, SPOT_R_PIXELS * 2 + 1, SPOT_R_PIXELS * 2 + 1, ROBO_IPS_240x240::COLOR_BLACK);
					}
					DISPLAY.fill_rectangle(x_K_g - SPOT_R_PIXELS, y_K_g - SPOT_R_PIXELS, SPOT_R_PIXELS * 2 + 1, SPOT_R_PIXELS * 2 + 1, ROBO_IPS_240x240::COLOR_YELLOW);
					last_x_K_g = x_K_g;
					last_y_K_g = y_K_g;
				}
			}
			if (x_azimuth != last_x_azimuth || y_azimuth != last_y_azimuth)
			{
				if (AZIMUTH_ENABLED && (x_azimuth != last_x_azimuth || y_azimuth != last_y_azimuth))
				{
					if (last_x_azimuth != 0)
					{
						DISPLAY.fill_rectangle(last_x_azimuth - SPOT_R_PIXELS, last_y_azimuth - SPOT_R_PIXELS, SPOT_R_PIXELS * 2 + 1, SPOT_R_PIXELS * 2 + 1, ROBO_IPS_240x240::COLOR_BLACK);
					}
					DISPLAY.fill_rectangle(x_azimuth - SPOT_R_PIXELS, y_azimuth - SPOT_R_PIXELS, SPOT_R_PIXELS * 2 + 1, SPOT_R_PIXELS * 2 + 1, ROBO_IPS_240x240::COLOR_BLUE);
					last_x_azimuth = x_azimuth;
					last_y_azimuth = y_azimuth;
				}
			}
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DISPLAY
		DISPLAY.process();
		DISPLAY_WIFI.process();
		DISPLAY_MQTT.process();

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		if (MAIN_DELAY_MILLIS)
		{
			vTaskDelay(pdMS_TO_TICKS(MAIN_DELAY_MILLIS));
		}
		else
		{
			esp_task_wdt_reset();
		}
	}
}
