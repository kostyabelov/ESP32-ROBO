#pragma once

#include "common.h"
#include "I2C.h"
#include "NVS_storage.h"

class ROBO_NVS_24LC: public ROBO_NVS_storage
{
	private:
		static constexpr const auto __TAG = "ROBO_NVS_24LC";
		static constexpr const auto __page_size = 16;
		static constexpr const auto __timeout = 100;
		ROBO_I2C::__type_device _device = {};
		uint16_t _address = {};
		uint16_t _size = {};
		const uint8_t* _data = {};
		uint16_t _write_size = {};
		uint16_t _offset = {};
		uint16_t _page_size = {};
		esp_err_t _write_result = {ESP_OK};
		ROBO_timer::__type _write_deadline = {};
		void reset();
	public:
		inline bool detect() const override
		{
			return ROBO_I2C::detect(ROBO_I2C::__address::NVS24LC);
		}
		esp_err_t initialize() override;
		void process_raw() override;
		esp_err_t read(const off_t offset, const size_t size, uint8_t* data) override;
		esp_err_t write(const off_t offset, const size_t size, const uint8_t* data) override;
		esp_err_t write_result() const override
		{
			return _write_result;
		}
		ROBO_NVS_24LC():
			ROBO_NVS_storage()
		{}
};
