#include "FWOTA.h"
#include <limits>

namespace ROBO_FWOTA
{
	static esp_ota_handle_t esp_ota_handle{};
	static const esp_partition_t* update_partition{};
	static esp_http_client_handle_t esp_http_client_handle{};
	static char buffer[BUFFER_SIZE]{};
	static int bytes_read{};
	int HTTP_open(const std::string& host, const uint16_t port, const std::string& binary)
	{
		HTTP_close();
		esp_http_client_config_t config{};
		config.host = host.c_str();
		config.port = port;
		config.path = binary.c_str();
		config.method =  HTTP_METHOD_GET;
		config.disable_auto_redirect = true;
		esp_http_client_handle = esp_http_client_init(&config);
		if (esp_http_client_handle == nullptr)
		{
			return -1;
		}
		if (esp_http_client_open(esp_http_client_handle, 0) != ESP_OK)
		{
			HTTP_close();
			return -1;
		}
		const auto content_length = esp_http_client_fetch_headers(esp_http_client_handle);
		if (content_length <= 0 || esp_http_client_get_status_code(esp_http_client_handle) != 200 || content_length > std::numeric_limits<int>::max())
		{
			HTTP_close();
			return -1;
		}

		return static_cast<int>(content_length);
	}
	int HTTP_read()
	{
		if (esp_http_client_handle == nullptr)
		{
			bytes_read = 0;
			return -1;
		}
		bytes_read = esp_http_client_read(esp_http_client_handle, buffer, BUFFER_SIZE);
		return bytes_read;
	}
	void HTTP_close()
	{
		if (esp_http_client_handle)
		{
			esp_http_client_cleanup(esp_http_client_handle);
			esp_http_client_handle = {};
		}
		bytes_read = 0;
	}
	void OTA_abort()
	{
		if (esp_ota_handle)
		{
			esp_ota_abort(esp_ota_handle);
			esp_ota_handle = {};
		}
	}
	esp_err_t OTA_finish()
	{
		const esp_err_t err = esp_ota_end(esp_ota_handle);
		esp_ota_handle = {};
		return err;
	}
	esp_err_t OTA_set_boot_partition()
	{
		return esp_ota_set_boot_partition(update_partition);
	}
	esp_err_t OTA_start(const int content_length)
	{
		if (esp_ota_handle)
		{
			return ESP_ERR_INVALID_STATE;
		}
		update_partition = esp_ota_get_next_update_partition(nullptr);
		if (update_partition == nullptr)
		{
			return ESP_ERR_NOT_FOUND;
		}
		if (content_length <= 0 || static_cast<std::size_t>(content_length) > update_partition->size)
		{
			return ESP_ERR_INVALID_SIZE;
		}
		esp_ota_handle_t handle{};
		const esp_err_t err = esp_ota_begin(update_partition, OTA_WITH_SEQUENTIAL_WRITES, &handle);
		if (err == ESP_OK)
		{
			esp_ota_handle = handle;
		}
		return err;
	}
	esp_err_t OTA_write()
	{
		if (!esp_ota_handle)
		{
			return ESP_ERR_INVALID_STATE;
		}
		if (bytes_read <= 0)
		{
			return ESP_FAIL;
		}

		return esp_ota_write(esp_ota_handle, buffer, bytes_read);
	}
}
