#pragma once

#include "common.h"
#include "base.h"
#include "math.h"
#include "ICM20948.h"
#include "IMU.h"

class ROBO_FC
{
	public:
		struct __settings
		{
			struct SPI
			{
				gpio_num_t SCLK_gpio_num_{GPIO_NUM_NC};
				gpio_num_t SDO_gpio_num_{GPIO_NUM_NC};
				gpio_num_t SDI_gpio_num_{GPIO_NUM_NC};
			} SPI_;
			struct SPI_ICM20948
			{
				gpio_num_t NCS_gpio_num_{GPIO_NUM_NC};
				gpio_num_t INT_gpio_num_{GPIO_NUM_NC};
			} SPI_ICM20948_;
			struct ICM20948
			{
				bool FCHOICE_{false};
				uint8_t SMPLRT_DIV_{0};
				uint8_t GYRO_FS_{0};
				uint8_t GYRO_DLPFCFG_{0};
				uint8_t ACCEL_FS_{0};
				uint8_t ACCEL_DLPFCFG_{0};
			} ICM20948_;
			struct IMU
			{
				float SOR_deviation_g_float_{0.030};
				uint16_t SOR_counts_{500};
				float K_gyroscope_float_{0.995};
			} IMU_;
			struct calmag
			{
				uint8_t degrees_1_{5};
				uint8_t degrees_2_{10};
				uint16_t vectors_{1000};
				float offset_x_{0.0};
				float offset_y_{0.0};
				float offset_z_{0.0};
				float gain_x_{1.0};
				float gain_y_{1.0};
				float gain_z_{1.0};
			} calmag_;
			float K_magnetometer_{0.01};
		};
		static __settings settings_;
		struct __vectors
		{
			ROBO_math::vector v_DPS_;
			ROBO_math::vector v_g_;
			ROBO_math::vector v_uT_;
			ROBO_math::vector v_K_g_;
			ROBO_math::vector v_azimuth_;
		};
		static constexpr EventBits_t EVENT_IDLE = BIT_1;
		static constexpr EventBits_t COMMAND_CALMAG = BIT_2;
		static constexpr EventBits_t EVENT_CALMAG_REFUSED = BIT_3;
		static constexpr EventBits_t EVENT_CALMAG_STARTED = BIT_4;
		static constexpr EventBits_t EVENT_CALMAG_DONE = BIT_5;
	private:
		static constexpr auto TAG = "ROBO_FC";
		static constexpr auto TASK_NAME = "FC";
		static constexpr auto TASK_STACK_SIZE = 4096;
		static TaskHandle_t TaskHandle_;
		static EventGroupHandle_t EventGroupHandle_;
		static void Task(void* args);
		static QueueHandle_t vectors_QueueHandle_;
		static constexpr EventBits_t EVENT_STARTED = BIT_0;
		enum class __states
		{
			SOR,
			IDLE,
			CALMAG,
			RUNNING
		};
		static __states state_;
	public:
		void start();
		bool idle()
		{
			return (xEventGroupClearBits(EventGroupHandle_, EVENT_IDLE) & EVENT_IDLE) != 0;
		}
		void calmag()
		{
			xEventGroupSetBits(EventGroupHandle_, COMMAND_CALMAG);
		}
		bool calmag_started()
		{
			return (xEventGroupClearBits(EventGroupHandle_, EVENT_CALMAG_STARTED) & EVENT_CALMAG_STARTED) != 0;
		}
		bool calmag_refused()
		{
			return (xEventGroupClearBits(EventGroupHandle_, EVENT_CALMAG_REFUSED) & EVENT_CALMAG_REFUSED) != 0;
		}
		bool calmag_done()
		{
			return (xEventGroupClearBits(EventGroupHandle_, EVENT_CALMAG_DONE) & EVENT_CALMAG_DONE) != 0;
		}
		inline bool vectors(__vectors& vectors)
		{
			return xQueueReceive(vectors_QueueHandle_, &vectors, 0) == pdPASS;
		}
		ROBO_FC()
		{}
};
