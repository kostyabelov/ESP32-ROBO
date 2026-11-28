#pragma once

#include "socket.h"
#include "timer.h"
#include <string_view>

class ROBO_CLI_device
{
	private:
		static constexpr auto __TAG = "ROBO_CLI_device";
	public:
		struct __special_characters
		{
			static constexpr auto space = ' ';
			static constexpr auto CR = '\r';
			static constexpr auto LF = '\n';
			static constexpr auto FF = '\f';
			static constexpr auto char_delete = '\x7f';
			static constexpr auto char_backspace = '\x8';
			static constexpr auto char_EOT = '\x3';
			static constexpr auto char_EOF = '\x4';
			static constexpr auto asterisk = '*';
			static constexpr auto tab = '\t';
		};
		struct __ESC
		{
			static constexpr auto clear_window = "\x1b[2J";
			static constexpr auto cursor_to_1x1 = "\x1b[H";
			static constexpr auto backspace = "\x1b[D\x1b[K";
		};
	private:
		static constexpr auto __device_name = "DEVICE";
		static constexpr auto __section_divider = "/";
		static constexpr auto __prompt = "> ";
		static constexpr auto __empty = "";
		static constexpr auto __space = " ";
		static constexpr auto __two_spaces = "  ";
		static constexpr auto __char_space = ' ';
		static constexpr auto __error_message = "Bad command line";
		static constexpr ROBO_timer::__type __flush_timeout_millis = 250;
		struct __allowed_characters
		{
			static constexpr auto min_character = 0x1;
			static constexpr auto letter_a = 'a';
			static constexpr auto letter_z = 'z';
			static constexpr auto letter_A = 'A';
			static constexpr auto letter_Z = 'Z';
			static constexpr auto digit_0 = '0';
			static constexpr auto digit_9 = '9';
			static constexpr auto dot = '.';
			static constexpr auto underline = '_';
			static constexpr auto minus_mark = '-';
			static constexpr auto plus_mark = '+';
			static constexpr auto colon = ':';
			static constexpr auto slash = '/';
			static constexpr auto max_character = 0x7f;
		};
		struct __character_types
		{
			static constexpr auto unknown = 0;
			static constexpr auto escape = 1;
			static constexpr auto lowercase_letter = 2;
			static constexpr auto uppercase_letter = 3;
			static constexpr auto digit = 4;
			static constexpr auto character = 5;
			static constexpr auto special = 6;
		};
		struct __escape_characters
		{
			static constexpr auto escape = 0x1B;
			static constexpr auto opening_brasket = 0x5B;
			static constexpr auto cursor_up = 0x41;
		};
		enum class __escape_states
		{
			none,
			brasket,
			character
		};
		__escape_states _escape_state{__escape_states::none};
		struct __commands
		{
			static constexpr auto IAC = 0xff;
			static constexpr auto WILL = 0xfb;
			static constexpr auto WONT = 0xfc;
			static constexpr auto DO = 0xfd;
			static constexpr auto DONT = 0xfe;
			static constexpr auto SB = 0xfa;
			static constexpr auto SE = 0xf0;
		};
		enum class __command_states
		{
			none,
			IAC,
			option,
			subnegotiation,
			subnegotiation_IAC,
			complete
		};
		struct __options
		{
			static constexpr auto ECHO = 1;
			static constexpr auto SUPPRESS_GO_AHEAD = 3;
		};
		__command_states _command_state{__command_states::none};
		uint8_t _command{};
		uint8_t _option{};
		ROBO_socket _socket{};
		std::string _device_name{__device_name};
		std::string _section_name{};
		std::string _buffer_read{};
		std::string _buffer_write{};
		bool _authorization{};
		bool _previous{};
		bool _end_of_file{};
		bool _end_of_text{};
		static constexpr std::size_t __max_line_size = 512;
		static constexpr std::size_t __max_pending_input = 4 * 1024;
		static constexpr std::size_t __max_output_batch = 8 * 1024;
		bool process_socket();
		bool append_input(char character);
		void append_output(std::string_view text);
		void prompt();
		void print_tabs(const bool is_tabs, const uint8_t quantity);
	public:
		struct __command_line
		{
			static constexpr auto __token_0 = 0;
			static constexpr auto __token_1 = 1;
			static constexpr auto __token_2 = 2;
			static constexpr auto __max_tokens = 5;
			static constexpr auto __error_quantity = -1;
			std::string _previous_line;
			std::string _line;
			std::string _tokens[__max_tokens];
			int _tokens_quantity = __error_quantity;
			void clear();
			void clear_line();
			void clear_tokens();
			int length() const;
			const std::string& line() const;
			void set_error();
			void parse();
			int previous_length() const;
			void to_previous();
			std::string token(const uint8_t token) const;
			int tokens_quantity() const;
		} _command_line;
		bool authorization() const;
		bool connected() const;
		bool end_of_file() const;
		bool end_of_text() const;
		void error();
		bool flush();
		void print(const char character);
		void print(const std::string& buffer);
		void println(const std::string& buffer = {});
		bool process();
		void quit();
		void request();
		void set_authorization(const bool authorization);
		void set_socket_fd(int socket_fd);
		void set_device_name(const std::string& device_name);
		void write_buffer();
	public:
		ROBO_CLI_device(const std::string device_name = __device_name);
		virtual ~ROBO_CLI_device()
		{}
};
