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

static constexpr auto __TAG = "COPTER";
const char* __firmware_version = "0.0.2";

static constexpr TickType_t __MAIN_delay_millis = 1;
static constexpr bool __ESP_LOG_off = false;
static constexpr bool __ESP_LOG_GPIO_off = true;
static constexpr gpio_num_t __I2C_SDA_gpio_num = GPIO_NUM_18;
static constexpr gpio_num_t __I2C_SCL_gpio_num = GPIO_NUM_1; // ***
static constexpr gpio_num_t __DISPLAY_SCK_GPIO_num = GPIO_NUM_17;
static constexpr gpio_num_t __DISPLAY_SDA_GPIO_num = GPIO_NUM_16;
static constexpr gpio_num_t __DISPLAY_RES_GPIO_num = GPIO_NUM_6;
static constexpr gpio_num_t __DISPLAY_DC_GPIO_num = GPIO_NUM_5;
static constexpr gpio_num_t __DISPLAY_BLK_GPIO_num = GPIO_NUM_4;
static constexpr gpio_num_t __ICM20948_SCLK_gpio_num = GPIO_NUM_8;
static constexpr gpio_num_t __ICM20948_SDO_gpio_num = GPIO_NUM_14;
static constexpr gpio_num_t __ICM20948_SDI_gpio_num = GPIO_NUM_3;
static constexpr gpio_num_t __ICM20948_NCS_gpio_num = GPIO_NUM_12;
static constexpr gpio_num_t __ICM20948_INT_gpio_num = GPIO_NUM_13;
static constexpr ROBO_timer::__type __BMP280_update_interval_millis = 10;

// BASE
static ROBO_NVS_SPIFFS _BASE_NVS;
static COPTER_settings _BASE_settings(_BASE_NVS);

extern "C" void app_main()
{
	// SYSTEM
	ROBO_WIFI _SYSTEM_WIFI(_BASE_settings);
	static COPTER _SYSTEM_copter;
	COPTER_CLI _SYSTEM_CLI(_BASE_settings);
	auto& _SYSTEM_MQTT_topics = COPTER_MQTT_topics::instance();
	auto& _SYSTEM_MQTT_processor = COPTER_MQTT_processor::instance(_BASE_settings, _SYSTEM_MQTT_topics, _SYSTEM_copter);
	ROBO_BMP280 _SYSTEM_BMP280(_BASE_settings);
	ROBO_FC _SYSTEM_FC;

	// DISPLAY
	ROBO_IPS_240x240_SPI _DISPLAY(_BASE_settings, __DISPLAY_SCK_GPIO_num, __DISPLAY_SDA_GPIO_num, __DISPLAY_RES_GPIO_num, __DISPLAY_DC_GPIO_num, __DISPLAY_BLK_GPIO_num);
	ROBO_DISPLAY_WIFI _DISPLAY_WIFI(_BASE_settings, _DISPLAY);
	ROBO_DISPLAY_MQTT _DISPLAY_MQTT(_BASE_settings, _DISPLAY, _SYSTEM_MQTT_processor);
	ROBO_IPS_240x240::__type_position _last_x_g{};
	ROBO_IPS_240x240::__type_position _last_y_g{};
	ROBO_IPS_240x240::__type_position _last_x_K_g{};
	ROBO_IPS_240x240::__type_position _last_y_K_g{};
	ROBO_IPS_240x240::__type_position _last_x_azimuth{};
	ROBO_IPS_240x240::__type_position _last_y_azimuth{};

	if (__ESP_LOG_GPIO_off)
	{
		esp_log_level_set("gpio", ESP_LOG_NONE);
	}
	if (__ESP_LOG_off)
	{
		esp_log_level_set("*", ESP_LOG_NONE);
	}

	// INITIALIZATION
	
	// BASE
	ROBO_GPIO::initialize();
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
//	ROBO_I2C::initialize(__I2C_SDA_gpio_num, __I2C_SCL_gpio_num);
	ESP_ERROR_CHECK(_BASE_NVS.initialize());
	ESP_ERROR_CHECK(_BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(_BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	_SYSTEM_WIFI.initialize();
	_SYSTEM_CLI.initialize();
	_SYSTEM_MQTT_topics.set_SITE_UNIT(_BASE_settings.MQTT_site(), _BASE_settings.MQTT_unit());
	_SYSTEM_MQTT_processor.initialize();
	/*
	_SYSTEM_BMP280.set_interval_millis(__BMP280_update_interval_millis);
	_SYSTEM_BMP280.set_CONFIG(ROBO_BMP280::__CONFIG::T_SB_0_5 | ROBO_BMP280::__CONFIG::FILTER_x4);
	_SYSTEM_BMP280.set_CTRL_MEAS(ROBO_BMP280::__CTRL_MEAS::OSRS_T_16 | ROBO_BMP280::__CTRL_MEAS::OSRS_P_16 | ROBO_BMP280::__CTRL_MEAS::MODE_NORMAL);
	_SYSTEM_BMP280.initialize();
	*/

	// DISPLAY
	_DISPLAY.initialize();
	_DISPLAY.clear();
	_DISPLAY.set_font_scale(2);
	_DISPLAY.set_rotation(1);
	_DISPLAY.on();
	_DISPLAY_WIFI.initialize();
	_DISPLAY_MQTT.initialize();

	// CPU1 Task
	_SYSTEM_FC._settings._SPI._SCLK_gpio_num = __ICM20948_SCLK_gpio_num;
	_SYSTEM_FC._settings._SPI._SDO_gpio_num = __ICM20948_SDO_gpio_num;
	_SYSTEM_FC._settings._SPI._SDI_gpio_num = __ICM20948_SDI_gpio_num;
	_SYSTEM_FC._settings._SPI_ICM20948._NCS_gpio_num = __ICM20948_NCS_gpio_num;
	_SYSTEM_FC._settings._SPI_ICM20948._INT_gpio_num = __ICM20948_INT_gpio_num;
	_SYSTEM_FC._settings._ICM20948._SMPLRT_DIV = _BASE_settings.ICM20948_SMPLRT_DIV();
	_SYSTEM_FC._settings._ICM20948._FCHOICE = _BASE_settings.ICM20948_FCHOICE();
	_SYSTEM_FC._settings._ICM20948._GYRO_FS = _BASE_settings.ICM20948_GYRO_FS();
	_SYSTEM_FC._settings._ICM20948._GYRO_DLPFCFG = _BASE_settings.ICM20948_GYRO_DLPFCFG();
	_SYSTEM_FC._settings._ICM20948._ACCEL_FS = _BASE_settings.ICM20948_ACCEL_FS();
	_SYSTEM_FC._settings._ICM20948._ACCEL_DLPFCFG = _BASE_settings.ICM20948_ACCEL_DLPFCFG();
	_SYSTEM_FC._settings._IMU._SOR_deviation_g_float = _BASE_settings.IMU_SOR_deviation_g_float();
	_SYSTEM_FC._settings._IMU._SOR_counts = _BASE_settings.IMU_SOR_counts();
	_SYSTEM_FC._settings._IMU._K_gyroscope_float = _BASE_settings.IMU_K_gyroscope_float();
	_SYSTEM_FC._settings._calmag._degrees_1 = _BASE_settings.calmag_degrees_1();
	_SYSTEM_FC._settings._calmag._degrees_2 = _BASE_settings.calmag_degrees_2();
	_SYSTEM_FC._settings._calmag._vectors = _BASE_settings.calmag_vectors();
	_SYSTEM_FC._settings._calmag._offset_x = _BASE_settings.calmag_offset_x();
	_SYSTEM_FC._settings._calmag._offset_y = _BASE_settings.calmag_offset_y();
	_SYSTEM_FC._settings._calmag._offset_z = _BASE_settings.calmag_offset_z();
	_SYSTEM_FC._settings._calmag._gain_x = _BASE_settings.calmag_gain_x();
	_SYSTEM_FC._settings._calmag._gain_y = _BASE_settings.calmag_gain_y();
	_SYSTEM_FC._settings._calmag._gain_z = _BASE_settings.calmag_gain_z();
	_SYSTEM_FC.start();
	
	// MAIN LOOP
	for (;;)
	{
		// PROCESS

		// BASE
		if (_BASE_settings.idle())
		{
			if (ROBO_flags::settings_changed.is_set_reset())
			{
				_BASE_settings.write();
			}
		}
		_BASE_settings.process();
		ROBO_date_time::set();

		// SYSTEM
		_SYSTEM_WIFI.process();
		_SYSTEM_CLI.process();
		_SYSTEM_MQTT_processor.process();
//		_SYSTEM_BMP280.process();

		// EVENTS
		if (_SYSTEM_FC.idle())
		{
			ESP_LOGI(__TAG, "FC: idle");
		}
		if (COPTER_CLI::__commands::calmag.is_set_reset())
		{
			_SYSTEM_FC.calmag();
		}
		if (_SYSTEM_FC.calmag_started())
		{
			ESP_LOGI(__TAG, "Magnetometer calibration started");
		}
		if (_SYSTEM_FC.calmag_refused())
		{
			ESP_LOGI(__TAG, "Magnetometer calibration refused");
		}
		if (_SYSTEM_FC.calmag_done())
		{
			_BASE_settings.set_calmag_offset_x(_SYSTEM_FC._settings._calmag._offset_x);
			_BASE_settings.set_calmag_offset_y(_SYSTEM_FC._settings._calmag._offset_y);
			_BASE_settings.set_calmag_offset_z(_SYSTEM_FC._settings._calmag._offset_z);
			_BASE_settings.set_calmag_gain_x(_SYSTEM_FC._settings._calmag._gain_x);
			_BASE_settings.set_calmag_gain_y(_SYSTEM_FC._settings._calmag._gain_y);
			_BASE_settings.set_calmag_gain_z(_SYSTEM_FC._settings._calmag._gain_z);
			ESP_LOGI(__TAG, "Magnetometer calibration done");
		}
		ROBO_FC::__vectors _FC_vectors;
		if (_SYSTEM_FC.vectors(_FC_vectors))
		{
			static constexpr const bool __g_enabled = false;
			static constexpr const bool __K_g_enabled = true;
			static constexpr const bool __azimuth_enabled = true;
			static constexpr const auto __offset_pixels = 120;
			static constexpr const auto __max_pixels = 96;
			static constexpr const auto __max_pixels_azimuth = 100;
			static constexpr const auto __spot_R_pixels = 1;
			const ROBO_math::vector v_g_pixels = _FC_vectors._v_g.normalized() * float(__max_pixels) + ROBO_math::vector(__offset_pixels, __offset_pixels, 0);
			const ROBO_math::vector v_K_g_pixels = _FC_vectors._v_K_g * float(__max_pixels) + ROBO_math::vector(__offset_pixels, __offset_pixels, 0);
			const ROBO_math::vector v_azimuth_pixels = _FC_vectors._v_azimuth * float(__max_pixels_azimuth) + ROBO_math::vector(__offset_pixels, __offset_pixels, 0);
			const ROBO_IPS_240x240::__type_position x_g = v_g_pixels.x();
			const ROBO_IPS_240x240::__type_position y_g = v_g_pixels.y();
			const ROBO_IPS_240x240::__type_position x_K_g = v_K_g_pixels.x();
			const ROBO_IPS_240x240::__type_position y_K_g = v_K_g_pixels.y();
			const ROBO_IPS_240x240::__type_position x_azimuth = v_azimuth_pixels.x();
			const ROBO_IPS_240x240::__type_position y_azimuth = v_azimuth_pixels.y();
			if (x_g != _last_x_g || y_g != _last_y_g)
			{
				if (__g_enabled && (x_g != _last_x_g || y_g != _last_y_g))
				{
					if (_last_x_g != 0)
					{
						_DISPLAY.fill_rectangle(_last_x_g - __spot_R_pixels, _last_y_g - __spot_R_pixels, __spot_R_pixels * 2 + 1, __spot_R_pixels * 2 + 1, ROBO_IPS_240x240::__color_BLACK);
					}
					_DISPLAY.fill_rectangle(x_g - __spot_R_pixels, y_g - __spot_R_pixels, __spot_R_pixels * 2 + 1, __spot_R_pixels * 2 + 1, ROBO_IPS_240x240::__color_RED);
					_last_x_g = x_g;
					_last_y_g = y_g;
				}
			}
			if (x_K_g != _last_x_K_g || y_K_g != _last_y_K_g)
			{
				if (__K_g_enabled && (x_K_g != _last_x_K_g || y_K_g != _last_y_K_g))
				{
					if (_last_x_K_g != 0)
					{
						_DISPLAY.fill_rectangle(_last_x_K_g - __spot_R_pixels, _last_y_K_g - __spot_R_pixels, __spot_R_pixels * 2 + 1, __spot_R_pixels * 2 + 1, ROBO_IPS_240x240::__color_BLACK);
					}
					_DISPLAY.fill_rectangle(x_K_g - __spot_R_pixels, y_K_g - __spot_R_pixels, __spot_R_pixels * 2 + 1, __spot_R_pixels * 2 + 1, ROBO_IPS_240x240::__color_YELLOW);
					_last_x_K_g = x_K_g;
					_last_y_K_g = y_K_g;
				}
			}
			if (x_azimuth != _last_x_azimuth || y_azimuth != _last_y_azimuth)
			{
				if (__azimuth_enabled && (x_azimuth != _last_x_azimuth || y_azimuth != _last_y_azimuth))
				{
					if (_last_x_azimuth != 0)
					{
						_DISPLAY.fill_rectangle(_last_x_azimuth - __spot_R_pixels, _last_y_azimuth - __spot_R_pixels, __spot_R_pixels * 2 + 1, __spot_R_pixels * 2 + 1, ROBO_IPS_240x240::__color_BLACK);
					}
					_DISPLAY.fill_rectangle(x_azimuth - __spot_R_pixels, y_azimuth - __spot_R_pixels, __spot_R_pixels * 2 + 1, __spot_R_pixels * 2 + 1, ROBO_IPS_240x240::__color_BLUE);
					_last_x_azimuth = x_azimuth;
					_last_y_azimuth = y_azimuth;
				}
			}
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DISPLAY
		_DISPLAY.process();
		_DISPLAY_WIFI.process();
		_DISPLAY_MQTT.process();

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		if (__MAIN_delay_millis)
		{
			vTaskDelay(pdMS_TO_TICKS(__MAIN_delay_millis));
		}
		else
		{
			esp_task_wdt_reset();
		}
	}
}
