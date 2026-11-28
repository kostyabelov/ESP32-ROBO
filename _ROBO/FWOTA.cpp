#include "FWOTA.h"
#include <limits>

namespace ROBO_FWOTA
{
	static esp_ota_handle_t _esp_ota_handle{};
	static const esp_partition_t* _update_partition{};
	static esp_http_client_handle_t _esp_http_client_handle{};
	static char _buffer[__buffer_size]{};
	static int _bytes_read{};
	int HTTP_open(const std::string& host, const uint16_t port, const std::string& binary)
	{
		HTTP_close();
		esp_http_client_config_t config{};
		config.host = host.c_str();
		config.port = port;
		config.path = binary.c_str();
		config.method =  HTTP_METHOD_GET;
		config.disable_auto_redirect = true;
		_esp_http_client_handle = esp_http_client_init(&config);
		if (_esp_http_client_handle == nullptr)
		{
			return -1;
		}
		if (esp_http_client_open(_esp_http_client_handle, 0) != ESP_OK)
		{
			HTTP_close();
			return -1;
		}
		const auto content_length = esp_http_client_fetch_headers(_esp_http_client_handle);
		if (content_length <= 0 || esp_http_client_get_status_code(_esp_http_client_handle) != 200 || content_length > std::numeric_limits<int>::max())
		{
			HTTP_close();
			return -1;
		}

		return static_cast<int>(content_length);
	}
	int HTTP_read()
	{
		if (_esp_http_client_handle == nullptr)
		{
			_bytes_read = 0;
			return -1;
		}
		_bytes_read = esp_http_client_read(_esp_http_client_handle, _buffer, __buffer_size);
		return _bytes_read;
	}
	void HTTP_close()
	{
		if (_esp_http_client_handle)
		{
			esp_http_client_cleanup(_esp_http_client_handle);
			_esp_http_client_handle = {};
		}
		_bytes_read = 0;
	}
	void OTA_abort()
	{
		if (_esp_ota_handle)
		{
			esp_ota_abort(_esp_ota_handle);
			_esp_ota_handle = {};
		}
	}
	esp_err_t OTA_finish()
	{
		const esp_err_t err = esp_ota_end(_esp_ota_handle);
		_esp_ota_handle = {};
		return err;
	}
	esp_err_t OTA_set_boot_partition()
	{
		return esp_ota_set_boot_partition(_update_partition);
	}
	esp_err_t OTA_start(const int content_length)
	{
		if (_esp_ota_handle)
		{
			return ESP_ERR_INVALID_STATE;
		}
		_update_partition = esp_ota_get_next_update_partition(nullptr);
		if (_update_partition == nullptr)
		{
			return ESP_ERR_NOT_FOUND;
		}
		if (content_length <= 0 || static_cast<std::size_t>(content_length) > _update_partition->size)
		{
			return ESP_ERR_INVALID_SIZE;
		}
		esp_ota_handle_t handle{};
		const esp_err_t err = esp_ota_begin(_update_partition, OTA_WITH_SEQUENTIAL_WRITES, &handle);
		if (err == ESP_OK)
		{
			_esp_ota_handle = handle;
		}
		return err;
	}
	esp_err_t OTA_write()
	{
		if (!_esp_ota_handle)
		{
			return ESP_ERR_INVALID_STATE;
		}
		if (_bytes_read <= 0)
		{
			return ESP_FAIL;
		}

		return esp_ota_write(_esp_ota_handle, _buffer, _bytes_read);
	}
}
