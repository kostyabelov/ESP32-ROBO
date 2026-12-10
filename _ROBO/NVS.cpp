#include "NVS.h"
#include <nvs_flash.h>
#include "esp.h"

namespace ROBO_NVS
{
	void initialize()
	{
		esp_err_t err = nvs_flash_init();
		if (ESP_ERR_NVS_NO_FREE_PAGES == err || ESP_ERR_NVS_NEW_VERSION_FOUND == err)
		{
			ROBO_ERROR_CHECK(nvs_flash_erase());
			err = nvs_flash_init();
		}
		ROBO_ERROR_CHECK(err);
	}
}
