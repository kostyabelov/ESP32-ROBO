#include "SPIFFS.h"
#include "esp.h"

#include <esp_spiffs.h>

namespace ROBO_SPIFFS
{
	static bool is_mounted{false};
	void mount()
	{
		if (is_mounted)
		{
			return;
		}
		esp_vfs_spiffs_conf_t esp_vfs_spiffs_conf{};
		esp_vfs_spiffs_conf.base_path = BASE_PATH;
		esp_vfs_spiffs_conf.partition_label = nullptr;
		esp_vfs_spiffs_conf.max_files = MAX_FILES;
		esp_vfs_spiffs_conf.format_if_mount_failed = FORMAT_IF_MOUNT_FAILED;
		ROBO_ERROR_CHECK(esp_vfs_spiffs_register(&esp_vfs_spiffs_conf));
		ROBO_ERROR_CHECK(esp_spiffs_check(esp_vfs_spiffs_conf.partition_label));
		is_mounted = true;
	}
	bool mounted()
	{
		return is_mounted;
	}
}
