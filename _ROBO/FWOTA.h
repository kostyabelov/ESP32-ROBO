#pragma once

#include <string>
#include "esp_http_client.h"
#include "esp_ota_ops.h"

namespace ROBO_FWOTA
{
	static constexpr auto __TAG = "FWOTA";
	static constexpr auto __buffer_size = 8192;
	extern esp_ota_handle_t _esp_ota_handle;
	extern const esp_partition_t* _update_partition;
	extern esp_http_client_handle_t _esp_http_client_handle;
	extern char _buffer[__buffer_size];
	extern int _bytes_read;
	esp_err_t HTTP_open(const std::string& host, const uint16_t port, const std::string& binary);
	int HTTP_read();
	void HTTP_close();
	void OTA_abort();
	esp_err_t OTA_finish();
	esp_err_t OTA_set_boot_partition();
	esp_err_t OTA_start(int content_length);
	esp_err_t OTA_write();
}
