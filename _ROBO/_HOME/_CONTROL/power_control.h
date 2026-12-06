#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "_ROBO/ADC.h"
#include "thread.h"

namespace CONTROL_voltage_measure
{
	static constexpr auto TAG = "CONTROL_voltage_measure";
	static constexpr auto CHANNELS = 8;
	static constexpr auto CONV_FRAME_SIZE = 1024;
	static constexpr auto CONV_FRAMES = 4;
	static constexpr auto MAX_STORE_BUF_SIZE = CONV_FRAME_SIZE * CONV_FRAMES;
	static constexpr auto SAMPLES_PER_CYCLE = 180;
	static constexpr auto CYCLES = 5;
	static constexpr auto MINIMAL_CYCLES = 3;
	static constexpr auto MAXIMAL_CYCLES = 7;
	static constexpr auto SAMPLES_PER_MEASURE = CYCLES * SAMPLES_PER_CYCLE;
	static constexpr auto IDLE_CYCLES = 2;
	static constexpr auto IDLE_SAMPLES = IDLE_CYCLES * SAMPLES_PER_CYCLE * CHANNELS;
	static constexpr auto SAMPLE_FREQ_HZ_PER_CHANNEL = SAMPLES_PER_CYCLE * 50;
	static constexpr auto SAMPLE_FREQ_HZ = CHANNELS * SAMPLE_FREQ_HZ_PER_CHANNEL;
	static constexpr auto DIGITAL_FILTER_COEFFICIENT = 0.9f;
	static constexpr auto D_MAX = 4096;
	static constexpr auto CALIBRATION_VOLTAGE = 220;
#if CONFIG_IDF_TARGET_ESP32S2
	static constexpr auto CALIBRATION_DEFAULT_AMPLITUDE = 2600;
#else
	static constexpr auto CALIBRATION_DEFAULT_AMPLITUDE = 1970;
#endif
	static constexpr auto CALIBRATION_AMPLITUDE_PER_VOLT = static_cast<float>(CALIBRATION_DEFAULT_AMPLITUDE) / CALIBRATION_VOLTAGE;
	static constexpr auto MINIMAL_V_DEVIATION = 80;
	static constexpr auto MINIMAL_D_DEVIATION = MINIMAL_V_DEVIATION * CALIBRATION_AMPLITUDE_PER_VOLT / 2;
	static constexpr auto QUEUE_SIZE = 1;
	struct s_measure_result
	{
		bool m_valid{false};
		int m_phase{-1};
		int m_amplitude{-1};
		float m_period{-1.0f};
	};
	esp_err_t initialize();
	void process();
}

class CONTROL_power_control final: public CONTROL_thread
{
	private:
		static constexpr auto TAG = "CONTROL_power_control";
		CONTROL_voltage_measure::s_measure_result m_measure_results[CONTROL_voltage_measure::CHANNELS]{};
		ROBO_timer::tick_t m_next_measure_deadline_micros{};
	public:
		const CONTROL_voltage_measure::s_measure_result& measure_result(const int channel);
		void process_raw() override;
		static CONTROL_power_control& instance(CONTROL_settings& settings)
		{
			static CONTROL_power_control value(settings);
			return value;
		}

		CONTROL_power_control(const CONTROL_power_control&) = delete;
		CONTROL_power_control& operator=(const CONTROL_power_control&) = delete;

	private:
		CONTROL_power_control(CONTROL_settings& settings):
			CONTROL_thread(settings)
		{}
};
