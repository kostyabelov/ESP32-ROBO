#pragma once

#include <queue>
#include <deque>
#include "std.h"
#include "GPIO.h"
#include "UART.h"
#include "thread.h"

class ROBO_SIM800L: public ROBO_thread
{
	public:
		static constexpr auto COMMAND_AT_CMGF_1 = "AT+CMGF=1";
		struct __SMS_PDU
		{
			std::string memory_;
			int index_;
			std::string PDU_;
		};
		struct __SMS_message
		{
			std::string memory_;
			int index_;
			std::string phone_;
			std::string text_;
		};
		class __command
		{
			friend ROBO_SIM800L;
			public:
				enum class __states
				{
					NONE,
					QUEUED,
					EXECUTING,
					OK,
					PROMPT,
					ERROR,
					TIMEOUT
				};
				inline string_optional_t get_response()
				{
					if (response_queue_.empty())
					{
						return std::nullopt;
					}
					std::string response = response_queue_.front();
					response_queue_.pop();
					return response;
				}
				template<typename Predicate> string_optional_t get_response(Predicate predicate)
				{
					while (auto response = get_response())
					{
						if (predicate(*response))
						{
							return response;
						}
					}
					return std::nullopt;
				}
				inline __states get_state() const
				{
					return state_;
				}
				inline bool busy() const
				{
					return state_ == __states::QUEUED || state_ == __states::EXECUTING || state_ == __states::PROMPT;
				}
				void reset()
				{
					timeout_millis_ = TIMEOUT_MILLIS;
					start_millis_ = {};
					state_ = {__states::NONE};
					for (; !response_queue_.empty(); response_queue_.pop());
					SMS_ = false;
					SMS_reference_.reset();
				}
				void set(const std::string& command, const std::string& eol = EOL)
				{
					command_ = command;
					EOL_ = eol;
					text_.clear();
					reset();
				}
				void set_text(const std::string& text)
				{
					text_ = text;
				}
			private:
				static constexpr auto TIMEOUT_MILLIS = 200;
				static constexpr auto PROMPT_TIMEOUT_MILLIS = 65000;
				static constexpr auto RESPONSE_OK = "OK";
				static constexpr auto RESPONSE_PROMPT = "> ";
				static constexpr auto RESPONSE_PROMPT_LENGTH = 2;
				static constexpr auto RESPONSE_ERROR = "ERROR";
				static constexpr auto RESPONSE_CME_ERROR = "+CME ERROR:";
				static constexpr auto RESPONSE_CMS_ERROR = "+CMS ERROR:";
				std::string command_;
				std::string EOL_;
				std::string text_;
				bool SMS_{false};
				int_optional_t SMS_reference_;
				ROBO_timer::tick_t start_millis_{};
				__states state_{__states::NONE};
				std::queue<std::string> response_queue_;
				ROBO_timer::tick_t timeout_millis_{TIMEOUT_MILLIS};
			public:
				__command()
				{}
				__command(const std::string& command, const std::string& eol = EOL):
					command_(command),
					EOL_(eol)
				{}
		};
	private:
		static constexpr auto TAG = "ROBO_SIM800L";
		static constexpr auto UART_BAUD_RATE = 115200;
		static constexpr auto UART_BUFFER_SIZE = 256;
		static constexpr auto UART_DRIVER_BUFFER_SIZE = 1024;
		static constexpr auto RECEIVE_BUFFER_MAX_SIZE = 1024;
		static constexpr auto SYSTEM_UPDATE_INTERVAL_MILLIS = 1000;
		static constexpr auto LF = '\x0a';
		static constexpr auto EOL = "\x0d\x0a";
		static constexpr auto EOL_LENGTH = 2;
		static constexpr auto SUB = "\x1a";
		static constexpr auto ESC = "\x1b";
		static constexpr auto SPACE = ' ';
		static constexpr auto DOUBLE_QUOTES = '"';
		static constexpr auto COMMA = ',';
		static constexpr auto RSSI_MAX = 31;
		static constexpr const ROBO_GPIO::__level RST_SET = ROBO_GPIO::__level::LOW;
		static constexpr const ROBO_GPIO::__level RST_UNSET = ROBO_GPIO::__level::HIGH;
		static constexpr auto RST_DELAY = 10;
		uart_port_t uart_port_{UART_NUM_0};
		gpio_num_t TX_gpio_num_{GPIO_NUM_NC};
		gpio_num_t RX_gpio_num_{GPIO_NUM_NC};
		gpio_num_t RST_gpio_num_{GPIO_NUM_NC};
		std::string receive_buffer_;
		std::queue<std::string> receive_queue_;
		static constexpr auto RESET_DELAY_MILLIS = 5000;
		static constexpr auto SMS_READY_TIMEOUT_MILLIS = 60000;
		static constexpr auto SMS_PROMPT_TIMEOUT_MILLIS = 5000;
		static constexpr auto SMS_RECOVERY_TIMEOUT_MILLIS = 10000;
		static constexpr auto SMS_RECOVERY_PROBE_TIMEOUT_MILLIS = 2000;
		static constexpr auto SMS_CNMI_TIMEOUT_MILLIS = 2000;
		ROBO_timer::tick_t delay_millis_{};
		static constexpr auto COMMAND_AT = "AT";
		static constexpr auto COMMAND_ATE0 = "ATE0";
		static constexpr auto COMMAND_AT_GSN = "AT+GSN";
		static constexpr auto COMMAND_AT_COPS_QUERY = "AT+COPS?";
		static constexpr auto COMMAND_AT_CSQ = "AT+CSQ";
		static constexpr auto COMMAND_AT_CNMI = "AT+CNMI=2,1,0,0,0";
		static constexpr std::string COMMAND_AT_CMGS_PREFIX = "AT+CMGS=";
		static constexpr std::string COMMAND_AT_CPMS_PREFIX = "AT+CPMS=";
		static constexpr std::string COMMAND_AT_CMGR_PREFIX = "AT+CMGR=";
		static constexpr std::string COMMAND_AT_CMGD_PREFIX = "AT+CMGD=";
		static constexpr auto COMMAND_AT_CMGF_0 = "AT+CMGF=0";
		static constexpr auto COMMAND_AT_CMGF_QUERY = "AT+CMGF?";
		static constexpr auto USM_SMS_READY = "SMS Ready";
		static constexpr auto USM_CMTI = "+CMTI:";
		__command* command_executing_{};
		__command command_AT_GSN_;
		__command command_AT_COPS_;
		__command command_AT_CSQ_;
		__command command_;
		std::queue<__command*> commands_queue_;
		static constexpr auto SMS_LOCATIONS_MAX_SIZE = 16;
		struct __SMS_location
		{
			std::string memory_;
			int index_;
			bool scan_{false};
		};
		std::deque<__SMS_location> SMS_locations_;
		void process_CMTI(const std::string& response);
		static constexpr auto SMS_SCAN_MEMORIES_COUNT = 2;
		static constexpr const char* SMS_SCAN_MEMORIES[] = { "SM", "ME" };
		static constexpr auto SMS_SCAN_MAX_SLOTS = 1024;
		bool SMS_scan_requested_{true};
		int SMS_scan_memory_{SMS_SCAN_MEMORIES_COUNT};
		int SMS_scan_index_{0};
		int SMS_scan_total_{0};
		void process_SMS_scan();
		int_optional_t read_SMS_scan_capacity();
		static constexpr auto SMS_READ_TIMEOUT_MILLIS = 10000;
		enum class __SMS_read_states
		{
			AT_CPMS,
			AT_CMGF_0,
			VERIFY_PDU,
			AT_CMGR,
			AT_CMGF_1,
			VERIFY_TEXT,
			AT_DELETE_CPMS,
			AT_CMGD,
			AT_SCAN_CPMS
		};
		__SMS_read_states SMS_read_state_{__SMS_read_states::AT_CPMS};
		__command command_SMS_read_;
		string_optional_t SMS_PDU_;
		enum class __SMS_PDU_states
		{
			READY,
			DELIVERED,
			DELETE_PENDING,
			DELETE_FAILED
		};
		__SMS_PDU_states SMS_PDU_state_{__SMS_PDU_states::READY};
		void finish_SMS_delete(const bool success);
		void execute_SMS_read_command(const __SMS_read_states state, const std::string& command);
		void process_SMS_read();
		string_optional_t read_SMS_PDU();
		void execute_command(__command& command);
		void execute_command(__command* command);
		void begin_SMS_recovery();
		void process_SMS_recovery();
		void fail_SMS_recovery();
		bool SMS_recovery_CMGF_{false};
		enum class __states
		{
			RESET_DELAY,
			INITIALIZATION,
			INITIALIZATION_FAILED,
			IDLE,
			SMS_READ,
			SMS_RECOVERY,
			SMS_RECOVERY_PROBE,
			SMS_RECOVERY_FAILED
		};
		__states state_{__states::RESET_DELAY};
		enum class __initialization_states
		{
			NONE,
			AT,
			ATE0,
			WAITING_SMS_READY,
			AT_CMGF_1,
			AT_CNMI,
			SUCCESS,
			FAILED
		};
		__initialization_states initialization_state_{__initialization_states::NONE};
		bool SMS_Ready_{false};
		std::string GSN_;
		std::string COPS_;
		std::string operator_;
		std::string CSQ_;
		int_optional_t RSSI_;
		int_optional_t RSSI_dBm_;
	public:
		void reset();
		inline bool connected() const
		{
			return RSSI_.has_value() && *RSSI_ != 0;
		}
		inline const std::string& get_IMEI() const
		{
			return GSN_;
		}
		inline const std::string& get_operator() const
		{
			return operator_;
		}
		inline int_optional_t get_RSSI() const
		{
			return RSSI_;
		}
		inline int_optional_t get_RSSI_dBm() const
		{
			return RSSI_dBm_;
		}
		void push_command(__command& command)
		{
			push_command(&command);
		}
		void push_command(__command* command)
		{
			if (nullptr == command || command->busy() || state_ != __states::IDLE)
			{
				return;
			}
			command->state_ = __command::__states::QUEUED;
			commands_queue_.push(command);
		}
		bool push_SMS(__command& command, const std::string& phone, const std::string& message);
		std::optional<__SMS_PDU> get_SMS_PDU();
		bool acknowledge_SMS_PDU();
		static std::optional<__SMS_message> decode_SMS_PDU(const __SMS_PDU& PDU);
		esp_err_t initialize() override;
		void process_event() override;
		void process_raw() override;
		ROBO_SIM800L(ROBO_settings& settings, const uart_port_t uart_port, const gpio_num_t TX_gpio_num, const gpio_num_t RX_gpio_num, const gpio_num_t RST_gpio_num = {GPIO_NUM_NC}):
			ROBO_thread(settings),
			uart_port_(uart_port),
			TX_gpio_num_(TX_gpio_num),
			RX_gpio_num_(RX_gpio_num),
			RST_gpio_num_(RST_gpio_num)
		{}
};
