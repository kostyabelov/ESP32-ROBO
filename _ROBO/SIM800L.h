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
			std::string m_memory;
			int m_index;
			std::string m_PDU;
		};
		struct __SMS_message
		{
			std::string m_memory;
			int m_index;
			std::string m_phone;
			std::string m_text;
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
					if (m_response_queue.empty())
					{
						return std::nullopt;
					}
					std::string response = m_response_queue.front();
					m_response_queue.pop();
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
					return m_state;
				}
				inline bool busy() const
				{
					return m_state == __states::QUEUED || m_state == __states::EXECUTING || m_state == __states::PROMPT;
				}
				void reset()
				{
					m_timeout_millis = TIMEOUT_MILLIS;
					m_start_millis = {};
					m_state = {__states::NONE};
					for (; !m_response_queue.empty(); m_response_queue.pop());
					m_SMS = false;
					m_SMS_reference.reset();
				}
				void set(const std::string& command, const std::string& eol = EOL)
				{
					m_command = command;
					m_EOL = eol;
					m_text.clear();
					reset();
				}
				void set_text(const std::string& text)
				{
					m_text = text;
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
				std::string m_command;
				std::string m_EOL;
				std::string m_text;
				bool m_SMS{false};
				int_optional_t m_SMS_reference;
				ROBO_timer::tick_t m_start_millis{};
				__states m_state{__states::NONE};
				std::queue<std::string> m_response_queue;
				ROBO_timer::tick_t m_timeout_millis{TIMEOUT_MILLIS};
			public:
				__command()
				{}
				__command(const std::string& command, const std::string& eol = EOL):
					m_command(command),
					m_EOL(eol)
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
		uart_port_t m_uart_port{UART_NUM_0};
		gpio_num_t m_TX_gpio_num{GPIO_NUM_NC};
		gpio_num_t m_RX_gpio_num{GPIO_NUM_NC};
		gpio_num_t m_RST_gpio_num{GPIO_NUM_NC};
		std::string m_receive_buffer;
		std::queue<std::string> m_receive_queue;
		static constexpr auto RESET_DELAY_MILLIS = 5000;
		static constexpr auto SMS_READY_TIMEOUT_MILLIS = 60000;
		static constexpr auto SMS_PROMPT_TIMEOUT_MILLIS = 5000;
		static constexpr auto SMS_RECOVERY_TIMEOUT_MILLIS = 10000;
		static constexpr auto SMS_RECOVERY_PROBE_TIMEOUT_MILLIS = 2000;
		static constexpr auto SMS_CNMI_TIMEOUT_MILLIS = 2000;
		ROBO_timer::tick_t m_delay_millis{};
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
		__command* m_command_executing{};
		__command m_command_AT_GSN;
		__command m_command_AT_COPS;
		__command m_command_AT_CSQ;
		__command m_command;
		std::queue<__command*> m_commands_queue;
		static constexpr auto SMS_LOCATIONS_MAX_SIZE = 16;
		struct __SMS_location
		{
			std::string m_memory;
			int m_index;
			bool m_scan{false};
		};
		std::deque<__SMS_location> m_SMS_locations;
		void process_CMTI(const std::string& response);
		static constexpr auto SMS_SCAN_MEMORIES_COUNT = 2;
		static constexpr const char* SMS_SCAN_MEMORIES[] = { "SM", "ME" };
		static constexpr auto SMS_SCAN_MAX_SLOTS = 1024;
		bool m_SMS_scan_requested{true};
		int m_SMS_scan_memory{SMS_SCAN_MEMORIES_COUNT};
		int m_SMS_scan_index{0};
		int m_SMS_scan_total{0};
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
		__SMS_read_states m_SMS_read_state{__SMS_read_states::AT_CPMS};
		__command m_command_SMS_read;
		string_optional_t m_SMS_PDU;
		enum class __SMS_PDU_states
		{
			READY,
			DELIVERED,
			DELETE_PENDING,
			DELETE_FAILED
		};
		__SMS_PDU_states m_SMS_PDU_state{__SMS_PDU_states::READY};
		void finish_SMS_delete(const bool success);
		void execute_SMS_read_command(const __SMS_read_states state, const std::string& command);
		void process_SMS_read();
		string_optional_t read_SMS_PDU();
		void execute_command(__command& command);
		void execute_command(__command* command);
		void begin_SMS_recovery();
		void process_SMS_recovery();
		void fail_SMS_recovery();
		bool m_SMS_recovery_CMGF{false};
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
		__states m_state{__states::RESET_DELAY};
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
		__initialization_states m_initialization_state{__initialization_states::NONE};
		bool m_SMS_Ready{false};
		std::string m_GSN;
		std::string m_COPS;
		std::string m_operator;
		std::string m_CSQ;
		int_optional_t m_RSSI;
		int_optional_t m_RSSI_dBm;
	public:
		void reset();
		inline bool connected() const
		{
			return m_RSSI.has_value() && *m_RSSI != 0;
		}
		inline const std::string& get_IMEI() const
		{
			return m_GSN;
		}
		inline const std::string& get_operator() const
		{
			return m_operator;
		}
		inline int_optional_t get_RSSI() const
		{
			return m_RSSI;
		}
		inline int_optional_t get_RSSI_dBm() const
		{
			return m_RSSI_dBm;
		}
		void push_command(__command& command)
		{
			push_command(&command);
		}
		void push_command(__command* command)
		{
			if (nullptr == command || command->busy() || m_state != __states::IDLE)
			{
				return;
			}
			command->m_state = __command::__states::QUEUED;
			m_commands_queue.push(command);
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
			m_uart_port(uart_port),
			m_TX_gpio_num(TX_gpio_num),
			m_RX_gpio_num(RX_gpio_num),
			m_RST_gpio_num(RST_gpio_num)
		{}
};
