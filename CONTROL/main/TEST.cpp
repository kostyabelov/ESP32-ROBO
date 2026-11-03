#include "_ROBO/common.h"

static constexpr TickType_t __app_main_iteration_delay_ms = 100;
static constexpr auto TAG = "TEST";

extern "C" void app_main()
{
	ROBO_USBCDC::initialize();
	ROBO_USBCDC::console();
	for (;;)
	{
        ESP_LOGI(TAG, "USB");
		vTaskDelay(__app_main_iteration_delay_ms / portTICK_PERIOD_MS );
	}
}
