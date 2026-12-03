#include "_ROBO/common.h"

static constexpr TickType_t APP_MAIN_ITERATION_DELAY_MS = 100;
static constexpr auto TAG = "TEST";

extern "C" void app_main()
{
	ROBO_USBCDC::initialize();
	ROBO_USBCDC::console();
	for (;;)
	{
        ESP_LOGI(TAG, "USB");
		vTaskDelay(APP_MAIN_ITERATION_DELAY_MS / portTICK_PERIOD_MS );
	}
}
