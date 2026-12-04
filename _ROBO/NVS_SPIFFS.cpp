#include "NVS_SPIFFS.h"
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <cerrno>
#include <esp_attr.h>
#include <sys/stat.h>
#include "SPIFFS.h"

bool ROBO_NVS_SPIFFS::detect() const
{
	return m_initialized;
}

esp_err_t ROBO_NVS_SPIFFS::initialize()
{
	m_initialized = false;
	if (ROBO_SPIFFS::mounted())
	{
		DMA_ATTR static struct stat file_stat{};
		if (stat(FILE, &file_stat) == 0)
		{
			if (SIZE == file_stat.st_size)
			{
				m_initialized = true;
				return ESP_OK;
			}
			else
			{
				if (unlink(FILE))
				{
					return ESP_FAIL;
				}
			}
		}
		else if (errno != ENOENT)
		{
			return ESP_FAIL;
		}
		const int fd = open(FILE, O_CREAT | O_TRUNC | O_WRONLY, 0666);
		if (fd != -1)
		{
			DMA_ATTR static uint8_t buffer[SIZE];
			memset(buffer, 0, SIZE);
			const bool write_fsync = ::write(fd, buffer, SIZE) == static_cast<ssize_t>(SIZE) && fsync(fd) == 0;
			const int ret = close(fd);
			if (write_fsync && ret == 0)
			{
				m_initialized = true;
			}
			else
			{
				return ESP_FAIL;
			}
		}
		else
		{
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

esp_err_t ROBO_NVS_SPIFFS::read(off_t offset, size_t size, uint8_t* data)
{
	if (!detect())
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (offset < 0 || offset > SIZE || size > static_cast<size_t>(SIZE - offset))
	{
		return ESP_ERR_INVALID_SIZE;
	}
	if (size == 0)
	{
		return ESP_OK;
	}
	if (data == nullptr)
	{
		return ESP_ERR_INVALID_ARG;
	}
	const int fd = open(FILE, O_RDONLY);
	if (fd < 0)
	{
		return ESP_FAIL;
	}
	const bool seek_read = lseek(fd, offset, SEEK_SET) == offset && ::read(fd, data, size) == static_cast<ssize_t>(size);
	const int ret = close(fd);
	return seek_read && ret == 0 ? ESP_OK : ESP_FAIL;
}

esp_err_t ROBO_NVS_SPIFFS::write(off_t offset, size_t size, const uint8_t* data)
{
	if (!detect())
	{
		return ESP_ERR_INVALID_STATE;
	}
	if (offset < 0 || offset > SIZE || size > static_cast<size_t>(SIZE - offset))
	{
		return ESP_ERR_INVALID_SIZE;
	}
	if (size == 0)
	{
		return ESP_OK;
	}
	if (data == nullptr)
	{
		return ESP_ERR_INVALID_ARG;
	}
	const int fd = open(FILE, O_WRONLY);
	if (fd < 0)
	{
		return ESP_FAIL;
	}
	const bool seek_write_fsync = lseek(fd, offset, SEEK_SET) == offset && ::write(fd, data, size) == static_cast<ssize_t>(size) && fsync(fd) == 0;
	const int ret = close(fd);
	return seek_write_fsync && ret == 0 ? ESP_OK : ESP_FAIL;
}
