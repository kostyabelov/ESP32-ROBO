#pragma once

#include "I2C.h"
#include "NVS_storage.h"

class ROBO_NVS_24LC: public ROBO_NVS_storage
{
	private:
		static constexpr auto TAG = "ROBO_NVS_24LC";
		static constexpr auto PAGE_SIZE = 16;
		static constexpr auto TIMEOUT = 100;
		ROBO_I2C::device_t device_{};
		uint16_t address_{};
		const uint8_t* data_{};
		uint16_t write_size_{};
		uint16_t offset_{};
		uint16_t page_size_{};
		esp_err_t write_result_{ESP_OK};
		ROBO_timer::tick_t write_deadline_{};
		void reset();
	public:
		inline bool detect() const override
		{
			return ROBO_I2C::detect(ROBO_I2C::ADDRESS::NVS24LC);
		}
		esp_err_t initialize() override;
		void process_raw() override;
		esp_err_t read(const off_t offset, const size_t size, uint8_t* data) override;
		esp_err_t write(const off_t offset, const size_t size, const uint8_t* data) override;
		esp_err_t write_result() const override
		{
			return write_result_;
		}
		ROBO_NVS_24LC() = default;
};
