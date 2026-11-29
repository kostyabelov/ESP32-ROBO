#include "ADC.h"
#include <esp_clk_tree.h>

namespace ROBO_ADC
{
	static uint32_t _channels{};
	static uint32_t _max_store_buf_size{};
	static uint32_t _conv_frame_size{};
	static uint32_t _sample_freq_hz{};
	static float _actual_sample_freq_hz{};
	static adc_atten_t _atten{};
	static adc_continuous_callback_t _adc_continuous_callback{};
	static adc_continuous_handle_t _adc_continuous_handle{};
	static bool _active{false};
	void deinitialize()
	{
		if (_adc_continuous_handle != nullptr)
		{
			stop();
			ESP_ERROR_CHECK(adc_continuous_deinit(_adc_continuous_handle));
			_actual_sample_freq_hz = 0.0f;
			_adc_continuous_handle = nullptr;
		}
	}
	void initialize()
	{
		if (_adc_continuous_handle != nullptr)
		{
			return;
		}
		static constexpr adc_channel_t adc_channel[]
		{
			ADC_CHANNEL_0,
			ADC_CHANNEL_1,
			ADC_CHANNEL_2,
			ADC_CHANNEL_3,
			ADC_CHANNEL_4,
			ADC_CHANNEL_5,
			ADC_CHANNEL_6,
			ADC_CHANNEL_7,
			ADC_CHANNEL_8,
			ADC_CHANNEL_9
		};
		ESP_ERROR_CHECK(_channels == 0 || _channels > sizeof(adc_channel) / sizeof(adc_channel[0]) || _channels > SOC_ADC_PATT_LEN_MAX ? ESP_ERR_INVALID_ARG : ESP_OK);
		adc_continuous_handle_cfg_t adc_continuous_handle_cfg{};
		adc_continuous_handle_cfg.max_store_buf_size = _max_store_buf_size;
		adc_continuous_handle_cfg.conv_frame_size = _conv_frame_size;
		ESP_ERROR_CHECK(adc_continuous_new_handle(&adc_continuous_handle_cfg, &_adc_continuous_handle));
		adc_continuous_config_t adc_continuous_config{};
		adc_continuous_config.sample_freq_hz = _sample_freq_hz;
		adc_continuous_config.conv_mode = ADC_CONV_SINGLE_UNIT_1;
#if CONFIG_IDF_TARGET_ESP32S2
		adc_continuous_config.format = ADC_DIGI_OUTPUT_FORMAT_TYPE1;
#else
		adc_continuous_config.format = ADC_DIGI_OUTPUT_FORMAT_TYPE2;
#endif
		adc_continuous_config.pattern_num = _channels;
		adc_digi_pattern_config_t adc_digi_pattern_config[SOC_ADC_PATT_LEN_MAX]{};
		for (uint32_t i = 0; i < _channels; ++i)
		{
			adc_digi_pattern_config[i].atten = _atten;
			adc_digi_pattern_config[i].channel = adc_channel[i];
			adc_digi_pattern_config[i].unit = ADC_UNIT_1;
			adc_digi_pattern_config[i].bit_width = SOC_ADC_DIGI_MAX_BITWIDTH;
		}
		adc_continuous_config.adc_pattern = adc_digi_pattern_config;
		ESP_ERROR_CHECK(::adc_continuous_config(_adc_continuous_handle, &adc_continuous_config));
		static constexpr auto __controller_clock_divider = 16;
		uint32_t clock_freq_hz{};
		ESP_ERROR_CHECK(esp_clk_tree_src_get_freq_hz(SOC_MOD_CLK_APB, ESP_CLK_TREE_SRC_FREQ_PRECISION_CACHED, &clock_freq_hz));
		const uint32_t controller_freq_hz = clock_freq_hz / __controller_clock_divider;
		const uint32_t interval = controller_freq_hz / 2 / _sample_freq_hz;
		ESP_ERROR_CHECK(interval == 0 ? ESP_ERR_INVALID_ARG : ESP_OK);
		_actual_sample_freq_hz = static_cast<float>(controller_freq_hz) / (2 * interval);
		adc_continuous_evt_cbs_t adc_continuous_evt_cbs{};
		adc_continuous_evt_cbs.on_conv_done = _adc_continuous_callback;
		ESP_ERROR_CHECK(adc_continuous_register_event_callbacks(_adc_continuous_handle, &adc_continuous_evt_cbs, nullptr));
	}
	esp_err_t read(uint8_t* buffer, const size_t buffer_length, uint32_t& results)
	{
		results = 0;
		if (!_active || _adc_continuous_handle == nullptr)
		{
			return ESP_ERR_INVALID_STATE;
		}
		return adc_continuous_read(_adc_continuous_handle, buffer, buffer_length, &results, 0);
	}
	void set(const uint32_t channels, const uint32_t max_store_buf_size, const uint32_t conv_frame_size, const uint32_t sample_freq_hz, const adc_atten_t atten, const adc_continuous_callback_t adc_continuous_callback)
	{
		_channels = channels;
		_max_store_buf_size = max_store_buf_size * SOC_ADC_DIGI_DATA_BYTES_PER_CONV;
		_conv_frame_size = conv_frame_size * SOC_ADC_DIGI_DATA_BYTES_PER_CONV;
		_sample_freq_hz = sample_freq_hz;
		_atten = atten;
		_adc_continuous_callback = adc_continuous_callback;
	}
	float sample_freq_hz()
	{
		return _actual_sample_freq_hz;
	}
	void start()
	{
		if (!_active)
		{
			ESP_ERROR_CHECK(adc_continuous_start(_adc_continuous_handle));
			_active = true;
		}
	}
	void stop()
	{
		if (_active)
		{
			ESP_ERROR_CHECK(adc_continuous_stop(_adc_continuous_handle));
			_active = false;
		}
	}
	void flush()
	{
		ESP_ERROR_CHECK(adc_continuous_flush_pool(_adc_continuous_handle));
	}
}
