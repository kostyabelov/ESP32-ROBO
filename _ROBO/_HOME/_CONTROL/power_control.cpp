#include "power_control.h"
#include <cstdlib>
#include <cstring>
#include <esp_attr.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_timer.h>

namespace CONTROL_voltage_measure
{
	static constexpr auto __buffer_size = 2048;
	static constexpr auto __measure_timeout_micros = 500000;
	DMA_ATTR static uint8_t buffer[__buffer_size];
	__channel_data* _channels_data{nullptr};
	__measure_result _measure_results[__channels]{};
	QueueHandle_t _queue_handle{};
	int _completed_channels_counter{};
	uint32_t _results{};
	bool _reset{true};
	esp_err_t initialize()
	{
		_channels_data = static_cast<__channel_data*>(heap_caps_malloc(sizeof(__channel_data) * __channels, MALLOC_CAP_SPIRAM));
		if (nullptr == _channels_data)
		{
			return ESP_FAIL;
		}
		_queue_handle = xQueueCreate(__queue_Size, sizeof(_measure_results));
		if (nullptr == _queue_handle)
		{
			heap_caps_free(_channels_data);
			_channels_data = nullptr;
			return ESP_FAIL;
		}
		ROBO_ADC::set(__channels, __max_store_buf_size, __conv_frame_size, __sample_freq_hz, ADC_ATTEN_DB_12, NULL);
		ROBO_ADC::initialize();
		return ESP_OK;
	}
	static bool read_ADC(const int64_t start_micros)
	{
		while (esp_timer_get_time() - start_micros < __measure_timeout_micros)
		{
			const esp_err_t err = ROBO_ADC::read(buffer, __buffer_size, _results);
			if (ESP_OK == err)
			{
				return true;
			}
			if (ESP_ERR_TIMEOUT != err)
			{
				break;
			}
			vTaskDelay(1);
		}
		ROBO_ADC::stop();
		ROBO_ADC::flush();
		_reset = true;
		return false;
	}
	void process()
	{
		const int64_t start_micros = esp_timer_get_time();
		while (true)
		{
			if (_reset)
			{
				_completed_channels_counter = 0;
				for (int channel = 0; channel < __channels; ++channel)
				{
					_channels_data[channel]._samples = 0;
					_channels_data[channel]._D_filtered = 0;
					_channels_data[channel]._D_sum = 0;
					_channels_data[channel]._D_average = 0;
					_channels_data[channel]._completed = false;
				}
				ROBO_ADC::start();
				int idle_samples = 0;
				while (idle_samples < __idle_samples)
				{
					if (!read_ADC(start_micros))
					{
						return;
					}
					idle_samples += _results / SOC_ADC_DIGI_RESULT_BYTES;
				}
				_reset = false;
			}
			while (true)
			{
				if (!read_ADC(start_micros))
				{
					return;
				}
				for (int i = 0; i < _results; i += SOC_ADC_DIGI_RESULT_BYTES)
				{
					const auto* adc_digi_output_data = reinterpret_cast<const adc_digi_output_data_t*>(&buffer[i]);
#if CONFIG_IDF_TARGET_ESP32S2
					uint16_t channel = adc_digi_output_data->type1.channel;
					uint16_t raw = adc_digi_output_data->type1.data;
#else
					uint16_t channel = adc_digi_output_data->type2.channel;
					uint16_t raw = adc_digi_output_data->type2.data;
#endif
					if (channel >= __channels)
					{
						continue;
					}
					__channel_data& channel_data = _channels_data[channel];
					if (!channel_data._completed)
					{
						channel_data._D_filtered = channel_data._samples ? (1.0 - __digital_filter_coefficient) * static_cast<float>(raw) + __digital_filter_coefficient * static_cast<float>(channel_data._D_filtered) : raw;
						channel_data._D_samples[channel_data._samples] = channel_data._D_filtered;
						channel_data._D_sum += channel_data._D_filtered;
						++channel_data._samples;
						if (__samples_per_measure == channel_data._samples)
						{
							channel_data._D_average = channel_data._D_sum / __samples_per_measure;
							channel_data._completed = true;
							++_completed_channels_counter;
							break;
						}
					}
				}
				if (__channels == _completed_channels_counter)
				{
					break;
				}
			}
			break;
		}
		if (__channels != _completed_channels_counter)
		{
			return;
		}
		ROBO_ADC::stop();
		for (int channel = 0; channel < __channels; ++channel)
		{
			auto get_sign = [](int D_sample, int D_average)
			{
				return (D_sample - D_average) >= 0;
			};
			__channel_data& channel_data = _channels_data[channel];
			__states state = __states::minimal_deviation;
			int extremum = 0;
			int sum_maximum = 0;
			int count_maximum = 0;
			int sum_minimum = 0;
			int count_minimum = 0;
			int phase = -1;
			bool current_sign = 0;
			for (int i = 0; i < __samples_per_measure; ++i)
			{
				int deviation = static_cast<int>(channel_data._D_samples[i]) - static_cast<int>(channel_data._D_average);
				if (std::abs(deviation) >= __minimal_D_deviation)
				{
					switch (state)
					{
						case __states::minimal_deviation:
							{
								current_sign = get_sign(channel_data._D_samples[i], channel_data._D_average);
								state = __states::zero_cross;
								break;
							}
						case __states::zero_cross:
							{
								bool sign = get_sign(channel_data._D_samples[i], channel_data._D_average);
								if (sign == current_sign)
								{
									break;
								}
								current_sign = sign;
								if (current_sign)
								{
									phase = i;
								}
								extremum = channel_data._D_samples[i];
								state = __states::evaluation;
								break;
							}
						case __states::evaluation:
							{
								bool sign = get_sign(channel_data._D_samples[i], channel_data._D_average);
								if (sign != current_sign)
								{
									if (sign) // && -1 == phase)
									{
										phase = i;
									}
									if (current_sign)
									{
										sum_maximum += extremum;
										++count_maximum;
									}
									else
									{
										sum_minimum += extremum;
										++count_minimum;
									}
									extremum = channel_data._D_samples[i];
									current_sign = sign;
								}
								else
								{
									int D_current = channel_data._D_samples[i];
									if (current_sign)
									{
										if (D_current > extremum)
										{
											extremum = D_current;
										}
									}
									else
									{
										if (D_current < extremum)
										{
											extremum = D_current;
										}
									}
								}
								break;
							}
					}
				}
			}
			if (count_minimum >= __minimal_cycles && count_maximum >= __minimal_cycles && count_minimum <= __maximal_cycles && count_maximum <= __maximal_cycles)
			{
				_measure_results[channel]._valid = true;
				_measure_results[channel]._phase = phase;
				_measure_results[channel]._amplitude = static_cast<float>(sum_maximum) / static_cast<float>(count_maximum) - static_cast<float>(sum_minimum) / static_cast<float>(count_minimum);
			}
			else
			{
				_measure_results[channel]._valid = false;
				_measure_results[channel]._phase = -1;
				_measure_results[channel]._amplitude = -1;
			}
		}
		xQueueSend(_queue_handle, _measure_results, portMAX_DELAY);
		_reset = true;
	}
}

const CONTROL_voltage_measure::__measure_result& CONTROL_power_control::measure_result(const int channel)
{
	static constexpr CONTROL_voltage_measure::__measure_result invalid{false, -1, -1};
	if (channel < 0 || channel >= CONTROL_voltage_measure::__channels)
	{
		return invalid;
	}
	return _measure_results[channel];
}

void CONTROL_power_control::process_raw()
{
	CONTROL_voltage_measure::__measure_result measure_results[CONTROL_voltage_measure::__channels];
	while (xQueueReceive(CONTROL_voltage_measure::_queue_handle, &measure_results, 0) == pdTRUE)
	{
		std::memcpy(_measure_results, measure_results, sizeof(_measure_results));
		set_ready();
	}
}
