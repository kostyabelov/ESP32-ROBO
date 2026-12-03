#include "power_control.h"
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <esp_attr.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace CONTROL_voltage_measure
{
	static constexpr auto BUFFER_SIZE = 2048;
	static constexpr auto MEASURE_TIMEOUT_MICROS = 500000;
	static constexpr auto RESULT_TIMEOUT_MICROS = 1000000;
	struct __measure_snapshot
	{
		ROBO_timer::tick_t _timestamp_micros{};
		__measure_result _results[CHANNELS]{};
	};
	struct __channel_data
	{
		int _samples;
		uint16_t _D_filtered;
		uint32_t _D_sum;
		uint16_t _D_average;
		bool _completed;
		uint16_t _D_samples[SAMPLES_PER_MEASURE];
	};
	enum class __states
	{
		MINIMAL_DEVIATION,
		ZERO_CROSS,
		EVALUATION
	};
	DMA_ATTR static uint8_t buffer[BUFFER_SIZE];
	static __channel_data* _channels_data{nullptr};
	static __measure_result _measure_results[CHANNELS]{};
	static QueueHandle_t _queue_handle{};
	static int _completed_channels_counter{};
	static uint32_t _results{};
	static bool _reset{true};
	esp_err_t initialize()
	{
		_channels_data = static_cast<__channel_data*>(heap_caps_malloc(sizeof(__channel_data) * CHANNELS, MALLOC_CAP_SPIRAM));
		if (nullptr == _channels_data)
		{
			return ESP_FAIL;
		}
		_queue_handle = xQueueCreate(QUEUE_SIZE, sizeof(__measure_snapshot));
		if (nullptr == _queue_handle)
		{
			heap_caps_free(_channels_data);
			_channels_data = nullptr;
			return ESP_FAIL;
		}
		ROBO_ADC::set(CHANNELS, MAX_STORE_BUF_SIZE, CONV_FRAME_SIZE, SAMPLE_FREQ_HZ, ADC_ATTEN_DB_12, NULL);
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
	static bool read_ADC(const ROBO_timer::tick_t start_micros)
	{
		while (!ROBO_timer::exceeded(ROBO_timer::micros(), start_micros, MEASURE_TIMEOUT_MICROS))
		{
			const esp_err_t err = ROBO_ADC::read(buffer, BUFFER_SIZE, _results);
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
		std::fill_n(_measure_results, CHANNELS, __measure_result{});
		publish_results();
		return false;
	}
	void process()
	{
		const auto start_micros = ROBO_timer::micros();
		if (_reset)
		{
			_completed_channels_counter = 0;
			for (int channel = 0; channel < CHANNELS; ++channel)
			{
				_channels_data[channel]._samples = 0;
				_channels_data[channel]._D_filtered = 0;
				_channels_data[channel]._D_sum = 0;
				_channels_data[channel]._D_average = 0;
				_channels_data[channel]._completed = false;
			}
			ROBO_ADC::start();
			int idle_samples = 0;
			while (idle_samples < IDLE_SAMPLES)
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
				if (channel >= CHANNELS)
				{
					continue;
				}
				__channel_data& channel_data = _channels_data[channel];
				if (!channel_data._completed)
				{
					channel_data._D_filtered = channel_data._samples ? (1.0f - DIGITAL_FILTER_COEFFICIENT) * static_cast<float>(raw) + DIGITAL_FILTER_COEFFICIENT * static_cast<float>(channel_data._D_filtered) : raw;
					channel_data._D_samples[channel_data._samples] = channel_data._D_filtered;
					channel_data._D_sum += channel_data._D_filtered;
					++channel_data._samples;
					if (SAMPLES_PER_MEASURE == channel_data._samples)
					{
						channel_data._D_average = channel_data._D_sum / SAMPLES_PER_MEASURE;
						channel_data._completed = true;
						++_completed_channels_counter;
					}
				}
			}
			if (CHANNELS == _completed_channels_counter)
			{
				break;
			}
		}
		ROBO_ADC::stop();
		for (int channel = 0; channel < CHANNELS; ++channel)
		{
			const __channel_data& channel_data = _channels_data[channel];
			__states state = __states::MINIMAL_DEVIATION;
			int count_maximum = 0;
			int count_minimum = 0;
			int phase = -1;
			bool current_sign = false;
			bool previous_sign = true;
			int positive_zero_cross = -1;
			int period_sum = 0;
			int period_count = 0;
			for (int i = 0; i < SAMPLES_PER_MEASURE; ++i)
			{
				const int deviation = static_cast<int>(channel_data._D_samples[i]) - static_cast<int>(channel_data._D_average);
				const bool sign = deviation >= 0;
				if (sign && !previous_sign)
				{
					positive_zero_cross = i;
				}
				previous_sign = sign;
				if (std::abs(deviation) >= MINIMAL_D_DEVIATION)
				{
					switch (state)
					{
						case __states::MINIMAL_DEVIATION:
							{
								current_sign = sign;
								state = __states::ZERO_CROSS;
								break;
							}
						case __states::ZERO_CROSS:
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
								state = __states::EVALUATION;
								break;
							}
						case __states::EVALUATION:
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
										++count_maximum;
									}
									else
									{
										++count_minimum;
									}
									current_sign = sign;
								}
								break;
							}
					}
				}
			}
			if (period_count > 0 && period_sum > 0 && phase >= period_sum && count_minimum >= MINIMAL_CYCLES && count_maximum >= MINIMAL_CYCLES && count_minimum <= MAXIMAL_CYCLES && count_maximum <= MAXIMAL_CYCLES)
			{
				_measure_results[channel]._valid = true;
				_measure_results[channel]._phase = phase;
				uint64_t sum = 0;
				uint64_t sum_squared = 0;
				for (int i = phase - period_sum; i < phase; ++i)
				{
					const uint32_t D = channel_data._D_samples[i];
					sum += D;
					sum_squared += D * D;
				}
				_measure_results[channel]._amplitude = static_cast<int>(std::sqrt(8.0f * static_cast<float>(sum_squared * period_sum - sum * sum) / (period_sum * period_sum)));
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
	static constexpr CONTROL_voltage_measure::__measure_result INVALID{false, -1, -1};
	if (channel < 0 || channel >= CONTROL_voltage_measure::CHANNELS)
	{
		return INVALID;
	}
	return _measure_results[channel];
}

void CONTROL_power_control::process_raw()
{
    namespace measure = CONTROL_voltage_measure;
    measure::__measure_snapshot snapshot{};
    const bool received = xQueueReceive(measure::_queue_handle, &snapshot, 0) == pdTRUE;
    const auto now = ROBO_timer::micros();
    if (received && !ROBO_timer::exceeded(now, snapshot._timestamp_micros, measure::RESULT_TIMEOUT_MICROS))
    {
        std::memcpy(_measure_results, snapshot._results, sizeof(_measure_results));
        _next_measure_deadline_micros = snapshot._timestamp_micros + measure::RESULT_TIMEOUT_MICROS;
        set_ready();
        return;
    }
    if (_next_measure_deadline_micros == 0)
    {
        _next_measure_deadline_micros = now + measure::RESULT_TIMEOUT_MICROS;
    }
    if (now >= _next_measure_deadline_micros)
    {
        std::fill_n(_measure_results, measure::CHANNELS, measure::__measure_result{});
        _next_measure_deadline_micros = now + measure::MEASURE_TIMEOUT_MICROS;
        set_ready();
    }
}
