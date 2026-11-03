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
				gpio_num_t _SCLK_gpio_num = {GPIO_NUM_NC};
				gpio_num_t _SDO_gpio_num = {GPIO_NUM_NC};
				gpio_num_t _SDI_gpio_num = {GPIO_NUM_NC};
			} _SPI;
			struct SPI_ICM20948
			{
				gpio_num_t _NCS_gpio_num = {GPIO_NUM_NC};
				gpio_num_t _INT_gpio_num = {GPIO_NUM_NC};
			} _SPI_ICM20948;
			struct ICM20948
			{
				bool _FCHOICE = {false};
				uint8_t _SMPLRT_DIV = {0};
				uint8_t _GYRO_FS = {0};
				uint8_t _GYRO_DLPFCFG = {0};
				uint8_t _ACCEL_FS = {0};
				uint8_t _ACCEL_DLPFCFG = {0};
			} _ICM20948;
			struct IMU
			{
				float _SOR_deviation_g_float = {0.030};
				uint16_t _SOR_counts = {500};
				float _K_gyroscope_float = {0.995};
			} _IMU;
			struct calmag
			{
				uint8_t _degrees_1 = {5};
				uint8_t _degrees_2 = {10};
				uint16_t _vectors = {1000};
				float _offset_x = {0.0};
				float _offset_y = {0.0};
				float _offset_z = {0.0};
				float _gain_x = {1.0};
				float _gain_y = {1.0};
				float _gain_z = {1.0};
			} _calmag;
			float _K_magnetometer = {0.01};
		};
		static __settings _settings;
		struct __vectors
		{
			ROBO_math::vector _v_DPS;
			ROBO_math::vector _v_g;
			ROBO_math::vector _v_uT;
			ROBO_math::vector _v_K_g;
			ROBO_math::vector _v_azimuth;
		};
		static constexpr EventBits_t __Event_idle = __bit_1;
		static constexpr EventBits_t __Command_calmag = __bit_2;
		static constexpr EventBits_t __Event_calmag_refused = __bit_3;
		static constexpr EventBits_t __Event_calmag_started = __bit_4;
		static constexpr EventBits_t __Event_calmag_done = __bit_5;
	private:
		static constexpr auto __TAG = "ROBO_FC";
		static constexpr auto __Task_name = "FC";
		static constexpr auto __Task_stack_size = 4096;
		static TaskHandle_t _TaskHandle;
		static EventGroupHandle_t _EventGroupHandle;
		static void Task(void* args);
		static QueueHandle_t _vectors_QueueHandle;
		static constexpr EventBits_t __Event_started = __bit_0;
		enum class __states
		{
			SOR,
			idle,
			calmag,
			running
		};
		static __states _state;
	public:
		void start();
		bool idle()
		{
			return (xEventGroupClearBits(_EventGroupHandle, __Event_idle) & __Event_idle) != 0;
		}
		void calmag()
		{
			xEventGroupSetBits(_EventGroupHandle, __Command_calmag);
		}
		bool calmag_started()
		{
			return (xEventGroupClearBits(_EventGroupHandle, __Event_calmag_started) & __Event_calmag_started) != 0;
		}
		bool calmag_refused()
		{
			return (xEventGroupClearBits(_EventGroupHandle, __Event_calmag_refused) & __Event_calmag_refused) != 0;
		}
		bool calmag_done()
		{
			return (xEventGroupClearBits(_EventGroupHandle, __Event_calmag_done) & __Event_calmag_done) != 0;
		}
		inline bool vectors(__vectors& vectors)
		{
			return xQueueReceive(_vectors_QueueHandle, &vectors, 0) == pdPASS;
		}
		ROBO_FC()
		{}
};
