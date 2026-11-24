#pragma once

#include "NVS.h"
#include "NVS_storage.h"

class ROBO_NVS_SPIFFS: public ROBO_NVS_storage
{
	private:
		static constexpr auto __TAG = "ROBO_NVS_SPIFFS";
		static constexpr auto __FILE = "/SPIFFS/settings.bin";
		static constexpr auto __SIZE = 8192;
		bool _initialized = {false};
	public:
		bool detect() const override;
		esp_err_t initialize() override;
		void process_raw() override;
		esp_err_t read(const off_t offset, const size_t size, uint8_t* data) override;
		esp_err_t write(const off_t offset, const size_t size, const uint8_t* data) override;
		ROBO_NVS_SPIFFS():
			ROBO_NVS_storage()
		{}
};
