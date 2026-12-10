#include <esp_task_wdt.h>
#include <esp_log.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "_ROBO/esp.h"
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

const char* FIRMWARE_VERSION = "2.0.2";

static constexpr auto TAG{"WST"};
static constexpr TickType_t APP_MAIN_DELAY_MILLIS{10};
static constexpr gpio_num_t I2C_SDA_GPIO_NUM{GPIO_NUM_2};
static constexpr gpio_num_t I2C_SCL_GPIO_NUM{GPIO_NUM_3};

// BASE
static ROBO_NVS_SPIFFS BASE_NVS;
static WST_settings BASE_settings(BASE_NVS);

// SYSTEM
static ROBO_SNTP_protocol SYSTEM_SNTP_protocol(BASE_settings);
ROBO_SNTP& SYSTEM_SNTP = ROBO_SNTP::instance(BASE_settings, SYSTEM_SNTP_protocol);
static ROBO_SHT30 SYSTEM_SHT30(BASE_settings);
static WST SYSTEM_WST(SYSTEM_SHT30);
WST_CLI& SYSTEM_CLI = WST_CLI::instance(BASE_settings, SYSTEM_WST);
static auto& SYSTEM_MQTT_topics = WST_MQTT_topics::instance();
static auto& SYSTEM_MQTT_processor = WST_MQTT_processor::instance(BASE_settings, SYSTEM_MQTT_topics, SYSTEM_WST);

extern "C" void app_main()
{
	// INiTIALIZATION

	// BASE
	ROBO_GPIO::initialize();
	ROBO_NVS::initialize();
	ROBO_SPIFFS::mount();
	ROBO_ERROR_CHECK(ROBO_I2C::initialize(I2C_SDA_GPIO_NUM, I2C_SCL_GPIO_NUM));
	ROBO_ERROR_CHECK(BASE_NVS.initialize());
	ROBO_ERROR_CHECK(BASE_settings.initialize());
	ROBO_flags::settings_changed.set();
	ROBO_date_time::TZ_set(BASE_settings.TZ());
	ROBO_date_time::set();

	// SYSTEM
	ROBO_WIFI::connect(BASE_settings.WIFI_SSID(), BASE_settings.WIFI_password(), BASE_settings.device_name());
	if (const esp_err_t err = SYSTEM_SHT30.initialize(); err != ESP_OK)
	{
		ESP_LOGW(TAG, "SHT30 init failed: %s", esp_err_to_name(err));
	}
	SYSTEM_SHT30.set_interval_seconds(BASE_settings.update_interval());
	SYSTEM_SNTP_protocol.initialize();
	SYSTEM_SNTP.initialize();
	ROBO_ERROR_CHECK(SYSTEM_CLI.initialize());
	SYSTEM_MQTT_topics.set_SITE_UNIT(BASE_settings.MQTT_site(), BASE_settings.MQTT_unit());
	ROBO_ERROR_CHECK(SYSTEM_MQTT_processor.initialize());

	// MAIN LOOP
	for (;;)
	{
		// PROCESS

		// BASE
		ROBO_date_time::set();
		if (BASE_settings.idle())
		{
			if (ROBO_flags::settings_changed.is_set_reset())
			{
				BASE_settings.write();
			}
		}
		BASE_settings.process();

		// SYSTEM
		SYSTEM_SHT30.process();
		SYSTEM_SNTP.process();
		SYSTEM_CLI.process();
		SYSTEM_MQTT_processor.process();

		// EVENTS
		if (SYSTEM_SHT30.ready())
		{
			WST_MQTT_processor::m_publish.set();
		}
		if (ROBO_flags::restart.is_set_reset())
		{
			esp_restart();
		}

		// DEBUG: loop micros
		ROBO_debug::set_loop_micros();

		// DELAY
		if (APP_MAIN_DELAY_MILLIS)
		{
			vTaskDelay(pdMS_TO_TICKS(APP_MAIN_DELAY_MILLIS));
		}
		else
		{
			esp_task_wdt_reset();
		}
	}
}
