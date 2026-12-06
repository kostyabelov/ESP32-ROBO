#include "CLI_device.h"
#include "std.h"
#include "timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


void ROBO_CLI_device::s_command_line::clear()
{
	if (m_line.length())
	{
		m_previous_line = m_line;
	}
	clear_line();
	clear_tokens();
}

void ROBO_CLI_device::s_command_line::clear_line()
{
	m_line.clear();
}

int ROBO_CLI_device::s_command_line::length() const
{
	return m_line.length();
}

const std::string& ROBO_CLI_device::s_command_line::line() const
{
	return m_line;
}

int ROBO_CLI_device::s_command_line::previous_length() const
{
	return m_previous_line.length();
}

void ROBO_CLI_device::s_command_line::to_previous()
{
	m_line = m_previous_line;
}

const std::string& ROBO_CLI_device::s_command_line::token(const uint8_t token) const
{
	static const std::string empty;
	return token >= MAX_TOKENS ? empty : m_tokens[token];
}

int ROBO_CLI_device::s_command_line::tokens_quantity() const
{
	return m_tokens_quantity;
}

void ROBO_CLI_device::s_command_line::clear_tokens()
{
	set_error();
	for (auto& token: m_tokens)
	{
		token.clear();
	}
}

const std::string& ROBO_CLI_device::s_command_line::token(const uint8_t token) const
{
    static const std::string empty;
    return token >= MAX_TOKENS ? empty : m_tokens[token];
}

void ROBO_CLI_device::s_command_line::set_error()
{
	m_tokens_quantity = ERROR_QUANTITY;
}

void ROBO_CLI_device::s_command_line::parse()
{
	ROBO_std::trim(m_line);
	clear_tokens();
	std::size_t i = std::string::npos;
	do
	{
		i = m_line.find(TWO_SPACES);
		if (i != std::string::npos)
		{
			m_line.replace(i, 2, SPACE);
		}
	}
	while (i != std::string::npos);
	if (length())
	{
		int i = 0;
		std::string::size_type token_start = 0;
		while (true)
		{
			const auto space = m_line.find(CHAR_SPACE, token_start);
			if (space == token_start)
			{
				clear();
				break;
			}
			if (space == std::string::npos)
			{
				m_tokens[i] = m_line.substr(token_start);
				m_tokens_quantity = i + 1;
				break;
			}
			else
			{
				m_tokens[i] = m_line.substr(token_start, space - token_start);
				token_start = space + 1;
			}
			++i;
			if (i == MAX_TOKENS)
			{
				clear();
				break;
			}
		}
	}
	else
	{
		m_tokens_quantity = 0;
	}
}

void ROBO_CLI_device::prompt()
{
	if (m_authorization)
	{
		print("Password: ");
	}
	else
	{
		print(m_device_name.c_str());
		if (m_section_name.length())
		{
			print(SECTION_DIVIDER);
			print(m_section_name.c_str());
		}
		print(PROMPT);
	}
}

void ROBO_CLI_device::print_tabs(const bool is_tabs, const uint8_t quantity)
{
	if (is_tabs && quantity)
	{
		for (uint8_t i = 0; i < quantity; ++i)
		{
			print(SPECIAL_CHARACTERS::TAB);
		}
	}
	else
	{
		print(SPECIAL_CHARACTERS::SPACE);
	}
}

ROBO_CLI_device::ROBO_CLI_device(const std::string device_name)
{
	m_device_name = device_name;
}

bool ROBO_CLI_device::authorization() const
{
	return m_authorization;
}

bool ROBO_CLI_device::connected() const
{
	return m_socket.connected();
}

bool ROBO_CLI_device::end_of_file() const
{
	return m_end_of_file;
}

bool ROBO_CLI_device::end_of_text() const
{
	return m_end_of_text;
}

void ROBO_CLI_device::error()
{
	println(ERROR_MESSAGE);
}

bool ROBO_CLI_device::process_socket()
{
	m_socket.process();
	if (!m_socket.connected())
	{
		return false;
	}

	const std::string received = m_socket.read();
	if (received.size() > MAX_PENDING_INPUT - m_buffer_read.size())
	{
		quit();
		return false;
	}
	m_buffer_read += received;
	return true;
}

bool ROBO_CLI_device::flush()
{
	const auto started = ROBO_timer::millis();
	write_buffer();
	while (m_socket.connected() && (!m_buffer_write.empty() || !m_socket.buffer_write_empty()))
	{
		if (!process_socket())
		{
			return false;
		}

		write_buffer();
		if (m_buffer_write.empty() && m_socket.buffer_write_empty())
		{
			break;
		}
		if (ROBO_timer::exceeded(ROBO_timer::millis(), started, FLUSH_TIMEOUT_MILLIS))
		{
			quit();
			return false;
		}
		vTaskDelay(1);
	}
	return m_socket.connected();
}

bool ROBO_CLI_device::append_input(char character)
{
	if (m_command_line.m_line.size() >= MAX_LINE_SIZE)
	{
		quit();
		return false;
	}
	m_command_line.m_line += character;
	return true;
}

void ROBO_CLI_device::append_output(std::string_view text)
{
	if (!m_socket.connected())
	{
		return;
	}
	if (text.size() > MAX_OUTPUT_BATCH - m_buffer_write.size())
	{
		quit();
		return;
	}
	m_buffer_write.append(text);
}

void ROBO_CLI_device::print(const char character)
{
	append_output(std::string_view(&character, 1));
}

void ROBO_CLI_device::print(const std::string& buffer)
{
	append_output(buffer);
}

void ROBO_CLI_device::println(const std::string& buffer)
{
	append_output(buffer);
	append_output("\r\n");
}

bool ROBO_CLI_device::process()
{
	if (!m_socket.connected() || !process_socket())
	{
		return false;
	}
	bool status = false;
	std::size_t processed = 0;
	while (m_socket.connected() && processed < m_buffer_read.size())
	{
		const uint8_t character = static_cast<uint8_t>(m_buffer_read[processed++]);
		if (e_command_states::COMPLETE == m_command_state)
		{
			m_command_state = e_command_states::NONE;
		}
		switch (m_command_state)
		{
			case e_command_states::NONE:
				{
					if (COMMANDS::IAC == character)
					{
						m_command_state = e_command_states::IAC;
					}
					break;
				}
			case e_command_states::IAC:
				{
					if (COMMANDS::IAC == character)
					{
						m_command_state = e_command_states::NONE;
						break;
					}
					m_command = character;
					switch (character)
					{
						case COMMANDS::WILL:
						case COMMANDS::WONT:
						case COMMANDS::DO:
						case COMMANDS::DONT:
							{
								m_command_state = e_command_states::OPTION;
								break;
							}
						case COMMANDS::SB:
							{
								m_command_state = e_command_states::SUBNEGOTIATION;
								break;
							}
						default:
							{
								m_command_state = e_command_states::NONE;
							}
					}
					break;
				}
			case e_command_states::OPTION:
				{
					m_option = character;
					m_command_state = e_command_states::COMPLETE;
					break;
				}
			case e_command_states::SUBNEGOTIATION:
				{
					if (COMMANDS::IAC == character)
					{
						m_command_state = e_command_states::SUBNEGOTIATION_IAC;
					}
					break;
				}
			case e_command_states::SUBNEGOTIATION_IAC:
				{
					m_command_state = character == COMMANDS::SE ? e_command_states::COMPLETE : e_command_states::SUBNEGOTIATION;
					break;
				}
			case e_command_states::COMPLETE:
				{
					break;
				}
		}
		if (e_command_states::NONE == m_command_state)
		{
			if (character >= ALLOWED_CHARACTERS::MIN_CHARACTER && character <= ALLOWED_CHARACTERS::MAX_CHARACTER)
			{
				int character_type = CHARACTER_TYPES::UNKNOWN;
				switch (m_escape_state)
				{
					case e_escape_states::NONE:
						if (character == ESCAPE_CHARACTERS::ESCAPE)
						{
							character_type = CHARACTER_TYPES::ESCAPE;
							m_escape_state = e_escape_states::BRASKET;
						}
						break;
					case e_escape_states::BRASKET:
						character_type = CHARACTER_TYPES::ESCAPE;
						if (character == ESCAPE_CHARACTERS::OPENING_BRASKET)
						{
							m_escape_state = e_escape_states::CHARACTER;
						}
						else
						{
							m_escape_state = e_escape_states::NONE;
						}
						break;
					case e_escape_states::CHARACTER:
						character_type = CHARACTER_TYPES::ESCAPE;
						if (character >= 0x20 && character <= 0x3F)
						{
							break;
						}
						m_escape_state = e_escape_states::NONE;
						if (character == ESCAPE_CHARACTERS::CURSOR_UP)
						{
							if (!m_authorization && m_command_line.previous_length() && !m_previous)
							{
								for (int i = 0; i < m_command_line.length(); ++i)
								{
									print(ESC::BACKSPACE);
								}
								m_command_line.to_previous();
								print(m_command_line.line().c_str());
								m_previous = true;
							}
						}
						break;
				}
				if (character_type == CHARACTER_TYPES::UNKNOWN)
				{
					if (character >= ALLOWED_CHARACTERS::LOWERCASE_A && character <= ALLOWED_CHARACTERS::LOWERCASE_Z)
					{
						character_type = CHARACTER_TYPES::LOWERCASE_LETTER;
					}
					if (character >= ALLOWED_CHARACTERS::UPPERCASE_A && character <= ALLOWED_CHARACTERS::UPPERCASE_Z)
					{
						character_type = CHARACTER_TYPES::UPPERCASE_LETTER;
					}
					if (character >= ALLOWED_CHARACTERS::DIGIT_0 && character <= ALLOWED_CHARACTERS::DIGIT_9)
					{
						character_type = CHARACTER_TYPES::DIGIT;
					}
					switch (character)
					{
						case ALLOWED_CHARACTERS::DOT:
						case ALLOWED_CHARACTERS::UNDERLINE:
						case ALLOWED_CHARACTERS::MINUS_MARK:
						case ALLOWED_CHARACTERS::PLUS_MARK:
						case ALLOWED_CHARACTERS::COLON:
						case ALLOWED_CHARACTERS::SLASH:
							{
								character_type = CHARACTER_TYPES::CHARACTER;
								break;
							}
					}
					switch (character)
					{
						case SPECIAL_CHARACTERS::CHAR_DELETE:
						case SPECIAL_CHARACTERS::CHAR_BACKSPACE:
						case SPECIAL_CHARACTERS::CR:
						case SPECIAL_CHARACTERS::LF:
							{
								character_type = CHARACTER_TYPES::SPECIAL;
								break;
							}
						case SPECIAL_CHARACTERS::SPACE:
						case SPECIAL_CHARACTERS::FF:
						case SPECIAL_CHARACTERS::CHAR_EOT:
						case SPECIAL_CHARACTERS::CHAR_EOF:
							{
								if (!m_authorization)
								{
									character_type = CHARACTER_TYPES::SPECIAL;
								}
							}
						default:
							{
								break;
							}
					}
				}
				switch (character_type)
				{
					case CHARACTER_TYPES::UNKNOWN:
					case CHARACTER_TYPES::ESCAPE:
						{
							break;
						}
					case CHARACTER_TYPES::UPPERCASE_LETTER:
					case CHARACTER_TYPES::LOWERCASE_LETTER:
					case CHARACTER_TYPES::DIGIT:
					case CHARACTER_TYPES::CHARACTER:
						{
							if (!append_input(character))
							{
								return false;
							}
							if (m_authorization)
							{
								print(SPECIAL_CHARACTERS::ASTERISK);
							}
							else
							{
								print(char(character));
							}
							break;
						}
					case CHARACTER_TYPES::SPECIAL:
						{
							switch (character)
							{
								case ESCAPE_CHARACTERS::ESCAPE:
									{
										m_escape_state = e_escape_states::BRASKET;
										break;
									}
								case SPECIAL_CHARACTERS::SPACE:
									{
										if (m_command_line.length())
										{
											if (m_command_line.m_line.at(m_command_line.length() - 1) != SPECIAL_CHARACTERS::SPACE)
											{
												if (!append_input(character))
												{
													return false;
												}
												print(char(SPECIAL_CHARACTERS::SPACE));
											}
										}
										break;
									}
								case SPECIAL_CHARACTERS::CR:
									{
										println();
										if (!m_authorization)
										{
											m_command_line.parse();
										}
										status = true;
										break;
									}
								case SPECIAL_CHARACTERS::LF:
									{
										break;
									}
								case SPECIAL_CHARACTERS::FF:
									{
										print(ESC::CLEAR_WINDOW);
										print(ESC::CURSOR_TO_1X1);
										prompt();
										print(m_command_line.m_line.c_str());
										break;
									}
								case SPECIAL_CHARACTERS::CHAR_DELETE:
								case SPECIAL_CHARACTERS::CHAR_BACKSPACE:
									{
										if (m_command_line.length())
										{
											print(ESC::BACKSPACE);
											m_command_line.m_line.pop_back();
										}
										break;								
									}
								case SPECIAL_CHARACTERS::CHAR_EOT:
									{
										m_command_line.clear_line();
										m_end_of_text = true;
										status = true;
										break;
									}
								case SPECIAL_CHARACTERS::CHAR_EOF:
									{
										m_end_of_file = true;
										status = true;
										break;
									}
							}
							break;
						}
				}
			}
		}
		if (status)
		{
			break;
		}
	}
	if (processed && m_socket.connected())
	{
		m_buffer_read.erase(0, processed);
	}
	write_buffer();
	return status && m_socket.connected();
}

void ROBO_CLI_device::quit()
{
	m_socket.close();
	m_buffer_read.clear();
	m_buffer_write.clear();
}

void ROBO_CLI_device::request()
{
	m_command_line.clear();
	prompt();
	m_previous = false;
	m_end_of_text = false;
	m_end_of_file = false;
}

void ROBO_CLI_device::set_authorization(const bool authorization)
{
	m_authorization = authorization;
}

void ROBO_CLI_device::set_device_name(const std::string& device_name)
{
	m_device_name = device_name;
}

void ROBO_CLI_device::set_socket_fd(int socket_fd)
{
	quit();
	m_command_line = {};
	m_command_state = e_command_states::NONE;
	m_escape_state = e_escape_states::NONE;
	m_command = 0;
	m_option = 0;
	m_previous = false;
	m_end_of_text = false;
	m_end_of_file = false;
	m_socket.set_socket_fd(socket_fd);
	std::string telnet_commands;
	telnet_commands += char(COMMANDS::IAC);
	telnet_commands += char(COMMANDS::WILL);
	telnet_commands += char(OPTIONS::ECHO);
	telnet_commands += char(COMMANDS::IAC);
	telnet_commands += char(COMMANDS::WILL);
	telnet_commands += char(OPTIONS::SUPPRESS_GO_AHEAD);
	m_socket.write(telnet_commands);
}

void ROBO_CLI_device::write_buffer()
{
	if (m_socket.connected() && m_socket.buffer_write_empty() && !m_buffer_write.empty())
	{
		m_socket.write(m_buffer_write);
		m_buffer_write.clear();
	}
}
