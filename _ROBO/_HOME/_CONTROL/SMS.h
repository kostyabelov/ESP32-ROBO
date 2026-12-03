#pragma once

#include <queue>
#include "thread.h"
#include "control.h"
#include "_MQTT/processor.h"

class CONTROL_SMS: public CONTROL_thread
{
	private:
		static constexpr auto TAG = "CONTROL_SMS";
		enum class __states
		{
			NORMAL,
			WAITING,
			FAILURE
		};
		CONTROL& _control;
		CONTROL_MQTT_processor& _MQTT_processor;
		__states _state{__states::NORMAL};
		ROBO_timer::tick_t _failure_millis{};
		void notify(const CONTROL::__L_states L_state);
		static constexpr auto SMS_QUEUE_MAX_SIZE = 8;
		struct notification_t
		{
			std::string message;
			std::string phones[CONTROL_settings::sms_t::PHONES];
			int index{0};
		};
		std::queue<notification_t> _SMS_queue;
		ROBO_SIM800L::__command _command_SMS;
		bool _SMS_active{false};
		static constexpr auto SMS_MAX_RETRIES = 2;
		static constexpr auto SMS_RETRY_INTERVAL_MILLIS = 30000;
		static constexpr auto SMS_PUSH_INTERVAL_MILLIS = 1000;
		uint8_t _SMS_retries{0};
		ROBO_timer::tick_t _SMS_wait_started_millis{};
		ROBO_timer::tick_t _SMS_wait_interval_millis{};
		void process_SMS();
		void process_SMS_receive();
		void process_SMS_command(const ROBO_SIM800L::sms_message_t& SMS);
		bool SMS_authorized(const std::string& phone) const;
		std::string SMS_status();
		static std::string SMS_float(const float_optional_t value);
		std::string SMS_frequency();
		std::string SMS_climate();
	public:
		void process_raw() override;
		CONTROL_SMS(CONTROL_settings& settings, CONTROL& control, CONTROL_MQTT_processor& MQTT_processor):
			CONTROL_thread(settings),
			_control(control),
			_MQTT_processor(MQTT_processor)
		{}
};
