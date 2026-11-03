#include "NVS_SPIFFS.h"
#include <fcntl.h>
#include <cstring>
#include <esp_attr.h>
#include <esp_log.h>
#include "SPIFFS.h"

bool ROBO_NVS_SPIFFS::detect() const
{
	return _initialized;
}

esp_err_t ROBO_NVS_SPIFFS::initialize()
{
	if (ROBO_SPIFFS::mounted())
	{
		DMA_ATTR static struct stat file_stat = {};
		if (stat(__FILE, &file_stat) == 0)
		{
			if (__SIZE == file_stat.st_size)
			{
				ESP_LOGI(__TAG, "correct file exists");
				_initialized = true;
				return ESP_OK;
			}
			else
			{
				ESP_LOGW(__TAG, "incorrect file size");
				if (unlink(__FILE))
				{
					return ESP_FAIL;
				}
			}
		}
		else if (errno != ENOENT)
		{
			ESP_LOGE(__TAG, "stat failed: %s", strerror(errno));
			return ESP_FAIL;
		}
		int fd = open(__FILE, O_CREAT | O_APPEND | O_RDWR, 0666);
		if (fd != -1)
		{
			DMA_ATTR static uint8_t buffer[__SIZE];
			memset(buffer, 0, __SIZE);
			int ret = ::write(fd, buffer, __SIZE);
			close(fd);
			if (__SIZE == ret)
			{
				ESP_LOGI(__TAG, "new file created");
				_initialized = true;
			}
			else
			{
				ESP_LOGE(__TAG, "can not write file");
				return ESP_FAIL;
			}
		}
		else
		{
			ESP_LOGE(__TAG, "can not open file");
			return ESP_FAIL;
		}
	}
	else
	{
		return ESP_FAIL;
	}
	return ESP_OK;
}

void ROBO_NVS_SPIFFS::process_raw()
{
}

void ROBO_NVS_SPIFFS::read(const off_t offset, const size_t size, uint8_t* data)
{
	if (!detect())
	{
		return;
	}
	while (true)
	{
		int fd = open(__FILE, O_RDONLY);
		if (-1 == fd)
		{
			ESP_LOGE(__TAG, "can not open file for reading");
			break;
		}
		int ret = lseek(fd, offset, SEEK_SET);
		if (ret != offset)
		{
			close(fd);
			ESP_LOGE(__TAG, "read offset file failed");
			break;
		}
		ret = ::read(fd, data, size);
		if (ret != size)
		{
			close(fd);
			ESP_LOGE(__TAG, "read from file failed");
			break;
		}
		close(fd);
		return;
	}
	_initialized = false;
}

void ROBO_NVS_SPIFFS::write(const off_t offset, const size_t size, const uint8_t* data)
{
	if (!detect() || 0 == size)
	{
		return;
	}
	while (true)
	{
		int fd = open(__FILE, O_WRONLY);
		if (-1 == fd)
		{
			ESP_LOGE(__TAG, "can not open file for writting");
			break;
		}
		int ret = lseek(fd, offset, SEEK_SET);
		if (ret != offset)
		{
			close(fd);
			ESP_LOGE(__TAG, "write offset file failed");
			break;
		}
		ret = ::write(fd, data, size);
		if (ret != size)
		{
			close(fd);
			ESP_LOGE(__TAG, "write to file failed");
			break;
		}
		close(fd);
		return;
	}
	_initialized = false;
}
