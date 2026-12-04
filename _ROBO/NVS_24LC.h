#pragma once

#include "I2C.h"
#include "NVS_storage.h"

class ROBO_NVS_24LC: public ROBO_NVS_storage
{
	private:
		static constexpr auto TAG = "ROBO_NVS_24LC";
		static constexpr auto PAGE_SIZE = 16;
		static constexpr auto TIMEOUT = 100;
		ROBO_I2C::device_t m_device{};
		uint16_t m_address{};
		const uint8_t* m_data{};
		uint16_t m_write_size{};
		uint16_t m_offset{};
		uint16_t m_page_size{};
		esp_err_t m_write_result{ESP_OK};
		ROBO_timer::tick_t m_write_deadline{};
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
			return m_write_result;
		}
		ROBO_NVS_24LC() = default;
};
