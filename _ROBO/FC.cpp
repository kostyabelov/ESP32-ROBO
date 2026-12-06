#include "FC.h"
#include "debug.h"
#include <cmath>
#include <algorithm>

void ROBO_FC::Task(void* args)
{
	ROBO_ICM20948 ICM20948(m_settings.m_SPI.m_SCLK_gpio_num, m_settings.m_SPI.m_SDO_gpio_num, m_settings.m_SPI.m_SDI_gpio_num, m_settings.m_SPI_ICM20948.m_NCS_gpio_num, m_settings.m_SPI_ICM20948.m_INT_gpio_num);
	ROBO_IMU IMU;

	// SETTINGS
	ICM20948.set_FCHOICE(m_settings.m_ICM20948.m_FCHOICE);
	ICM20948.set_SMPLRT_DIV(m_settings.m_ICM20948.m_SMPLRT_DIV);
	switch (m_settings.m_ICM20948.m_GYRO_FS)
	{
		case 0:
			{
				ICM20948.set_GYRO_FS(ROBO_ICM20948::e_GYRO_FS::VALUE_250DPS);
				break;
			}
		case 1:
			{
				ICM20948.set_GYRO_FS(ROBO_ICM20948::e_GYRO_FS::VALUE_500DPS);
				break;
			}
		case 2:
			{
				ICM20948.set_GYRO_FS(ROBO_ICM20948::e_GYRO_FS::VALUE_1000DPS);
				break;
			}
		case 3:
			{
				ICM20948.set_GYRO_FS(ROBO_ICM20948::e_GYRO_FS::VALUE_2000DPS);
				break;
			}
	}
	ICM20948.set_GYRO_DLPFCFG(m_settings.m_ICM20948.m_GYRO_DLPFCFG);
	switch (m_settings.m_ICM20948.m_ACCEL_FS)
	{
		case 0:
			{
				ICM20948.set_ACCEL_FS(ROBO_ICM20948::e_ACCEL_FS::VALUE_2G);
				break;
			}
		case 1:
			{
				ICM20948.set_ACCEL_FS(ROBO_ICM20948::e_ACCEL_FS::VALUE_4G);
				break;
			}
		case 2:
			{
				ICM20948.set_ACCEL_FS(ROBO_ICM20948::e_ACCEL_FS::VALUE_8G);
				break;
			}
		case 3:
			{
				ICM20948.set_ACCEL_FS(ROBO_ICM20948::e_ACCEL_FS::VALUE_16G);
				break;
			}
	}
	ICM20948.set_ACCEL_DLPFCFG(m_settings.m_ICM20948.m_ACCEL_DLPFCFG);
	ESP_ERROR_CHECK(ICM20948.initialize());
	IMU.set_output_rate(ICM20948.output_rate());
	IMU.set_SOR_deviation_g(m_settings.m_IMU.m_SOR_deviation_g_float);
	IMU.set_SOR_counts(m_settings.m_IMU.m_SOR_counts);
	IMU.set_K_gyroscope(m_settings.m_IMU.m_K_gyroscope_float);
	IMU.initialize();
	ESP_LOGI(TAG, "calmag: degrees 1: %u", m_settings.m_calmag.m_degrees_1);
	ESP_LOGI(TAG, "calmag: degrees 2: %u", m_settings.m_calmag.m_degrees_2);
	ESP_LOGI(TAG, "calmag: vectors: %u", m_settings.m_calmag.m_vectors);
	ESP_LOGI(TAG, "calmag: offset X: %0.3f", m_settings.m_calmag.m_offset_x);
	ESP_LOGI(TAG, "calmag: offset Y: %0.3f", m_settings.m_calmag.m_offset_y);
	ESP_LOGI(TAG, "calmag: offset Z: %0.3f", m_settings.m_calmag.m_offset_z);
	ESP_LOGI(TAG, "calmag: gain X: %0.3f", m_settings.m_calmag.m_gain_x);
	ESP_LOGI(TAG, "calmag: gain Y: %0.3f", m_settings.m_calmag.m_gain_y);
	ESP_LOGI(TAG, "calmag: gain Z: %0.3f", m_settings.m_calmag.m_gain_z);
	ICM20948.set_Notify_Task_Handle(xTaskGetCurrentTaskHandle());
	xEventGroupSetBits(m_EventGroupHandle, EVENT_STARTED);

	// MAIN LOOP
	s_vectors vectors;
	ROBO_math::vector calmag_vector_2;
	ROBO_math::vector calmag_vector_1;
	ROBO_math::matrix calmag_D(m_settings.m_calmag.m_vectors, 6);
	ROBO_math::vector calmag_offset{m_settings.m_calmag.m_offset_x, m_settings.m_calmag.m_offset_y, m_settings.m_calmag.m_offset_z};
	ROBO_math::vector calmag_gain{m_settings.m_calmag.m_gain_x, m_settings.m_calmag.m_gain_y, m_settings.m_calmag.m_gain_z};
	bool v_azimuth_first = true;
	unsigned int calmag_vectors_counter{0};
	while (true)
	{
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		ROBO_timer::tick_t start_micros = ROBO_timer::micros();
		ICM20948.process();
		IMU.set_v_DPS(ICM20948.v_DPS());
		IMU.set_v_g(ICM20948.v_g());
		IMU.process();
		if (e_states::SOR == m_state && ROBO_IMU::e_states::RUNNING == IMU.state())
		{
			m_state = e_states::IDLE;
			xEventGroupSetBits(m_EventGroupHandle, EVENT_IDLE);
		}
		if (IMU.state() == ROBO_IMU::e_states::RUNNING)
		{
			vectors.m_v_DPS = ICM20948.v_DPS();
			vectors.m_v_g = ICM20948.v_g();
			vectors.m_v_uT = ICM20948.v_uT();
			vectors.m_v_K_g = IMU.v_K_g();
			// AZIMUTH
			ROBO_math::vector v_uT_calibrated = vectors.m_v_uT + calmag_offset;
			v_uT_calibrated *= calmag_gain;

			const ROBO_math::vector e_z{0.0, 0.0, -1.0};
			const float scalar_product = std::clamp(e_z.scalar_product(vectors.m_v_K_g), -1.0f, 1.0f);
			const float a_g = std::acos(scalar_product) / 2.0f;
			auto axis = e_z.vector_product(vectors.m_v_K_g).normalized();
			if (axis.is_null() && scalar_product < 0.0f)
			{
				axis = {1.0, 0.0, 0.0};
			}
			const ROBO_math::quaternion q_Rg(std::cos(a_g), axis * std::sin(a_g));
			ROBO_math::vector v_uT_Rg = q_Rg * v_uT_calibrated.normalized() * q_Rg.conjugated();
			const ROBO_math::vector v_azimuth_current = ROBO_math::vector(v_uT_Rg.x(), v_uT_Rg.y(), 0).normalized();
			if (!v_azimuth_current.is_null() && std::isfinite(v_azimuth_current.x()) && std::isfinite(v_azimuth_current.y()))
			{
				if (v_azimuth_first)
				{
					vectors.m_v_azimuth = v_azimuth_current;
					v_azimuth_first = false;
				}
				else
				{
					vectors.m_v_azimuth = (v_azimuth_current * m_settings.m_K_magnetometer + vectors.m_v_azimuth * float(1.0 - m_settings.m_K_magnetometer)).normalized();
				}
			}
			xQueueOverwrite(m_vectors_QueueHandle, &vectors);
		}
		if ((xEventGroupClearBits(m_EventGroupHandle, COMMAND_CALMAG) & COMMAND_CALMAG) != 0)
		{
			if (e_states::IDLE == m_state)
			{
				xEventGroupSetBits(m_EventGroupHandle, EVENT_CALMAG_STARTED);
				m_state = e_states::CALMAG;
				calmag_vector_2 = {0.0, 0.0, 0.0};
				calmag_vector_1 = {0.0, 0.0, 0.0};
				calmag_vectors_counter = 0;
			}
			else
			{
				xEventGroupSetBits(m_EventGroupHandle, EVENT_CALMAG_REFUSED);
			}
		}
		if (e_states::CALMAG == m_state)
		{
			while (true)
			{
				if (!calmag_vector_2.is_null())
				{
					const float scalar_product = std::clamp(vectors.m_v_K_g.scalar_product(calmag_vector_2), -1.0f, 1.0f);
					const float degrees = std::acos(scalar_product) / ROBO_math::DEGREES_TO_RADIANS;
					if (degrees < m_settings.m_calmag.m_degrees_2)
					{
						break;
					}
				}
				if (!calmag_vector_1.is_null())
				{
					const float scalar_product = std::clamp(vectors.m_v_K_g.scalar_product(calmag_vector_1), -1.0f, 1.0f);
					const float degrees = std::acos(scalar_product) / ROBO_math::DEGREES_TO_RADIANS;
					if (degrees >= m_settings.m_calmag.m_degrees_1)
					{
						calmag_vector_2 = calmag_vector_1;
						calmag_vector_1 = vectors.m_v_K_g;
						vectors.m_v_uT.log(TAG);
						ESP_LOGI(TAG, "%0.3f", sqrt(vectors.m_v_uT.x() * vectors.m_v_uT.x() + vectors.m_v_uT.y() * vectors.m_v_uT.y() + vectors.m_v_uT.z() * vectors.m_v_uT.z()));
						calmag_D.set(calmag_vectors_counter, 0, vectors.m_v_uT.x() * vectors.m_v_uT.x());
						calmag_D.set(calmag_vectors_counter, 1, vectors.m_v_uT.y() * vectors.m_v_uT.y());
						calmag_D.set(calmag_vectors_counter, 2, vectors.m_v_uT.z() * vectors.m_v_uT.z());
						calmag_D.set(calmag_vectors_counter, 3, 2 * vectors.m_v_uT.x());
						calmag_D.set(calmag_vectors_counter, 4, 2 * vectors.m_v_uT.y());
						calmag_D.set(calmag_vectors_counter, 5, 2 * vectors.m_v_uT.z());
						++calmag_vectors_counter;
					}
				}
				else
				{
					calmag_vector_1 = vectors.m_v_K_g;
				}
				break;
			}
			if (calmag_vectors_counter >= m_settings.m_calmag.m_vectors)
			{
				ROBO_math::matrix calmag_DT = calmag_D.transposed();
				const auto calmag_inverse = inverse(calmag_DT * calmag_D);
				if (calmag_inverse.rows() != 6 || calmag_inverse.columns() != 6)
				{
					m_state = e_states::IDLE;
					xEventGroupSetBits(m_EventGroupHandle, EVENT_CALMAG_FAILED);
					continue;
				}
				ROBO_math::matrix calmag_M = calmag_inverse * calmag_DT;
				ROBO_math::matrix calmag_ones(m_settings.m_calmag.m_vectors, 1);
				for (int i = 0; i < m_settings.m_calmag.m_vectors; ++i)
				{
					calmag_ones.set(i, 0, 1);
				}
				const auto calmag_V = calmag_M * calmag_ones;
				auto calibration = m_settings.m_calmag;
				calibration.m_offset_x = calmag_V.at(3, 0) / calmag_V.at(0, 0);
				calibration.m_offset_y = calmag_V.at(4, 0) / calmag_V.at(1, 0);
				calibration.m_offset_z = calmag_V.at(5, 0) / calmag_V.at(2, 0);
				double G = 1.0;
				G += calmag_V.at(3, 0) * calmag_V.at(3, 0) / calmag_V.at(0, 0);
				G += calmag_V.at(4, 0) * calmag_V.at(4, 0) / calmag_V.at(1, 0);
				G += calmag_V.at(5, 0) * calmag_V.at(5, 0) / calmag_V.at(2, 0);
				calibration.m_gain_x = std::sqrt(calmag_V.at(0, 0) / G);
				calibration.m_gain_y = std::sqrt(calmag_V.at(1, 0) / G);
				calibration.m_gain_z = std::sqrt(calmag_V.at(2, 0) / G);
				if (!std::isfinite(calibration.m_offset_x) || !std::isfinite(calibration.m_offset_y) || !std::isfinite(calibration.m_offset_z) || !std::isfinite(calibration.m_gain_x) || !std::isfinite(calibration.m_gain_y) || !std::isfinite(calibration.m_gain_z) || calibration.m_gain_x <= 0.0f || calibration.m_gain_y <= 0.0f || calibration.m_gain_z <= 0.0f)
				{
					m_state = e_states::IDLE;
					xEventGroupSetBits(m_EventGroupHandle, EVENT_CALMAG_FAILED);
					continue;
				}
				m_settings.m_calmag = calibration;
				ESP_LOGW(TAG, "ox: %0.5f oy: %0.5f oz: %0.5f", m_settings.m_calmag.m_offset_x, m_settings.m_calmag.m_offset_y, m_settings.m_calmag.m_offset_z);
				ESP_LOGW(TAG, "gx: %0.5f gy: %0.5f gz: %0.5f", m_settings.m_calmag.m_gain_x, m_settings.m_calmag.m_gain_y, m_settings.m_calmag.m_gain_z);
				calmag_offset = {m_settings.m_calmag.m_offset_x, m_settings.m_calmag.m_offset_y, m_settings.m_calmag.m_offset_z};
				calmag_gain = {m_settings.m_calmag.m_gain_x, m_settings.m_calmag.m_gain_y, m_settings.m_calmag.m_gain_z};
				m_state = e_states::IDLE;
				xEventGroupSetBits(m_EventGroupHandle, EVENT_CALMAG_DONE);
			}
		}
		ROBO_timer::tick_t spent_micros = ROBO_timer::interval(ROBO_timer::micros(), start_micros);
		ROBO_debug::set(0, std::to_string(spent_micros));
	}
}

void ROBO_FC::start()
{
	m_EventGroupHandle = xEventGroupCreate();
	ESP_ERROR_CHECK(m_EventGroupHandle ? ESP_OK : ESP_ERR_NO_MEM);
	m_vectors_QueueHandle = xQueueCreate(1, sizeof(s_vectors));
	ESP_ERROR_CHECK(m_vectors_QueueHandle ? ESP_OK : ESP_ERR_NO_MEM);
	ESP_ERROR_CHECK(xTaskCreatePinnedToCore(Task, TASK_NAME, TASK_STACK_SIZE, nullptr, 1, &m_TaskHandle, 1) == pdPASS ? ESP_OK : ESP_FAIL);
	xEventGroupWaitBits(m_EventGroupHandle, EVENT_STARTED, pdTRUE, pdTRUE, portMAX_DELAY);
}
