#include "power_control.h"
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <esp_attr.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace CONTROL_voltage_measure
{
	static constexpr auto __buffer_size = 2048;
	static constexpr auto __measure_timeout_micros = 500000;
	static constexpr auto __result_timeout_micros = 1000000;
	struct __measure_snapshot
	{
		ROBO_timer::__type _timestamp_micros{};
		__measure_result _results[__channels]{};
	};
	struct __channel_data
	{
		int _samples;
		uint16_t _D_filtered;
		uint32_t _D_sum;
		uint16_t _D_average;
		bool _completed;
		uint16_t _D_samples[__samples_per_measure];
	};
	enum class __states
	{
		minimal_deviation,
		zero_cross,
		evaluation
	};
	DMA_ATTR static uint8_t buffer[__buffer_size];
	static __channel_data* _channels_data{nullptr};
	static __measure_result _measure_results[__channels]{};
	static QueueHandle_t _queue_handle{};
	static int _completed_channels_counter{};
	static uint32_t _results{};
	static bool _reset{true};
	esp_err_t initialize()
	{
		_channels_data = static_cast<__channel_data*>(heap_caps_malloc(sizeof(__channel_data) * __channels, MALLOC_CAP_SPIRAM));
		if (nullptr == _channels_data)
		{
			return ESP_FAIL;
		}
		_queue_handle = xQueueCreate(__queue_size, sizeof(__measure_snapshot));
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
	static void publish_results()
	{
		__measure_snapshot snapshot{};
		std::memcpy(snapshot._results, _measure_results, sizeof(_measure_results));
		snapshot._timestamp_micros = ROBO_timer::micros();
		xQueueOverwrite(_queue_handle, &snapshot);
	}
	static bool read_ADC(const ROBO_timer::__type start_micros)
	{
		while (!ROBO_timer::exceeded(ROBO_timer::micros(), start_micros, __measure_timeout_micros))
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
		std::fill_n(_measure_results, __channels, __measure_result{});
		publish_results();
		return false;
	}
	void process()
	{
		const auto start_micros = ROBO_timer::micros();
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
				const uint16_t channel = adc_digi_output_data->type1.channel;
				const uint16_t raw = adc_digi_output_data->type1.data;
#else
				const uint16_t channel = adc_digi_output_data->type2.channel;
				const uint16_t raw = adc_digi_output_data->type2.data;
#endif
				if (channel >= __channels)
				{
					continue;
				}
				__channel_data& channel_data = _channels_data[channel];
				if (!channel_data._completed)
				{
					channel_data._D_filtered = channel_data._samples ? (1.0f - __digital_filter_coefficient) * static_cast<float>(raw) + __digital_filter_coefficient * static_cast<float>(channel_data._D_filtered) : raw;
					channel_data._D_samples[channel_data._samples] = channel_data._D_filtered;
					channel_data._D_sum += channel_data._D_filtered;
					++channel_data._samples;
					if (__samples_per_measure == channel_data._samples)
					{
						channel_data._D_average = channel_data._D_sum / __samples_per_measure;
						channel_data._completed = true;
						++_completed_channels_counter;
					}
				}
			}
			if (__channels == _completed_channels_counter)
			{
				break;
			}
		}
		ROBO_ADC::stop();
		for (int channel = 0; channel < __channels; ++channel)
		{
			const __channel_data& channel_data = _channels_data[channel];
			__states state = __states::minimal_deviation;
			int extremum = 0;
			int sum_maximum = 0;
			int count_maximum = 0;
			int sum_minimum = 0;
			int count_minimum = 0;
			int phase = -1;
			bool current_sign = false;
			bool previous_sign = true;
			int positive_zero_cross = -1;
			int period_sum = 0;
			int period_count = 0;
			for (int i = 0; i < __samples_per_measure; ++i)
			{
				const int deviation = static_cast<int>(channel_data._D_samples[i]) - static_cast<int>(channel_data._D_average);
				const bool sign = deviation >= 0;
				if (sign && !previous_sign)
				{
					positive_zero_cross = i;
				}
				previous_sign = sign;
				if (std::abs(deviation) >= __minimal_D_deviation)
				{
					switch (state)
					{
						case __states::minimal_deviation:
							{
								current_sign = sign;
								state = __states::zero_cross;
								break;
							}
						case __states::zero_cross:
							{
								if (sign == current_sign)
								{
									break;
								}
								current_sign = sign;
								if (current_sign)
								{
									phase = positive_zero_cross;
								}
								extremum = channel_data._D_samples[i];
								state = __states::evaluation;
								break;
							}
						case __states::evaluation:
							{
								if (sign != current_sign)
								{
									if (sign)
									{
										if (phase >= 0)
										{
											period_sum += positive_zero_cross - phase;
											++period_count;
										}
										phase = positive_zero_cross;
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
									const int D_current = channel_data._D_samples[i];
									extremum = current_sign ? std::max(extremum, D_current) : std::min(extremum, D_current);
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
				_measure_results[channel]._period = period_count ? static_cast<float>(period_sum) / period_count : -1.0f;
			}
			else
			{
				_measure_results[channel]._valid = false;
				_measure_results[channel]._phase = -1;
				_measure_results[channel]._amplitude = -1;
				_measure_results[channel]._period = -1.0f;
			}
		}
		publish_results();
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
    namespace measure = CONTROL_voltage_measure;
    measure::__measure_snapshot snapshot{};
    const bool received = xQueueReceive(measure::_queue_handle, &snapshot, 0) == pdTRUE;
    const auto now = ROBO_timer::micros();
    if (received && !ROBO_timer::exceeded(now, snapshot._timestamp_micros, measure::__result_timeout_micros))
    {
        std::memcpy(_measure_results, snapshot._results, sizeof(_measure_results));
        _next_measure_deadline_micros = snapshot._timestamp_micros + measure::__result_timeout_micros;
        set_ready();
        return;
    }
    if (_next_measure_deadline_micros == 0)
    {
        _next_measure_deadline_micros = now + measure::__result_timeout_micros;
    }
    if (now >= _next_measure_deadline_micros)
    {
        std::fill_n(_measure_results, measure::__channels, measure::__measure_result{});
        _next_measure_deadline_micros = now + measure::__measure_timeout_micros;
        set_ready();
    }
}
