#pragma once

#include <queue>
#include "thread.h"
#include "control.h"
#include "_MQTT/processor.h"

class CONTROL_SMS: public CONTROL_thread
{
	private:
		static constexpr auto TAG = "CONTROL_SMS";
		enum class e_states
		{
			NORMAL,
			WAITING,
			FAILURE
		};
		CONTROL& m_control;
		CONTROL_MQTT_processor& m_MQTT_processor;
		e_states m_state{e_states::NORMAL};
		ROBO_timer::tick_t m_failure_millis{};
		void notify(const CONTROL::e_L_states L_state);
		static constexpr auto SMS_QUEUE_MAX_SIZE = 8;
		struct __notification
		{
			std::string message;
			std::string phones[CONTROL_settings::SMS::PHONES];
			int index{0};
		};
		std::queue<__notification> m_SMS_queue;
		ROBO_SIM800L::__command m_command_SMS;
		bool m_SMS_active{false};
		static constexpr auto SMS_MAX_RETRIES = 2;
		static constexpr auto SMS_RETRY_INTERVAL_MILLIS = 30000;
		static constexpr auto SMS_PUSH_INTERVAL_MILLIS = 1000;
		uint8_t m_SMS_retries{0};
		ROBO_timer::tick_t m_SMS_wait_started_millis{};
		ROBO_timer::tick_t m_SMS_wait_interval_millis{};
		void process_SMS();
		void process_SMS_receive();
		void process_SMS_command(const ROBO_SIM800L::__SMS_message& SMS);
		bool SMS_authorized(const std::string& phone) const;
		std::string SMS_status();
		static std::string SMS_float(const float_optional_t value);
		std::string SMS_frequency();
		std::string SMS_climate();
	public:
		void process_raw() override;
		CONTROL_SMS(CONTROL_settings& settings, CONTROL& control, CONTROL_MQTT_processor& MQTT_processor):
			CONTROL_thread(settings),
			m_control(control),
			m_MQTT_processor(MQTT_processor)
		{}
};
