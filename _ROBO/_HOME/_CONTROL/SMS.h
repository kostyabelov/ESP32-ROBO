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
		CONTROL& control_;
		CONTROL_MQTT_processor& MQTT_processor_;
		__states state_{__states::NORMAL};
		ROBO_timer::tick_t failure_millis_{};
		void notify(const CONTROL::__L_states L_state);
		static constexpr auto SMS_QUEUE_MAX_SIZE = 8;
		struct __notification
		{
			std::string message;
			std::string phones[CONTROL_settings::SMS::PHONES];
			int index{0};
		};
		std::queue<__notification> SMS_queue_;
		ROBO_SIM800L::__command command_SMS_;
		bool SMS_active_{false};
		static constexpr auto SMS_MAX_RETRIES = 2;
		static constexpr auto SMS_RETRY_INTERVAL_MILLIS = 30000;
		static constexpr auto SMS_PUSH_INTERVAL_MILLIS = 1000;
		uint8_t SMS_retries_{0};
		ROBO_timer::tick_t SMS_wait_started_millis_{};
		ROBO_timer::tick_t SMS_wait_interval_millis_{};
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
			control_(control),
			MQTT_processor_(MQTT_processor)
		{}
};
