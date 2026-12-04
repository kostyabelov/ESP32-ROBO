#include "FC.h"
#include "debug.h"

ROBO_FC::__settings ROBO_FC::settings_{};
TaskHandle_t ROBO_FC::TaskHandle_{};
EventGroupHandle_t ROBO_FC::EventGroupHandle_{};
QueueHandle_t ROBO_FC::vectors_QueueHandle_{};
ROBO_FC::__states ROBO_FC::state_{ROBO_FC::__states::SOR};

void ROBO_FC::Task(void* args)
{
	ROBO_ICM20948 _ICM20948(settings_.SPI_.SCLK_gpio_num_, settings_.SPI_.SDO_gpio_num_, settings_.SPI_.SDI_gpio_num_, settings_.SPI_ICM20948_.NCS_gpio_num_, settings_.SPI_ICM20948_.INT_gpio_num_);
	ROBO_IMU _IMU;

	// SETTINGS
	_ICM20948.set_FCHOICE(settings_.ICM20948_.FCHOICE_);
	_ICM20948.set_SMPLRT_DIV(settings_.ICM20948_.SMPLRT_DIV_);
	switch (settings_.ICM20948_.GYRO_FS_)
	{
		case 0:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::VALUE_250DPS);
				break;
			}
		case 1:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::VALUE_500DPS);
				break;
			}
		case 2:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::VALUE_1000DPS);
				break;
			}
		case 3:
			{
				_ICM20948.set_GYRO_FS(ROBO_ICM20948::__GYRO_FS::VALUE_2000DPS);
				break;
			}
	}
	_ICM20948.set_GYRO_DLPFCFG(settings_.ICM20948_.GYRO_DLPFCFG_);
	switch (settings_.ICM20948_.ACCEL_FS_)
	{
		case 0:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::VALUE_2G);
				break;
			}
		case 1:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::VALUE_4G);
				break;
			}
		case 2:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::VALUE_8G);
				break;
			}
		case 3:
			{
				_ICM20948.set_ACCEL_FS(ROBO_ICM20948::__ACCEL_FS::VALUE_16G);
				break;
			}
	}
	_ICM20948.set_ACCEL_DLPFCFG(settings_.ICM20948_.ACCEL_DLPFCFG_);
	_ICM20948.initialize();
	_IMU.set_output_rate(_ICM20948.output_rate());
	_IMU.set_SOR_deviation_g(settings_.IMU_.SOR_deviation_g_float_);
	_IMU.set_SOR_counts(settings_.IMU_.SOR_counts_);
	_IMU.set_K_gyroscope(settings_.IMU_.K_gyroscope_float_);
	_IMU.initialize();
	ESP_LOGI(TAG, "calmag: degrees 1: %u", settings_.calmag_.degrees_1_);
	ESP_LOGI(TAG, "calmag: degrees 2: %u", settings_.calmag_.degrees_2_);
	ESP_LOGI(TAG, "calmag: vectors: %u", settings_.calmag_.vectors_);
	ESP_LOGI(TAG, "calmag: offset X: %0.3f", settings_.calmag_.offset_x_);
	ESP_LOGI(TAG, "calmag: offset Y: %0.3f", settings_.calmag_.offset_y_);
	ESP_LOGI(TAG, "calmag: offset Z: %0.3f", settings_.calmag_.offset_z_);
	ESP_LOGI(TAG, "calmag: gain X: %0.3f", settings_.calmag_.gain_x_);
	ESP_LOGI(TAG, "calmag: gain Y: %0.3f", settings_.calmag_.gain_y_);
	ESP_LOGI(TAG, "calmag: gain Z: %0.3f", settings_.calmag_.gain_z_);
	_ICM20948.set_Notify_Task_Handle(xTaskGetCurrentTaskHandle());
	xEventGroupSetBits(EventGroupHandle_, EVENT_STARTED);

	// MAIN LOOP
	__vectors vectors;
	ROBO_math::vector calmag_vector_2;
	ROBO_math::vector calmag_vector_1;
	ROBO_math::matrix calmag_D(settings_.calmag_.vectors_, 6);
	ROBO_math::vector calmag_offset{settings_.calmag_.offset_x_, settings_.calmag_.offset_y_, settings_.calmag_.offset_z_};
	ROBO_math::vector calmag_gain{settings_.calmag_.gain_x_, settings_.calmag_.gain_y_, settings_.calmag_.gain_z_};
	bool v_azimuth_first = true;
	unsigned int calmag_vectors_counter{0};
	while (true)
	{
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		ROBO_timer::tick_t start_micros = ROBO_timer::micros();
		_ICM20948.process();
		_IMU.set_v_DPS(_ICM20948.v_DPS());
		_IMU.set_v_g(_ICM20948.v_g());
		_IMU.process();
		if (__states::SOR == state_ && ROBO_IMU::__states::RUNNING == _IMU.state())
		{
			state_ = __states::IDLE;
			xEventGroupSetBits(EventGroupHandle_, EVENT_IDLE);
		}
		if (_IMU.state() == ROBO_IMU::__states::RUNNING)
		{
			vectors.v_DPS_ = _ICM20948.v_DPS();
			vectors.v_g_ = _ICM20948.v_g();
			vectors.v_uT_ = _ICM20948.v_uT();
			vectors.v_K_g_ = _IMU.v_K_g();
			// AZIMUTH
			ROBO_math::vector v_uT_calibrated = vectors.v_uT_ + calmag_offset;
			v_uT_calibrated *= calmag_gain;
			ROBO_math::vector e_z{0.0, 0.0, -1.0};
			float a_g = std::acos(e_z.scalar_product(vectors.v_K_g_)) / 2.0;
			ROBO_math::quaternion q_Rg(std::cos(a_g), e_z.vector_product(vectors.v_K_g_).normalized() * std::sin(a_g));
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
				vectors.v_azimuth_ = v_azimuth_current;
				v_azimuth_first = false;
			}
			else
			{
				vectors.v_azimuth_ = (v_azimuth_current * settings_.K_magnetometer_ + vectors.v_azimuth_ * float(1.0 - settings_.K_magnetometer_)).normalized();
			}
			xQueueSend(vectors_QueueHandle_, &vectors, 0);
		}
		if ((xEventGroupClearBits(EventGroupHandle_, COMMAND_CALMAG) & COMMAND_CALMAG) != 0)
		{
			if (__states::IDLE == state_)
			{
				xEventGroupSetBits(EventGroupHandle_, EVENT_CALMAG_STARTED);
				state_ = __states::CALMAG;
				calmag_vector_2 = {0.0, 0.0, 0.0};
				calmag_vector_1 = {0.0, 0.0, 0.0};
				calmag_vectors_counter = 0;
			}
			else
			{
				xEventGroupSetBits(EventGroupHandle_, EVENT_CALMAG_REFUSED);
			}
		}
		if (__states::CALMAG == state_)
		{
			while (true)
			{
				if (!calmag_vector_2.is_null())
				{
					float scalar_product = vectors.v_K_g_.scalar_product(calmag_vector_2);
					if (scalar_product > 1.0)
					{
						scalar_product = 1.0;
					}
					if (scalar_product < -1.0)
					{
						scalar_product = -1.0;
					}
					float degrees = std::acos(scalar_product) / ROBO_math::DEGREES_TO_RADIANS;
					if (degrees < settings_.calmag_.degrees_2_)
					{
						break;
					}
				}
				if (!calmag_vector_1.is_null())
				{
					float scalar_product = vectors.v_K_g_.scalar_product(calmag_vector_1);
					if (scalar_product > 1.0)
					{
						scalar_product = 1.0;
					}
					if (scalar_product < -1.0)
					{
						scalar_product = -1.0;
					}
					float degrees = std::acos(scalar_product) / ROBO_math::DEGREES_TO_RADIANS;
					if (degrees >= settings_.calmag_.degrees_1_)
					{
						calmag_vector_2 = calmag_vector_1;
						calmag_vector_1 = vectors.v_K_g_;
						vectors.v_uT_.log(TAG);
						ESP_LOGI(TAG, "%0.3f", sqrt(vectors.v_uT_.x() * vectors.v_uT_.x() + vectors.v_uT_.y() * vectors.v_uT_.y() + vectors.v_uT_.z() * vectors.v_uT_.z()));
						calmag_D.set(calmag_vectors_counter, 0, vectors.v_uT_.x() * vectors.v_uT_.x());
						calmag_D.set(calmag_vectors_counter, 1, vectors.v_uT_.y() * vectors.v_uT_.y());
						calmag_D.set(calmag_vectors_counter, 2, vectors.v_uT_.z() * vectors.v_uT_.z());
						calmag_D.set(calmag_vectors_counter, 3, 2 * vectors.v_uT_.x());
						calmag_D.set(calmag_vectors_counter, 4, 2 * vectors.v_uT_.y());
						calmag_D.set(calmag_vectors_counter, 5, 2 * vectors.v_uT_.z());
						++calmag_vectors_counter;
					}
				}
				else
				{
					calmag_vector_1 = vectors.v_K_g_;
				}
				break;
			}
			if (calmag_vectors_counter >= settings_.calmag_.vectors_)
			{
				ROBO_math::matrix calmag_DT = calmag_D.transposed();
				ROBO_math::matrix calmag_M = inverse(calmag_DT * calmag_D) * calmag_DT;
				ROBO_math::matrix calmag_ones(settings_.calmag_.vectors_, 1);
				for (int i = 0; i < settings_.calmag_.vectors_; ++i)
				{
					calmag_ones.set(i, 0, 1);
				}
				ROBO_math::matrix calmag_V(settings_.calmag_.vectors_, 1);
				calmag_V = calmag_M * calmag_ones;
				settings_.calmag_.offset_x_ = calmag_V.at(3, 0) / calmag_V.at(0, 0);
				settings_.calmag_.offset_y_ = calmag_V.at(4, 0) / calmag_V.at(1, 0);
				settings_.calmag_.offset_z_ = calmag_V.at(5, 0) / calmag_V.at(2, 0);
				double G = 1.0;
				G += calmag_V.at(3, 0) * calmag_V.at(3, 0) / calmag_V.at(0, 0);
				G += calmag_V.at(4, 0) * calmag_V.at(4, 0) / calmag_V.at(1, 0);
				G += calmag_V.at(5, 0) * calmag_V.at(5, 0) / calmag_V.at(2, 0);
				settings_.calmag_.gain_x_ = sqrt(calmag_V.at(0, 0) / G);
				settings_.calmag_.gain_y_ = sqrt(calmag_V.at(1, 0) / G);
				settings_.calmag_.gain_z_ = sqrt(calmag_V.at(2, 0) / G);
				ESP_LOGW(TAG, "ox: %0.5f oy: %0.5f oz: %0.5f", settings_.calmag_.offset_x_, settings_.calmag_.offset_y_, settings_.calmag_.offset_z_);
				ESP_LOGW(TAG, "gx: %0.5f gy: %0.5f gz: %0.5f", settings_.calmag_.gain_x_, settings_.calmag_.gain_y_, settings_.calmag_.gain_z_);
				calmag_offset = {settings_.calmag_.offset_x_, settings_.calmag_.offset_y_, settings_.calmag_.offset_z_};
				calmag_gain = {settings_.calmag_.gain_x_, settings_.calmag_.gain_y_, settings_.calmag_.gain_z_};
				state_ = __states::IDLE;
				xEventGroupSetBits(EventGroupHandle_, EVENT_CALMAG_DONE);
			}
		}
		ROBO_timer::tick_t spent_micros = ROBO_timer::interval(ROBO_timer::micros(), start_micros);
		ROBO_debug::set(0, std::to_string(spent_micros));
	}
}

void ROBO_FC::start()
{
	EventGroupHandle_ = xEventGroupCreate();
	vectors_QueueHandle_ = xQueueCreate(1, sizeof(__vectors));
	xTaskCreatePinnedToCore(Task, TASK_NAME, TASK_STACK_SIZE, nullptr, 1, &TaskHandle_, 1);
	xEventGroupWaitBits(EventGroupHandle_, EVENT_STARTED, pdTRUE, pdTRUE, portMAX_DELAY);
}
