#include <esp_task_wdt.h>
#include <esp_log.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/I2C.h"
#include "_ROBO/GPIO.h"
#include "_ROBO/debug.h"
#include "_ROBO/flags.h"
#include "_ROBO/SPIFFS.h"
#include "_ROBO/NVS.h"
#include "_ROBO/NVS_SPIFFS.h"
#include "_ROBO/date_time.h"
#include "_ROBO/WIFI.h"
#include "_ROBO/SHT30.h"
#include "_ROBO/SNTP_protocol.h"
#include "_ROBO/SNTP.h"
#include "_ROBO/_WST/globals.h"
#include "_ROBO/_WST/settings.h"
#include "_ROBO/_WST/WST.h"
#include "_ROBO/_WST/CLI.h"
#include "_ROBO/_WST/_MQTT/processor.h"

const char* __firmware_version = "2.0.1";

static constexpr auto __TAG = "WST";
static constexpr TickType_t __app_main_delay_millis = 10;
static constexpr gpio_num_t __I2C_SDA_gpio_num = GPIO_NUM_2;
static constexpr gpio_num_t __I2C_SCL_gpio_num = GPIO_NUM_3;

// BASE
static ROBO_NVS_SPIFFS _BASE_NVS;
static WST_settings _BASE_settings(_BASE_NVS);

// SYSTEM
static ROBO_WIFI _SYSTEM_WIFI(_BASE_settings);
static ROBO_SNTP_protocol _SYSTEM_SNTP_protocol(_BASE_settings);
static ROBO_SNTP _SYSTEM_SNTP(_BASE_settings, _SYSTEM_SNTP_protocol);
static ROBO_SHT30 _SYSTEM_SHT30(_BASE_settings);
static WST _SYSTEM_WST(_SYSTEM_SHT30);
static WST_CLI _SYSTEM_CLI(_BASE_settings, _SYSTEM_WST);
static auto& _SYSTEM_MQTT_topics = WST_MQTT_topics::instance();
static auto& _SYSTEM_MQTT_processor = WST_MQTT_processor::instance(_BASE_settings, _SYSTEM_MQTT_topics, _SYSTEM_WST);

extern "C" void app_main()
{
	// INiTIALIZATION

	// BASE
	ROBO_GPIO::initialize();
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
	ESP_ERROR_CHECK(ROBO_I2C::initialize(__I2C_SDA_gpio_num, __I2C_SCL_gpio_num));
	ESP_ERROR_CHECK(_BASE_NVS.initialize());
	ESP_ERROR_CHECK(_BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(_BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	_SYSTEM_WIFI.initialize();
	if (const esp_err_t err = _SYSTEM_SHT30.initialize(); err != ESP_OK)
	{
		ESP_LOGW(__TAG, "SHT30 init failed: %s", esp_err_to_name(err));
	}
	_SYSTEM_SHT30.set_interval_seconds(_BASE_settings.update_interval());
	_SYSTEM_SNTP_protocol.initialize();
	_SYSTEM_SNTP.initialize();
	ESP_ERROR_CHECK(_SYSTEM_CLI.initialize());
	_SYSTEM_MQTT_topics.set_SITE_UNIT(_BASE_settings.MQTT_site(), _BASE_settings.MQTT_unit());
	ESP_ERROR_CHECK(_SYSTEM_MQTT_processor.initialize());

	// MAIN LOOP
	for (;;)
	{
		// PROCESS

		// BASE
		ROBO_date_time::set();
		if (_BASE_settings.idle())
		{
			if (ROBO_flags::settings_changed.is_set_reset())
			{
				_BASE_settings.write();
			}
		}
		_BASE_settings.process();

		// SYSTEM
		_SYSTEM_WIFI.process();
		_SYSTEM_SHT30.process();
		_SYSTEM_SNTP.process();
		_SYSTEM_CLI.process();
		_SYSTEM_MQTT_processor.process();

		// EVENTS
		if (_SYSTEM_SHT30.ready())
		{
			WST_MQTT_processor::_publish.set();
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		if (__app_main_delay_millis)
		{
			vTaskDelay(pdMS_TO_TICKS(__app_main_delay_millis));
		}
		else
		{
			esp_task_wdt_reset();
		}
	}
}
