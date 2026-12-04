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
	struct s_measure_snapshot
	{
		ROBO_timer::tick_t m_timestamp_micros{};
		s_measure_result m_results[CHANNELS]{};
	};
	struct s_channel_data
	{
		int m_samples;
		uint16_t m_D_filtered;
		uint32_t m_D_sum;
		uint16_t m_D_average;
		bool m_completed;
		uint16_t m_D_samples[SAMPLES_PER_MEASURE];
	};
	enum class e_states
	{
		MINIMAL_DEVIATION,
		ZERO_CROSS,
		EVALUATION
	};
	DMA_ATTR static uint8_t buffer[BUFFER_SIZE];
	static s_channel_data* channels_data{nullptr};
	static s_measure_result measure_results[CHANNELS]{};
	static QueueHandle_t queue_handle{};
	static int completed_channels_counter{};
	static uint32_t results{};
	static bool reset{true};
	esp_err_t initialize()
	{
		channels_data = static_cast<s_channel_data*>(heap_caps_malloc(sizeof(s_channel_data) * CHANNELS, MALLOC_CAP_SPIRAM));
		if (nullptr == channels_data)
		{
			return ESP_FAIL;
		}
		queue_handle = xQueueCreate(QUEUE_SIZE, sizeof(s_measure_snapshot));
		if (nullptr == queue_handle)
		{
			heap_caps_free(channels_data);
			channels_data = nullptr;
			return ESP_FAIL;
		}
		ROBO_ADC::set(CHANNELS, MAX_STORE_BUF_SIZE, CONV_FRAME_SIZE, SAMPLE_FREQ_HZ, ADC_ATTEN_DB_12, NULL);
		ROBO_ADC::initialize();
		return ESP_OK;
	}
	static void publish_results()
	{
		s_measure_snapshot snapshot{};
		std::memcpy(snapshot.m_results, measure_results, sizeof(measure_results));
		snapshot.m_timestamp_micros = ROBO_timer::micros();
		xQueueOverwrite(queue_handle, &snapshot);
	}
	static bool read_ADC(const ROBO_timer::tick_t start_micros)
	{
		while (!ROBO_timer::exceeded(ROBO_timer::micros(), start_micros, MEASURE_TIMEOUT_MICROS))
		{
			const esp_err_t err = ROBO_ADC::read(buffer, BUFFER_SIZE, results);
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
		reset = true;
		std::fill_n(measure_results, CHANNELS, s_measure_result{});
		publish_results();
		return false;
	}
	void process()
	{
		const auto start_micros = ROBO_timer::micros();
		if (reset)
		{
			completed_channels_counter = 0;
			for (int channel = 0; channel < CHANNELS; ++channel)
			{
				channels_data[channel].m_samples = 0;
				channels_data[channel].m_D_filtered = 0;
				channels_data[channel].m_D_sum = 0;
				channels_data[channel].m_D_average = 0;
				channels_data[channel].m_completed = false;
			}
			ROBO_ADC::start();
			int idle_samples = 0;
			while (idle_samples < IDLE_SAMPLES)
			{
				if (!read_ADC(start_micros))
				{
					return;
				}
				idle_samples += results / SOC_ADC_DIGI_RESULT_BYTES;
			}
			reset = false;
		}
		while (true)
		{
			if (!read_ADC(start_micros))
			{
				return;
			}
			for (int i = 0; i < results; i += SOC_ADC_DIGI_RESULT_BYTES)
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
				s_channel_data& channel_data = channels_data[channel];
				if (!channel_data.m_completed)
				{
					channel_data.m_D_filtered = channel_data.m_samples ? (1.0f - DIGITAL_FILTER_COEFFICIENT) * static_cast<float>(raw) + DIGITAL_FILTER_COEFFICIENT * static_cast<float>(channel_data.m_D_filtered) : raw;
					channel_data.m_D_samples[channel_data.m_samples] = channel_data.m_D_filtered;
					channel_data.m_D_sum += channel_data.m_D_filtered;
					++channel_data.m_samples;
					if (SAMPLES_PER_MEASURE == channel_data.m_samples)
					{
						channel_data.m_D_average = channel_data.m_D_sum / SAMPLES_PER_MEASURE;
						channel_data.m_completed = true;
						++completed_channels_counter;
					}
				}
			}
			if (CHANNELS == completed_channels_counter)
			{
				break;
			}
		}
		ROBO_ADC::stop();
		for (int channel = 0; channel < CHANNELS; ++channel)
		{
			const s_channel_data& channel_data = channels_data[channel];
			e_states state = e_states::MINIMAL_DEVIATION;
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
				const int deviation = static_cast<int>(channel_data.m_D_samples[i]) - static_cast<int>(channel_data.m_D_average);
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
						case e_states::MINIMAL_DEVIATION:
							{
								current_sign = sign;
								state = e_states::ZERO_CROSS;
								break;
							}
						case e_states::ZERO_CROSS:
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
								state = e_states::EVALUATION;
								break;
							}
						case e_states::EVALUATION:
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
				measure_results[channel].m_valid = true;
				measure_results[channel].m_phase = phase;
				uint64_t sum = 0;
				uint64_t sum_squared = 0;
				for (int i = phase - period_sum; i < phase; ++i)
				{
					const uint32_t D = channel_data.m_D_samples[i];
					sum += D;
					sum_squared += D * D;
				}
				measure_results[channel].m_amplitude = static_cast<int>(std::sqrt(8.0f * static_cast<float>(sum_squared * period_sum - sum * sum) / (period_sum * period_sum)));
				measure_results[channel].m_period = period_count ? static_cast<float>(period_sum) / period_count : -1.0f;
			}
			else
			{
				measure_results[channel].m_valid = false;
				measure_results[channel].m_phase = -1;
				measure_results[channel].m_amplitude = -1;
				measure_results[channel].m_period = -1.0f;
			}
		}
		publish_results();
		reset = true;
	}
}

const CONTROL_voltage_measure::s_measure_result& CONTROL_power_control::measure_result(const int channel)
{
	static constexpr CONTROL_voltage_measure::s_measure_result INVALID{false, -1, -1};
	if (channel < 0 || channel >= CONTROL_voltage_measure::CHANNELS)
	{
		return INVALID;
	}
	return m_measure_results[channel];
}

void CONTROL_power_control::process_raw()
{
    namespace measure = CONTROL_voltage_measure;
    measure::s_measure_snapshot snapshot{};
    const bool received = xQueueReceive(measure::queue_handle, &snapshot, 0) == pdTRUE;
    const auto now = ROBO_timer::micros();
    if (received && !ROBO_timer::exceeded(now, snapshot.m_timestamp_micros, measure::RESULT_TIMEOUT_MICROS))
    {
        std::memcpy(m_measure_results, snapshot.m_results, sizeof(m_measure_results));
        m_next_measure_deadline_micros = snapshot.m_timestamp_micros + measure::RESULT_TIMEOUT_MICROS;
        set_ready();
        return;
    }
    if (m_next_measure_deadline_micros == 0)
    {
        m_next_measure_deadline_micros = now + measure::RESULT_TIMEOUT_MICROS;
    }
    if (now >= m_next_measure_deadline_micros)
    {
        std::fill_n(m_measure_results, measure::CHANNELS, measure::s_measure_result{});
        m_next_measure_deadline_micros = now + measure::MEASURE_TIMEOUT_MICROS;
        set_ready();
    }
}
