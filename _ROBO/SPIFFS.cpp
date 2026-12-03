#include "SPIFFS.h"

#include <esp_spiffs.h>

namespace ROBO_SPIFFS
{
	static bool _mounted{false};
	void mount()
	{
		if (_mounted)
		{
			return;
		}
		esp_vfs_spiffs_conf_t _esp_vfs_spiffs_conf{};
		_esp_vfs_spiffs_conf.base_path = BASE_PATH;
		_esp_vfs_spiffs_conf.partition_label = nullptr;
		_esp_vfs_spiffs_conf.max_files = MAX_FILES;
		_esp_vfs_spiffs_conf.format_if_mount_failed = FORMAT_IF_MOUNT_FAILED;
		ESP_ERROR_CHECK(esp_vfs_spiffs_register(&_esp_vfs_spiffs_conf));
		ESP_ERROR_CHECK(esp_spiffs_check(_esp_vfs_spiffs_conf.partition_label));
		_mounted = true;
	}
	bool mounted()
	{
		return _mounted;
	}
}
