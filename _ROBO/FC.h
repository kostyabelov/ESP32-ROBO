#pragma once

#include "common.h"
#include "base.h"
#include "math.h"
#include "ICM20948.h"
#include "IMU.h"
#include <type_traits>

class ROBO_FC
{
	public:
		struct s_settings
		{
			struct
			{
				gpio_num_t m_SCLK_gpio_num{GPIO_NUM_NC};
				gpio_num_t m_SDO_gpio_num{GPIO_NUM_NC};
				gpio_num_t m_SDI_gpio_num{GPIO_NUM_NC};
			} m_SPI;
			struct
			{
				gpio_num_t m_NCS_gpio_num{GPIO_NUM_NC};
				gpio_num_t m_INT_gpio_num{GPIO_NUM_NC};
			} m_SPI_ICM20948;
			struct
			{
				bool m_FCHOICE{false};
				uint8_t m_SMPLRT_DIV{0};
				uint8_t m_GYRO_FS{0};
				uint8_t m_GYRO_DLPFCFG{0};
				uint8_t m_ACCEL_FS{0};
				uint8_t m_ACCEL_DLPFCFG{0};
			} m_ICM20948;
			struct
			{
				float m_SOR_deviation_g_float{0.030};
				uint16_t m_SOR_counts{500};
				float m_K_gyroscope_float{0.995};
			} m_IMU;
			struct
			{
				uint8_t m_degrees_1{5};
				uint8_t m_degrees_2{10};
				uint16_t m_vectors{1000};
				float m_offset_x{0.0};
				float m_offset_y{0.0};
				float m_offset_z{0.0};
				float m_gain_x{1.0};
				float m_gain_y{1.0};
				float m_gain_z{1.0};
			} m_calmag;
			float m_K_magnetometer{0.01};
		};
		static s_settings m_settings;
		struct s_vectors
		{
			ROBO_math::vector m_v_DPS;
			ROBO_math::vector m_v_g;
			ROBO_math::vector m_v_uT;
			ROBO_math::vector m_v_K_g;
			ROBO_math::vector m_v_azimuth;
		};
		static_assert(std::is_trivially_copyable_v<s_vectors>);
		static constexpr EventBits_t EVENT_IDLE{BIT_1};
		static constexpr EventBits_t COMMAND_CALMAG{BIT_2};
		static constexpr EventBits_t EVENT_CALMAG_REFUSED{BIT_3};
		static constexpr EventBits_t EVENT_CALMAG_STARTED{BIT_4};
		static constexpr EventBits_t EVENT_CALMAG_DONE{BIT_5};
		static constexpr EventBits_t EVENT_CALMAG_FAILED{BIT_6};
	private:
		static constexpr auto TAG{"ROBO_FC"};
		static constexpr auto TASK_NAME{"FC"};
		static constexpr auto TASK_STACK_SIZE{4096};
		inline static TaskHandle_t m_TaskHandle{};
		inline static EventGroupHandle_t m_EventGroupHandle{};
		static void Task(void* args);
		inline static QueueHandle_t m_vectors_QueueHandle{};
		static constexpr EventBits_t EVENT_STARTED{BIT_0};
		enum class e_states
		{
			SOR,
			IDLE,
			CALMAG,
			RUNNING
		};
		inline static e_states m_state{ROBO_FC::e_states::SOR};
	public:
		void start();
		bool idle()
		{
			return (xEventGroupClearBits(m_EventGroupHandle, EVENT_IDLE) & EVENT_IDLE) != 0;
		}
		void calmag()
		{
			xEventGroupSetBits(m_EventGroupHandle, COMMAND_CALMAG);
		}
		bool calmag_started()
		{
			return (xEventGroupClearBits(m_EventGroupHandle, EVENT_CALMAG_STARTED) & EVENT_CALMAG_STARTED) != 0;
		}
		bool calmag_refused()
		{
			return (xEventGroupClearBits(m_EventGroupHandle, EVENT_CALMAG_REFUSED) & EVENT_CALMAG_REFUSED) != 0;
		}
		bool calmag_failed()
		{
			return (xEventGroupClearBits(m_EventGroupHandle, EVENT_CALMAG_FAILED) & EVENT_CALMAG_FAILED) != 0;
		}
		bool calmag_done()
		{
			return (xEventGroupClearBits(m_EventGroupHandle, EVENT_CALMAG_DONE) & EVENT_CALMAG_DONE) != 0;
		}
		inline bool vectors(s_vectors& vectors)
		{
			return xQueueReceive(m_vectors_QueueHandle, &vectors, 0) == pdPASS;
		}
		ROBO_FC()
		{}
};

inline ROBO_FC::s_settings ROBO_FC::m_settings{};
