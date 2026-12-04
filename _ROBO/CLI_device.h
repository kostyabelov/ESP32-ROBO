#pragma once

#include "socket.h"
#include "timer.h"
#include <string_view>

class ROBO_CLI_device
{
	private:
		static constexpr auto TAG = "ROBO_CLI_device";
	public:
		struct SPECIAL_CHARACTERS
		{
			static constexpr auto SPACE = ' ';
			static constexpr auto CR = '\r';
			static constexpr auto LF = '\n';
			static constexpr auto FF = '\f';
			static constexpr auto CHAR_DELETE = '\x7f';
			static constexpr auto CHAR_BACKSPACE = '\x8';
			static constexpr auto CHAR_EOT = '\x3';
			static constexpr auto CHAR_EOF = '\x4';
			static constexpr auto ASTERISK = '*';
			static constexpr auto TAB = '\t';
		};
		struct ESC
		{
			static constexpr auto CLEAR_WINDOW = "\x1b[2J";
			static constexpr auto CURSOR_TO_1X1 = "\x1b[H";
			static constexpr auto BACKSPACE = "\x1b[D\x1b[K";
		};
	private:
		static constexpr auto DEVICE_NAME = "DEVICE";
		static constexpr auto SECTION_DIVIDER = "/";
		static constexpr auto PROMPT = "> ";
		static constexpr auto EMPTY = "";
		static constexpr auto SPACE = " ";
		static constexpr auto TWO_SPACES = "  ";
		static constexpr auto CHAR_SPACE = ' ';
		static constexpr auto ERROR_MESSAGE = "Bad command line";
		static constexpr ROBO_timer::tick_t FLUSH_TIMEOUT_MILLIS = 250;
		struct ALLOWED_CHARACTERS
		{
			static constexpr auto MIN_CHARACTER = 0x1;
			static constexpr auto LOWERCASE_A = 'a';
			static constexpr auto LOWERCASE_Z = 'z';
			static constexpr auto UPPERCASE_A = 'A';
			static constexpr auto UPPERCASE_Z = 'Z';
			static constexpr auto DIGIT_0 = '0';
			static constexpr auto DIGIT_9 = '9';
			static constexpr auto DOT = '.';
			static constexpr auto UNDERLINE = '_';
			static constexpr auto MINUS_MARK = '-';
			static constexpr auto PLUS_MARK = '+';
			static constexpr auto COLON = ':';
			static constexpr auto SLASH = '/';
			static constexpr auto MAX_CHARACTER = 0x7f;
		};
		struct CHARACTER_TYPES
		{
			static constexpr auto UNKNOWN = 0;
			static constexpr auto ESCAPE = 1;
			static constexpr auto LOWERCASE_LETTER = 2;
			static constexpr auto UPPERCASE_LETTER = 3;
			static constexpr auto DIGIT = 4;
			static constexpr auto CHARACTER = 5;
			static constexpr auto SPECIAL = 6;
		};
		struct ESCAPE_CHARACTERS
		{
			static constexpr auto ESCAPE = 0x1B;
			static constexpr auto OPENING_BRASKET = 0x5B;
			static constexpr auto CURSOR_UP = 0x41;
		};
		enum class e_escape_states
		{
			NONE,
			BRASKET,
			CHARACTER
		};
		e_escape_states m_escape_state{e_escape_states::NONE};
		struct COMMANDS
		{
			static constexpr auto IAC = 0xff;
			static constexpr auto WILL = 0xfb;
			static constexpr auto WONT = 0xfc;
			static constexpr auto DO = 0xfd;
			static constexpr auto DONT = 0xfe;
			static constexpr auto SB = 0xfa;
			static constexpr auto SE = 0xf0;
		};
		enum class e_command_states
		{
			NONE,
			IAC,
			OPTION,
			SUBNEGOTIATION,
			SUBNEGOTIATION_IAC,
			COMPLETE
		};
		struct OPTIONS
		{
			static constexpr auto ECHO = 1;
			static constexpr auto SUPPRESS_GO_AHEAD = 3;
		};
		e_command_states m_command_state{e_command_states::NONE};
		uint8_t m_command{};
		uint8_t m_option{};
		ROBO_socket m_socket{};
		std::string m_device_name{DEVICE_NAME};
		std::string m_section_name{};
		std::string m_buffer_read{};
		std::string m_buffer_write{};
		bool m_authorization{};
		bool m_previous{};
		bool m_end_of_file{};
		bool m_end_of_text{};
		static constexpr std::size_t MAX_LINE_SIZE = 512;
		static constexpr std::size_t MAX_PENDING_INPUT = 4 * 1024;
		static constexpr std::size_t MAX_OUTPUT_BATCH = 8 * 1024;
		bool process_socket();
		bool append_input(char character);
		void append_output(std::string_view text);
		void prompt();
		void print_tabs(const bool is_tabs, const uint8_t quantity);
	public:
		struct __command_line
		{
			static constexpr auto TOKEN_0 = 0;
			static constexpr auto TOKEN_1 = 1;
			static constexpr auto TOKEN_2 = 2;
			static constexpr auto MAX_TOKENS = 5;
			static constexpr auto ERROR_QUANTITY = -1;
			std::string m_previous_line;
			std::string m_line;
			std::string m_tokens[MAX_TOKENS];
			int m_tokens_quantity = ERROR_QUANTITY;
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
		} m_command_line;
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
		ROBO_CLI_device(const std::string device_name = DEVICE_NAME);
		virtual ~ROBO_CLI_device()
		{}
};
