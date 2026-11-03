#include "FC.h"
#include "debug.h"

ROBO_FC::__settings ROBO_FC::_settings = {};
TaskHandle_t ROBO_FC::_TaskHandle = {};
EventGroupHandle_t ROBO_FC::_EventGroupHandle = {};
QueueHandle_t ROBO_FC::_vectors_QueueHandle = {};
ROBO_FC::__states ROBO_FC::_state = {ROBO_FC::__states::SOR};

void ROBO_FC::Task(void* args)
{
	ROBO_ICM20948 _ICM20948(_settings._SPI._SCLK_gpio_num, _settings._SPI._SDO_gpio_num, _settings._SPI._SDI_gpio_num, _settings._SPI_ICM20948._NCS_gpio_num, _settings._SPI_ICM20948._INT_gpio_num);
	ROBO_IMU _IMU;

	// SETTINGS
	_ICM20948.set_FCHOICE(_settings._ICM20948._FCHOICE);
	_ICM20948.set_SMPLRT_DIV(_settings._ICM20948._SMPLRT_DIV);
	switch (_settings._ICM20948._GYRO_FS)
	{
		case 0:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::_250DPS);
				break;
			}
		case 1:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::_500DPS);
				break;
			}
		case 2:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::_1000DPS);
				break;
			}
		case 3:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::_2000DPS);
				break;
			}
	}
	_ICM20948.set_GYRO_DLPFCFG(_settings._ICM20948._GYRO_DLPFCFG);
	switch (_settings._ICM20948._ACCEL_FS)
	{
		case 0:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::_2g);
				break;
			}
		case 1:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::_4g);
				break;
			}
		case 2:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::_8g);
				break;
			}
		case 3:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::_16g);
				break;
			}
	}
	_ICM20948.set_ACCEL_DLPFCFG(_settings._ICM20948._ACCEL_DLPFCFG);
	_ICM20948.initialize();
	_IMU.set_output_rate(_ICM20948.output_rate());
	_IMU.set_SOR_deviation_g(_settings._IMU._SOR_deviation_g_float);
	_IMU.set_SOR_counts(_settings._IMU._SOR_counts);
	_IMU.set_K_gyroscope(_settings._IMU._K_gyroscope_float);
	_IMU.initialize();
	ESP_LOGI(__TAG, "calmag: degrees 1: %u", _settings._calmag._degrees_1);
	ESP_LOGI(__TAG, "calmag: degrees 2: %u", _settings._calmag._degrees_2);
	ESP_LOGI(__TAG, "calmag: vectors: %u", _settings._calmag._vectors);
	ESP_LOGI(__TAG, "calmag: offset X: %0.3f", _settings._calmag._offset_x);
	ESP_LOGI(__TAG, "calmag: offset Y: %0.3f", _settings._calmag._offset_y);
	ESP_LOGI(__TAG, "calmag: offset Z: %0.3f", _settings._calmag._offset_z);
	ESP_LOGI(__TAG, "calmag: gain X: %0.3f", _settings._calmag._gain_x);
	ESP_LOGI(__TAG, "calmag: gain Y: %0.3f", _settings._calmag._gain_y);
	ESP_LOGI(__TAG, "calmag: gain Z: %0.3f", _settings._calmag._gain_z);
	_ICM20948.set_Notify_Task_Handle(xTaskGetCurrentTaskHandle());
	xEventGroupSetBits(_EventGroupHandle, __Event_started);

	// MAIN LOOP
	__vectors vectors;
	ROBO_math::vector calmag_vector_2;
	ROBO_math::vector calmag_vector_1;
	ROBO_math::matrix calmag_D(_settings._calmag._vectors, 6);
	ROBO_math::vector calmag_offset = {_settings._calmag._offset_x, _settings._calmag._offset_y, _settings._calmag._offset_z};
	ROBO_math::vector calmag_gain = {_settings._calmag._gain_x, _settings._calmag._gain_y, _settings._calmag._gain_z};
	bool v_azimuth_first = true;
	unsigned int calmag_vectors_counter = {0};
	while (true)
	{
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		ROBO_timer::__type start_micros = ROBO_timer::micros();
		_ICM20948.process();
		_IMU.set_v_DPS(_ICM20948.v_DPS());
		_IMU.set_v_g(_ICM20948.v_g());
		_IMU.process();
		if (__states::SOR == _state && ROBO_IMU::__states::running == _IMU.state())
		{
			_state = __states::idle;
			xEventGroupSetBits(_EventGroupHandle, __Event_idle);
		}
		if (_IMU.state() == ROBO_IMU::__states::running)
		{
			vectors._v_DPS = _ICM20948.v_DPS();
			vectors._v_g = _ICM20948.v_g();
			vectors._v_uT = _ICM20948.v_uT();
			vectors._v_K_g = _IMU.v_K_g();
			// AZIMUTH
			ROBO_math::vector v_uT_calibrated = vectors._v_uT + calmag_offset;
			v_uT_calibrated *= calmag_gain;
			ROBO_math::vector e_z = {0.0, 0.0, -1.0};
			float a_g = std::acos(e_z.scalar_product(vectors._v_K_g)) / 2.0;
			ROBO_math::quaternion q_Rg(std::cos(a_g), e_z.vector_product(vectors._v_K_g).normalized() * std::sin(a_g));
			ROBO_math::vector v_uT_Rg = q_Rg * v_uT_calibrated.normalized() * -q_Rg;
			ROBO_math::vector v_azimuth_current = ROBO_math::vector(v_uT_Rg.x(), v_uT_Rg.y(), 0).normalized();
			/*
			ROBO_math::vector e_z = {0.0, 0.0, -1.0};
			ROBO_math::vector v_x = {vectors._v_K_g.x(), 0.0, vectors._v_K_g.z()};
			float a_x = std::acos(e_z.scalar_product(v_x.normalized()));
			ROBO_math::vector v_y = {0.0, vectors._v_K_g.y(), vectors._v_K_g.z()};
			float a_y = std::acos(e_z.scalar_product(v_y.normalized()));
//			ESP_LOGW(__TAG, "%05.2f:%05.2f", a_x / ROBO_math::__degrees_to_radians, a_y / ROBO_math::__degrees_to_radians);
			*/
//			ROBO_math::vector v_azimuth_current = ROBO_math::vector(v_uT_calibrated.x(), v_uT_calibrated.y(), 0).normalized();
			if (v_azimuth_first)
			{
				vectors._v_azimuth = v_azimuth_current;
				v_azimuth_first = false;
			}
			else
			{
				vectors._v_azimuth = (v_azimuth_current * _settings._K_magnetometer + vectors._v_azimuth * float(1.0 - _settings._K_magnetometer)).normalized();
			}
			xQueueSend(_vectors_QueueHandle, &vectors, 0);
		}
		if ((xEventGroupClearBits(_EventGroupHandle, __Command_calmag) & __Command_calmag) != 0)
		{
			if (__states::idle == _state)
			{
				xEventGroupSetBits(_EventGroupHandle, __Event_calmag_started);
				_state = __states::calmag;
				calmag_vector_2 = {0.0, 0.0, 0.0};
				calmag_vector_1 = {0.0, 0.0, 0.0};
				calmag_vectors_counter = 0;
			}
			else
			{
				xEventGroupSetBits(_EventGroupHandle, __Event_calmag_refused);
			}
		}
		if (__states::calmag == _state)
		{
			while (true)
			{
				if (!calmag_vector_2.is_null())
				{
					float scalar_product = vectors._v_K_g.scalar_product(calmag_vector_2);
					if (scalar_product > 1.0)
					{
						scalar_product = 1.0;
					}
					if (scalar_product < -1.0)
					{
						scalar_product = -1.0;
					}
					float degrees = std::acos(scalar_product) / ROBO_math::__degrees_to_radians;
					if (degrees < _settings._calmag._degrees_2)
					{
						break;
					}
				}
				if (!calmag_vector_1.is_null())
				{
					float scalar_product = vectors._v_K_g.scalar_product(calmag_vector_1);
					if (scalar_product > 1.0)
					{
						scalar_product = 1.0;
					}
					if (scalar_product < -1.0)
					{
						scalar_product = -1.0;
					}
					float degrees = std::acos(scalar_product) / ROBO_math::__degrees_to_radians;
					if (degrees >= _settings._calmag._degrees_1)
					{
						calmag_vector_2 = calmag_vector_1;
						calmag_vector_1 = vectors._v_K_g;
						vectors._v_uT.log(__TAG);
						ESP_LOGI(__TAG, "%0.3f", sqrt(vectors._v_uT.x() * vectors._v_uT.x() + vectors._v_uT.y() * vectors._v_uT.y() + vectors._v_uT.z() * vectors._v_uT.z()));
						calmag_D.set(calmag_vectors_counter, 0, vectors._v_uT.x() * vectors._v_uT.x());
						calmag_D.set(calmag_vectors_counter, 1, vectors._v_uT.y() * vectors._v_uT.y());
						calmag_D.set(calmag_vectors_counter, 2, vectors._v_uT.z() * vectors._v_uT.z());
						calmag_D.set(calmag_vectors_counter, 3, 2 * vectors._v_uT.x());
						calmag_D.set(calmag_vectors_counter, 4, 2 * vectors._v_uT.y());
						calmag_D.set(calmag_vectors_counter, 5, 2 * vectors._v_uT.z());
						++calmag_vectors_counter;
					}
				}
				else
				{
					calmag_vector_1 = vectors._v_K_g;
				}
				break;
			}
			if (calmag_vectors_counter >= _settings._calmag._vectors)
			{
				ROBO_math::matrix calmag_DT = calmag_D.transposed();
				ROBO_math::matrix calmag_M = inverse(calmag_DT * calmag_D) * calmag_DT;
				ROBO_math::matrix calmag_ones(_settings._calmag._vectors, 1);
				for (int i = 0; i < _settings._calmag._vectors; ++i)
				{
					calmag_ones.set(i, 0, 1);
				}
				ROBO_math::matrix calmag_V(_settings._calmag._vectors, 1);
				calmag_V = calmag_M * calmag_ones;
				_settings._calmag._offset_x = calmag_V.at(3, 0) / calmag_V.at(0, 0);
				_settings._calmag._offset_y = calmag_V.at(4, 0) / calmag_V.at(1, 0);
				_settings._calmag._offset_z = calmag_V.at(5, 0) / calmag_V.at(2, 0);
				double G = 1.0;
				G += calmag_V.at(3, 0) * calmag_V.at(3, 0) / calmag_V.at(0, 0);
				G += calmag_V.at(4, 0) * calmag_V.at(4, 0) / calmag_V.at(1, 0);
				G += calmag_V.at(5, 0) * calmag_V.at(5, 0) / calmag_V.at(2, 0);
				_settings._calmag._gain_x = sqrt(calmag_V.at(0, 0) / G);
				_settings._calmag._gain_y = sqrt(calmag_V.at(1, 0) / G);
				_settings._calmag._gain_z = sqrt(calmag_V.at(2, 0) / G);
				ESP_LOGW(__TAG, "ox: %0.5f oy: %0.5f oz: %0.5f", _settings._calmag._offset_x, _settings._calmag._offset_y, _settings._calmag._offset_z);
				ESP_LOGW(__TAG, "gx: %0.5f gy: %0.5f gz: %0.5f", _settings._calmag._gain_x, _settings._calmag._gain_y, _settings._calmag._gain_z);
				calmag_offset = {_settings._calmag._offset_x, _settings._calmag._offset_y, _settings._calmag._offset_z};
				calmag_gain = {_settings._calmag._gain_x, _settings._calmag._gain_y, _settings._calmag._gain_z};
				_state = __states::idle;
				xEventGroupSetBits(_EventGroupHandle, __Event_calmag_done);
			}
		}
		ROBO_timer::__type spent_micros = ROBO_timer::interval(ROBO_timer::micros(), start_micros);
		ROBO_debug::set(0, std::to_string(spent_micros));
	}
}

void ROBO_FC::start()
{
	_EventGroupHandle = xEventGroupCreate();
	_vectors_QueueHandle = xQueueCreate(1, sizeof(__vectors));
	xTaskCreatePinnedToCore(Task, __Task_name, __Task_stack_size, NULL, 1, &_TaskHandle, 1);
	xEventGroupWaitBits(_EventGroupHandle, __Event_started, pdTRUE, pdTRUE, portMAX_DELAY);
}
