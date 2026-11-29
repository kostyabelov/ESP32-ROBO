#pragma once

#include "esp_adc/adc_continuous.h"

namespace ROBO_ADC
{
	void deinitialize();
	void initialize();
	esp_err_t read(uint8_t* buffer, const size_t buffer_length, uint32_t& results);
	void set(const uint32_t channels, const uint32_t max_store_buf_size, const uint32_t conv_frame_size, const uint32_t sample_freq_hz, const adc_atten_t atten, const adc_continuous_callback_t adc_continuous_callback);
	float sample_freq_hz();
	void start();
	void stop();
	void flush();
}

