#pragma once

#include <string>
#include "esp_http_client.h"
#include "esp_ota_ops.h"

namespace ROBO_FWOTA
{
	static constexpr auto __TAG = "FWOTA";
	static constexpr auto __buffer_size = 8192;
	int HTTP_open(const std::string& host, const uint16_t port, const std::string& binary);
	int HTTP_read();
	void HTTP_close();
	void OTA_abort();
	esp_err_t OTA_finish();
	esp_err_t OTA_set_boot_partition();
	esp_err_t OTA_start(const int content_length);
	esp_err_t OTA_write();
}
