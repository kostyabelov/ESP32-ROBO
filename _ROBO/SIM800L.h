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
		static constexpr auto __command_AT_CMGF_1 = "AT+CMGF=1";
		struct __SMS_PDU
		{
			std::string _memory;
			int _index;
			std::string _PDU;
		};
		struct __SMS_message
		{
			std::string _memory;
			int _index;
			std::string _phone;
			std::string _text;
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
				inline __type_string_optional get_response()
				{
					if (_response_queue.empty())
					{
						return std::nullopt;
					}
					std::string response = _response_queue.front();
					_response_queue.pop();
					return response;
				}
				template<typename Predicate> __type_string_optional get_response(Predicate predicate)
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
					return _state;
				}
				inline bool busy() const
				{
					return _state == __states::QUEUED || _state == __states::EXECUTING || _state == __states::PROMPT;
				}
				void reset()
				{
					_timeout_millis = __timeout_millis;
					_start_millis = {};
					_state = {__states::NONE};
					for (; !_response_queue.empty(); _response_queue.pop());
					_SMS = false;
					_SMS_reference.reset();
				}
				void set(const std::string& command, const std::string& EOL = __EOL)
				{
					_command = command;
					_EOL = EOL;
					_text.clear();
					reset();
				}
				void set_text(const std::string& text)
				{
					_text = text;
				}
			private:
				static constexpr auto __timeout_millis = 200;
				static constexpr auto __prompt_timeout_millis = 65000;
				static constexpr auto __response_OK = "OK";
				static constexpr auto __response_PROMPT = "> ";
				static constexpr auto __response_PROMPT_length = 2;
				static constexpr auto __response_ERROR = "ERROR";
				static constexpr auto __response_CME_ERROR = "+CME ERROR:";
				static constexpr auto __response_CMS_ERROR = "+CMS ERROR:";
				std::string _command;
				std::string _EOL;
				std::string _text;
				bool _SMS{false};
				__type_int_optional _SMS_reference;
				ROBO_timer::__type _start_millis{};
				__states _state{__states::NONE};
				std::queue<std::string> _response_queue;
				ROBO_timer::__type _timeout_millis{__timeout_millis};
			public:
				__command()
				{}
				__command(const std::string& command, const std::string& EOL = __EOL):
					_command(command),
					_EOL(EOL)
				{}
		};
	private:
		static constexpr auto __TAG = "ROBO_SIM800L";
		static constexpr auto __UART_baud_rate = 115200;
		static constexpr auto __UART_buffer_size = 256;
		static constexpr auto __UART_driver_buffer_size = 1024;
		static constexpr auto __receive_buffer_max_size = 1024;
		static constexpr auto __system_update_interval_millis = 1000;
		static constexpr auto __LF = '\x0a';
		static constexpr auto __EOL = "\x0d\x0a";
		static constexpr auto __EOL_length = 2;
		static constexpr auto __SUB = "\x1a";
		static constexpr auto __ESC = "\x1b";
		static constexpr auto __space = ' ';
		static constexpr auto __double_quotes = '"';
		static constexpr auto __comma = ',';
		static constexpr auto __RSSI_max = 31;
		static constexpr const ROBO_GPIO::__level __RST_set = ROBO_GPIO::__level::LOW;
		static constexpr const ROBO_GPIO::__level __RST_unset = ROBO_GPIO::__level::HIGH;
		static constexpr auto __RST_delay = 10;
		uart_port_t _uart_port{UART_NUM_0};
		gpio_num_t _TX_gpio_num{GPIO_NUM_NC};
		gpio_num_t _RX_gpio_num{GPIO_NUM_NC};
		gpio_num_t _RST_gpio_num{GPIO_NUM_NC};
		std::string _receive_buffer;
		std::queue<std::string> _receive_queue;
		static constexpr auto __reset_delay_millis = 5000;
		static constexpr auto __SMS_ready_timeout_millis = 60000;
		static constexpr auto __SMS_prompt_timeout_millis = 5000;
		static constexpr auto __SMS_recovery_timeout_millis = 10000;
		static constexpr auto __SMS_recovery_probe_timeout_millis = 2000;
		static constexpr auto __SMS_CNMI_timeout_millis = 2000;
		ROBO_timer::__type _delay_millis{};
		static constexpr auto __command_AT = "AT";
		static constexpr auto __command_ATE0 = "ATE0";
		static constexpr auto __command_AT_GSN = "AT+GSN";
		static constexpr auto __command_AT_COPS_ = "AT+COPS?";
		static constexpr auto __command_AT_CSQ = "AT+CSQ";
		static constexpr auto __command_AT_CNMI = "AT+CNMI=2,1,0,0,0";
		static constexpr std::string __command_AT_CMGS_ = "AT+CMGS=";
		static constexpr std::string __command_AT_CPMS_ = "AT+CPMS=";
		static constexpr std::string __command_AT_CMGR_ = "AT+CMGR=";
		static constexpr std::string __command_AT_CMGD_ = "AT+CMGD=";
		static constexpr auto __command_AT_CMGF_0 = "AT+CMGF=0";
		static constexpr auto __command_AT_CMGF_ = "AT+CMGF?";
		static constexpr auto __USM_SMS_Ready = "SMS Ready";
		static constexpr auto __USM_CMTI = "+CMTI:";
		__command* _command_executing{};
		__command _command_AT_GSN;
		__command _command_AT_COPS_;
		__command _command_AT_CSQ;
		__command _command;
		std::queue<__command*> _commands_queue;
		static constexpr auto __SMS_locations_max_size = 16;
		struct __SMS_location
		{
			std::string _memory;
			int _index;
			bool _scan{false};
		};
		std::deque<__SMS_location> _SMS_locations;
		void process_CMTI(const std::string& response);
		static constexpr auto __SMS_scan_memories_count = 2;
		static constexpr const char* __SMS_scan_memories[] = { "SM", "ME" };
		static constexpr auto __SMS_scan_max_slots = 1024;
		bool _SMS_scan_requested{true};
		int _SMS_scan_memory{__SMS_scan_memories_count};
		int _SMS_scan_index{0};
		int _SMS_scan_total{0};
		void process_SMS_scan();
		__type_int_optional read_SMS_scan_capacity();
		static constexpr auto __SMS_read_timeout_millis = 10000;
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
		__SMS_read_states _SMS_read_state{__SMS_read_states::AT_CPMS};
		__command _command_SMS_read;
		__type_string_optional _SMS_PDU;
		enum class __SMS_PDU_states
		{
			READY,
			DELIVERED,
			DELETE_PENDING,
			DELETE_FAILED
		};
		__SMS_PDU_states _SMS_PDU_state{__SMS_PDU_states::READY};
		void finish_SMS_delete(const bool success);
		void execute_SMS_read_command(const __SMS_read_states state, const std::string& command);
		void process_SMS_read();
		__type_string_optional read_SMS_PDU();
		void execute_command(__command& command);
		void execute_command(__command* command);
		void begin_SMS_recovery();
		void process_SMS_recovery();
		void fail_SMS_recovery();
		bool _SMS_recovery_CMGF{false};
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
		__states _state{__states::RESET_DELAY};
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
		__initialization_states _initialization_state{__initialization_states::NONE};
		bool _SMS_Ready{false};
		std::string _GSN;
		std::string _COPS;
		std::string _operator;
		std::string _CSQ;
		__type_int_optional _RSSI;
		__type_int_optional _RSSI_dBm;
	public:
		void reset();
		inline bool connected() const
		{
			return _RSSI.has_value() && *_RSSI != 0;
		}
		inline const std::string& get_IMEI() const
		{
			return _GSN;
		}
		inline const std::string& get_operator() const
		{
			return _operator;
		}
		inline __type_int_optional get_RSSI() const
		{
			return _RSSI;
		}
		inline __type_int_optional get_RSSI_dBm() const
		{
			return _RSSI_dBm;
		}
		void push_command(__command& command)
		{
			push_command(&command);
		}
		void push_command(__command* command)
		{
			if (nullptr == command || command->busy() || _state != __states::IDLE)
			{
				return;
			}
			command->_state = __command::__states::QUEUED;
			_commands_queue.push(command);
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
			_uart_port(uart_port),
			_TX_gpio_num(TX_gpio_num),
			_RX_gpio_num(RX_gpio_num),
			_RST_gpio_num(RST_gpio_num)
		{}
};
