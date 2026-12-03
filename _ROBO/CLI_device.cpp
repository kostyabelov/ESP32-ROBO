#include "CLI_device.h"
#include "std.h"
#include "timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


// CLI::_command_line
void ROBO_CLI_device::command_line_t::clear()
{
	if (_line.length())
	{
		_previous_line = _line;
	}
	clear_line();
	clear_tokens();
}

void ROBO_CLI_device::command_line_t::clear_line()
{
	_line.clear();
}

int ROBO_CLI_device::command_line_t::length() const
{
	return _line.length();
}

const std::string& ROBO_CLI_device::command_line_t::line() const
{
	return _line;
}

int ROBO_CLI_device::command_line_t::previous_length() const
{
	return _previous_line.length();
}

void ROBO_CLI_device::command_line_t::to_previous()
{
	_line = _previous_line;
}

std::string ROBO_CLI_device::command_line_t::token(const uint8_t token) const
{
	return token >= MAX_TOKENS ? std::string() : _tokens[token];
}

int ROBO_CLI_device::command_line_t::tokens_quantity() const
{
	return _tokens_quantity;
}

void ROBO_CLI_device::command_line_t::clear_tokens()
{
	set_error();
	for (int i = 0; i < MAX_TOKENS; ++i)
	{
		_tokens[i].clear();
	}
}

void ROBO_CLI_device::command_line_t::set_error()
{
	_tokens_quantity = ERROR_QUANTITY;
}

void ROBO_CLI_device::command_line_t::parse()
{
	ROBO_std::trim(_line);
	clear_tokens();
	std::size_t i = std::string::npos;
	do
	{
		i = _line.find(TWO_SPACES);
		if (i != std::string::npos)
		{
			_line.replace(i, 2, SPACE);
		}
	}
	while (i != std::string::npos);
	if (length())
	{
		int i = 0;
		std::string::size_type token_start = 0;
		while (true)
		{
			const auto space = _line.find(CHAR_SPACE, token_start);
			if (space == token_start)
			{
				clear();
				break;
			}
			if (space == std::string::npos)
			{
				_tokens[i] = _line.substr(token_start);
				_tokens_quantity = i + 1;
				break;
			}
			else
			{
				_tokens[i] = _line.substr(token_start, space - token_start);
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
		_tokens_quantity = 0;
	}
}

// CLI
void ROBO_CLI_device::prompt()
{
	if (_authorization)
	{
		print("Password: ");
	}
	else
	{
		print(_device_name.c_str());
		if (_section_name.length())
		{
			print(SECTION_DIVIDER);
			print(_section_name.c_str());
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
			print(special_characters_t::TAB);
		}
	}
	else
	{
		print(special_characters_t::SPACE);
	}
}

ROBO_CLI_device::ROBO_CLI_device(const std::string device_name)
{
	_device_name = device_name;
}

bool ROBO_CLI_device::authorization() const
{
	return _authorization;
}

bool ROBO_CLI_device::connected() const
{
	return _socket.connected();
}

bool ROBO_CLI_device::end_of_file() const
{
	return _end_of_file;
}

bool ROBO_CLI_device::end_of_text() const
{
	return _end_of_text;
}

void ROBO_CLI_device::error()
{
	println(ERROR_MESSAGE);
}

bool ROBO_CLI_device::process_socket()
{
	_socket.process();
	if (!_socket.connected())
	{
		return false;
	}

	const std::string received = _socket.read();
	if (received.size() > MAX_PENDING_INPUT - _buffer_read.size())
	{
		quit();
		return false;
	}
	_buffer_read += received;
	return true;
}

bool ROBO_CLI_device::flush()
{
	const auto started = ROBO_timer::millis();
	write_buffer();
	while (_socket.connected() && (!_buffer_write.empty() || !_socket.buffer_write_empty()))
	{
		if (!process_socket())
		{
			return false;
		}

		write_buffer();
		if (_buffer_write.empty() && _socket.buffer_write_empty())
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
	return _socket.connected();
}

bool ROBO_CLI_device::append_input(char character)
{
	if (_command_line._line.size() >= MAX_LINE_SIZE)
	{
		quit();
		return false;
	}
	_command_line._line += character;
	return true;
}

void ROBO_CLI_device::append_output(std::string_view text)
{
	if (!_socket.connected())
	{
		return;
	}
	if (text.size() > MAX_OUTPUT_BATCH - _buffer_write.size())
	{
		quit();
		return;
	}
	_buffer_write.append(text);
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
	if (!_socket.connected() || !process_socket())
	{
		return false;
	}
	bool status = false;
	std::size_t processed = 0;
	while (_socket.connected() && processed < _buffer_read.size())
	{
		const uint8_t character = static_cast<uint8_t>(_buffer_read[processed++]);
		if (__command_states::COMPLETE == _command_state)
		{
			_command_state = __command_states::NONE;
		}
		switch (_command_state)
		{
			case __command_states::NONE:
				{
					if (commands_t::IAC == character)
					{
						_command_state = __command_states::IAC;
					}
					break;
				}
			case __command_states::IAC:
				{
					if (commands_t::IAC == character)
					{
						_command_state = __command_states::NONE;
						break;
					}
					_command = character;
					switch (character)
					{
						case commands_t::WILL:
						case commands_t::WONT:
						case commands_t::DO:
						case commands_t::DONT:
							{
								_command_state = __command_states::OPTION;
								break;
							}
						case commands_t::SB:
							{
								_command_state = __command_states::SUBNEGOTIATION;
								break;
							}
						default:
							{
								_command_state = __command_states::NONE;
							}
					}
					break;
				}
			case __command_states::OPTION:
				{
					_option = character;
					_command_state = __command_states::COMPLETE;
					break;
				}
			case __command_states::SUBNEGOTIATION:
				{
					if (commands_t::IAC == character)
					{
						_command_state = __command_states::SUBNEGOTIATION_IAC;
					}
					break;
				}
			case __command_states::SUBNEGOTIATION_IAC:
				{
					_command_state = character == commands_t::SE ? __command_states::COMPLETE : __command_states::SUBNEGOTIATION;
					break;
				}
			case __command_states::COMPLETE:
				{
					break;
				}
		}
		if (__command_states::NONE == _command_state)
		{
			if (character >= allowed_characters_t::MIN_CHARACTER && character <= allowed_characters_t::MAX_CHARACTER)
			{
				int character_type = character_types_t::UNKNOWN;
				switch (_escape_state)
				{
					case __escape_states::NONE:
						if (character == escape_characters_t::ESCAPE)
						{
							character_type = character_types_t::ESCAPE;
							_escape_state = __escape_states::BRASKET;
						}
						break;
					case __escape_states::BRASKET:
						character_type = character_types_t::ESCAPE;
						if (character == escape_characters_t::OPENING_BRASKET)
						{
							_escape_state = __escape_states::CHARACTER;
						}
						else
						{
							_escape_state = __escape_states::NONE;
						}
						break;
					case __escape_states::CHARACTER:
						character_type = character_types_t::ESCAPE;
						if (character >= 0x20 && character <= 0x3F)
						{
							break;
						}
						_escape_state = __escape_states::NONE;
						if (character == escape_characters_t::CURSOR_UP)
						{
							if (!_authorization && _command_line.previous_length() && !_previous)
							{
								for (int i = 0; i < _command_line.length(); ++i)
								{
									print(esc_t::BACKSPACE);
								}
								_command_line.to_previous();
								print(_command_line.line().c_str());
								_previous = true;
							}
						}
						break;
				}
				if (character_type == character_types_t::UNKNOWN)
				{
					if (character >= allowed_characters_t::LOWERCASE_A && character <= allowed_characters_t::LOWERCASE_Z)
					{
						character_type = character_types_t::LOWERCASE_LETTER;
					}
					if (character >= allowed_characters_t::UPPERCASE_A && character <= allowed_characters_t::UPPERCASE_Z)
					{
						character_type = character_types_t::UPPERCASE_LETTER;
					}
					if (character >= allowed_characters_t::DIGIT_0 && character <= allowed_characters_t::DIGIT_9)
					{
						character_type = character_types_t::DIGIT;
					}
					switch (character)
					{
						case allowed_characters_t::DOT:
						case allowed_characters_t::UNDERLINE:
						case allowed_characters_t::MINUS_MARK:
						case allowed_characters_t::PLUS_MARK:
						case allowed_characters_t::COLON:
						case allowed_characters_t::SLASH:
							{
								character_type = character_types_t::CHARACTER;
								break;
							}
					}
					switch (character)
					{
						case special_characters_t::CHAR_DELETE:
						case special_characters_t::CHAR_BACKSPACE:
						case special_characters_t::CR:
						case special_characters_t::LF:
							{
								character_type = character_types_t::SPECIAL;
								break;
							}
						case special_characters_t::SPACE:
						case special_characters_t::FF:
						case special_characters_t::CHAR_EOT:
						case special_characters_t::CHAR_EOF:
							{
								if (!_authorization)
								{
									character_type = character_types_t::SPECIAL;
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
					case character_types_t::UNKNOWN:
					case character_types_t::ESCAPE:
						{
							break;
						}
					case character_types_t::UPPERCASE_LETTER:
					case character_types_t::LOWERCASE_LETTER:
					case character_types_t::DIGIT:
					case character_types_t::CHARACTER:
						{
							if (!append_input(character))
							{
								return false;
							}
							if (_authorization)
							{
								print(special_characters_t::ASTERISK);
							}
							else
							{
								print(char(character));
							}
							break;
						}
					case character_types_t::SPECIAL:
						{
							switch (character)
							{
								case escape_characters_t::ESCAPE:
									{
										_escape_state = __escape_states::BRASKET;
										break;
									}
								case special_characters_t::SPACE:
									{
										if (_command_line.length())
										{
											if (_command_line._line.at(_command_line.length() - 1) != special_characters_t::SPACE)
											{
												if (!append_input(character))
												{
													return false;
												}
												print(char(special_characters_t::SPACE));
											}
										}
										break;
									}
								case special_characters_t::CR:
									{
										println();
										if (!_authorization)
										{
											_command_line.parse();
										}
										status = true;
										break;
									}
								case special_characters_t::LF:
									{
										break;
									}
								case special_characters_t::FF:
									{
										print(esc_t::CLEAR_WINDOW);
										print(esc_t::CURSOR_TO_1X1);
										prompt();
										print(_command_line._line.c_str());
										break;
									}
								case special_characters_t::CHAR_DELETE:
								case special_characters_t::CHAR_BACKSPACE:
									{
										if (_command_line.length())
										{
											print(esc_t::BACKSPACE);
											_command_line._line.pop_back();
										}
										break;								
									}
								case special_characters_t::CHAR_EOT:
									{
										_command_line.clear_line();
										_end_of_text = true;
										status = true;
										break;
									}
								case special_characters_t::CHAR_EOF:
									{
										_end_of_file = true;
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
	if (processed && _socket.connected())
	{
		_buffer_read.erase(0, processed);
	}
	write_buffer();
	return status && _socket.connected();
}

void ROBO_CLI_device::quit()
{
	_socket.close();
	_buffer_read.clear();
	_buffer_write.clear();
}

void ROBO_CLI_device::request()
{
	_command_line.clear();
	prompt();
	_previous = false;
	_end_of_text = false;
	_end_of_file = false;
}

void ROBO_CLI_device::set_authorization(const bool authorization)
{
	_authorization = authorization;
}

void ROBO_CLI_device::set_device_name(const std::string& device_name)
{
	_device_name = device_name;
}

void ROBO_CLI_device::set_socket_fd(int socket_fd)
{
	quit();
	_command_line = {};
	_command_state = __command_states::NONE;
	_escape_state = __escape_states::NONE;
	_command = 0;
	_option = 0;
	_previous = false;
	_end_of_text = false;
	_end_of_file = false;
	_socket.set_socket_fd(socket_fd);
	std::string telnet_commands;
	telnet_commands += char(commands_t::IAC);
	telnet_commands += char(commands_t::WILL);
	telnet_commands += char(options_t::ECHO);
	telnet_commands += char(commands_t::IAC);
	telnet_commands += char(commands_t::WILL);
	telnet_commands += char(options_t::SUPPRESS_GO_AHEAD);
	_socket.write(telnet_commands);
}

void ROBO_CLI_device::write_buffer()
{
	if (_socket.connected() && _socket.buffer_write_empty() && !_buffer_write.empty())
	{
		_socket.write(_buffer_write);
		_buffer_write.clear();
	}
}
