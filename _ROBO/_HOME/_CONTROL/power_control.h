#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "_ROBO/ADC.h"
#include "thread.h"

namespace CONTROL_voltage_measure
{
	static constexpr auto __TAG = "CONTROL_voltage_measure";
	static constexpr auto __channels = 8;
	static constexpr auto __conv_frame_size = 1024;
	static constexpr auto __conv_frames = 4;
	static constexpr auto __max_store_buf_size = __conv_frame_size * __conv_frames;
	static constexpr auto __samples_per_cycle = 180;
	static constexpr auto __cycles = 5;
	static constexpr auto __minimal_cycles = 3;
	static constexpr auto __maximal_cycles = 7;
	static constexpr auto __samples_per_measure = __cycles * __samples_per_cycle;
	static constexpr auto __idle_cycles = 2;
	static constexpr auto __idle_samples = __idle_cycles * __samples_per_cycle * __channels;
	static constexpr auto __sample_freq_hz_per_channel = __samples_per_cycle * 50;
	static constexpr auto __sample_freq_hz = __channels * __sample_freq_hz_per_channel;
	static constexpr auto __digital_filter_coefficient = 0.9;
	static constexpr auto __D_max = 4096;
	static constexpr auto __calibration_voltage = 220;
#if CONFIG_IDF_TARGET_ESP32S2
	static constexpr auto __calibration_default_amplitude = 2600;
#else
	static constexpr auto __calibration_default_amplitude = 1970;
#endif
	static constexpr auto __calibration_amplitude_per_volt = __calibration_default_amplitude / __calibration_voltage;
	static constexpr auto __minimal_V_deviation = 80;
	static constexpr auto __minimal_D_deviation = __minimal_V_deviation * __calibration_amplitude_per_volt / 2;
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
	static constexpr auto __queue_Size = 10;
	struct __measure_result
	{
		bool _valid;
		int _phase;
		int _amplitude;
	};
	extern QueueHandle_t _queue_handle;
	esp_err_t initialize();
	void process();
}

class CONTROL_power_control: public CONTROL_thread
{
	private:
		static constexpr auto __TAG = "CONTROL_power_control";
		CONTROL_voltage_measure::__measure_result _measure_results[CONTROL_voltage_measure::__channels];
	public:
		const CONTROL_voltage_measure::__measure_result& measure_result(const int channel);
		void process_raw() override;
		CONTROL_power_control(CONTROL_settings& settings):
			CONTROL_thread(settings)
		{}
};
