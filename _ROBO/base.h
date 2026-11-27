#pragma once

#include <esp_err.h>

class ROBO_base
{
	public:
		virtual esp_err_t initialize()
		{
			return ESP_OK;
		}
		virtual void process() {}
		virtual ~ROBO_base() = default;
};
