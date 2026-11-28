#include "CLI_device.h"
#include "std.h"
#include "timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


// CLI::_command_line
void ROBO_CLI_device::__command_line::clear()
{
	if (_line.length())
	{
		_previous_line = _line;
	}
	clear_line();
	clear_tokens();
}

void ROBO_CLI_device::__command_line::clear_line()
{
	_line.clear();
}

int ROBO_CLI_device::__command_line::length() const
{
	return _line.length();
}

const std::string& ROBO_CLI_device::__command_line::line() const
{
	return _line;
}

int ROBO_CLI_device::__command_line::previous_length() const
{
	return _previous_line.length();
}

void ROBO_CLI_device::__command_line::to_previous()
{
	_line = _previous_line;
}

std::string ROBO_CLI_device::__command_line::token(const uint8_t token) const
{
	return token >= __max_tokens ? std::string() : _tokens[token];
}

int ROBO_CLI_device::__command_line::tokens_quantity() const
{
	return _tokens_quantity;
}

void ROBO_CLI_device::__command_line::clear_tokens()
{
	set_error();
	for (int i = 0; i < __max_tokens; ++i)
	{
		_tokens[i].clear();
	}
}

void ROBO_CLI_device::__command_line::set_error()
{
	_tokens_quantity = __error_quantity;
}

void ROBO_CLI_device::__command_line::parse()
{
	ROBO_std::trim(_line);
	clear_tokens();
	std::size_t i = std::string::npos;
	do
	{
		i = _line.find(__two_spaces);
		if (i != std::string::npos)
		{
			_line.replace(i, 2, __space);
		}
	}
	while (i != std::string::npos);
	if (length())
	{
		int i = 0;
		std::string::size_type token_start = 0;
		while (true)
		{
			const auto space = _line.find(__char_space, token_start);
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
			if (i == __max_tokens)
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
			print(__section_divider);
			print(_section_name.c_str());
		}
		print(__prompt);
	}
}

void ROBO_CLI_device::print_tabs(const bool is_tabs, const uint8_t quantity)
{
	if (is_tabs && quantity)
	{
		for (uint8_t i = 0; i < quantity; ++i)
		{
			print(__special_characters::tab);
		}
	}
	else
	{
		print(__special_characters::space);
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
	println(__error_message);
}

bool ROBO_CLI_device::process_socket()
{
	_socket.process();
	if (!_socket.connected())
	{
		return false;
	}

	const std::string received = _socket.read();
	if (received.size() > __max_pending_input - _buffer_read.size())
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
		if (ROBO_timer::exceeded(ROBO_timer::millis(), started, __flush_timeout_millis))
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
	if (_command_line._line.size() >= __max_line_size)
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
	if (text.size() > __max_output_batch - _buffer_write.size())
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
		if (__command_states::complete == _command_state)
		{
			_command_state = __command_states::none;
		}
		switch (_command_state)
		{
			case __command_states::none:
				{
					if (__commands::IAC == character)
					{
						_command_state = __command_states::IAC;
					}
					break;
				}
			case __command_states::IAC:
				{
					if (__commands::IAC == character)
					{
						_command_state = __command_states::none;
						break;
					}
					_command = character;
					switch (character)
					{
						case __commands::WILL:
						case __commands::WONT:
						case __commands::DO:
						case __commands::DONT:
							{
								_command_state = __command_states::option;
								break;
							}
						case __commands::SB:
							{
								_command_state = __command_states::subnegotiation;
								break;
							}
						default:
							{
								_command_state = __command_states::none;
							}
					}
					break;
				}
			case __command_states::option:
				{
					_option = character;
					_command_state = __command_states::complete;
					break;
				}
			case __command_states::subnegotiation:
				{
					if (__commands::IAC == character)
					{
						_command_state = __command_states::subnegotiation_IAC;
					}
					break;
				}
			case __command_states::subnegotiation_IAC:
				{
					_command_state = character == __commands::SE ? __command_states::complete : __command_states::subnegotiation;
					break;
				}
			case __command_states::complete:
				{
					break;
				}
		}
		if (__command_states::none == _command_state)
		{
			if (character >= __allowed_characters::min_character && character <= __allowed_characters::max_character)
			{
				int character_type = __character_types::unknown;
				switch (_escape_state)
				{
					case __escape_states::none:
						if (character == __escape_characters::escape)
						{
							character_type = __character_types::escape;
							_escape_state = __escape_states::brasket;
						}
						break;
					case __escape_states::brasket:
						character_type = __character_types::escape;
						if (character == __escape_characters::opening_brasket)
						{
							_escape_state = __escape_states::character;
						}
						else
						{
							_escape_state = __escape_states::none;
						}
						break;
					case __escape_states::character:
						character_type = __character_types::escape;
						if (character >= 0x20 && character <= 0x3F)
						{
							break;
						}
						_escape_state = __escape_states::none;
						if (character == __escape_characters::cursor_up)
						{
							if (!_authorization && _command_line.previous_length() && !_previous)
							{
								for (int i = 0; i < _command_line.length(); ++i)
								{
									print(__ESC::backspace);
								}
								_command_line.to_previous();
								print(_command_line.line().c_str());
								_previous = true;
							}
						}
						break;
				}
				if (character_type == __character_types::unknown)
				{
					if (character >= __allowed_characters::letter_a && character <= __allowed_characters::letter_z)
					{
						character_type = __character_types::lowercase_letter;
					}
					if (character >= __allowed_characters::letter_A && character <= __allowed_characters::letter_Z)
					{
						character_type = __character_types::uppercase_letter;
					}
					if (character >= __allowed_characters::digit_0 && character <= __allowed_characters::digit_9)
					{
						character_type = __character_types::digit;
					}
					switch (character)
					{
						case __allowed_characters::dot:
						case __allowed_characters::underline:
						case __allowed_characters::minus_mark:
						case __allowed_characters::plus_mark:
						case __allowed_characters::colon:
						case __allowed_characters::slash:
							{
								character_type = __character_types::character;
								break;
							}
					}
					switch (character)
					{
						case __special_characters::char_delete:
						case __special_characters::char_backspace:
						case __special_characters::CR:
						case __special_characters::LF:
							{
								character_type = __character_types::special;
								break;
							}
						case __special_characters::space:
						case __special_characters::FF:
						case __special_characters::char_EOT:
						case __special_characters::char_EOF:
							{
								if (!_authorization)
								{
									character_type = __character_types::special;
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
					case __character_types::unknown:
					case __character_types::escape:
						{
							break;
						}
					case __character_types::uppercase_letter:
					case __character_types::lowercase_letter:
					case __character_types::digit:
					case __character_types::character:
						{
							if (!append_input(character))
							{
								return false;
							}
							if (_authorization)
							{
								print(__special_characters::asterisk);
							}
							else
							{
								print(char(character));
							}
							break;
						}
					case __character_types::special:
						{
							switch (character)
							{
								case __escape_characters::escape:
									{
										_escape_state = __escape_states::brasket;
										break;
									}
								case __special_characters::space:
									{
										if (_command_line.length())
										{
											if (_command_line._line.at(_command_line.length() - 1) != __special_characters::space)
											{
												if (!append_input(character))
												{
													return false;
												}
												print(char(__special_characters::space));
											}
										}
										break;
									}
								case __special_characters::CR:
									{
										println();
										if (!_authorization)
										{
											_command_line.parse();
										}
										status = true;
										break;
									}
								case __special_characters::LF:
									{
										break;
									}
								case __special_characters::FF:
									{
										print(__ESC::clear_window);
										print(__ESC::cursor_to_1x1);
										prompt();
										print(_command_line._line.c_str());
										break;
									}
								case __special_characters::char_delete:
								case __special_characters::char_backspace:
									{
										if (_command_line.length())
										{
											print(__ESC::backspace);
											_command_line._line.pop_back();
										}
										break;								
									}
								case __special_characters::char_EOT:
									{
										_command_line.clear_line();
										_end_of_text = true;
										status = true;
										break;
									}
								case __special_characters::char_EOF:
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
	_command_state = __command_states::none;
	_escape_state = __escape_states::none;
	_command = 0;
	_option = 0;
	_previous = false;
	_end_of_text = false;
	_end_of_file = false;
	_socket.set_socket_fd(socket_fd);
	std::string telnet_commands;
	telnet_commands += char(__commands::IAC);
	telnet_commands += char(__commands::WILL);
	telnet_commands += char(__options::ECHO);
	telnet_commands += char(__commands::IAC);
	telnet_commands += char(__commands::WILL);
	telnet_commands += char(__options::SUPPRESS_GO_AHEAD);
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
