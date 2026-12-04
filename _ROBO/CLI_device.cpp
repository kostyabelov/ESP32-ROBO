#include "CLI_device.h"
#include "std.h"
#include "timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


// CLI::_command_line
void ROBO_CLI_device::__command_line::clear()
{
	if (line_.length())
	{
		previous_line_ = line_;
	}
	clear_line();
	clear_tokens();
}

void ROBO_CLI_device::__command_line::clear_line()
{
	line_.clear();
}

int ROBO_CLI_device::__command_line::length() const
{
	return line_.length();
}

const std::string& ROBO_CLI_device::__command_line::line() const
{
	return line_;
}

int ROBO_CLI_device::__command_line::previous_length() const
{
	return previous_line_.length();
}

void ROBO_CLI_device::__command_line::to_previous()
{
	line_ = previous_line_;
}

std::string ROBO_CLI_device::__command_line::token(const uint8_t token) const
{
	return token >= MAX_TOKENS ? std::string() : tokens_[token];
}

int ROBO_CLI_device::__command_line::tokens_quantity() const
{
	return tokens_quantity_;
}

void ROBO_CLI_device::__command_line::clear_tokens()
{
	set_error();
	for (int i = 0; i < MAX_TOKENS; ++i)
	{
		tokens_[i].clear();
	}
}

void ROBO_CLI_device::__command_line::set_error()
{
	tokens_quantity_ = ERROR_QUANTITY;
}

void ROBO_CLI_device::__command_line::parse()
{
	ROBO_std::trim(line_);
	clear_tokens();
	std::size_t i = std::string::npos;
	do
	{
		i = line_.find(TWO_SPACES);
		if (i != std::string::npos)
		{
			line_.replace(i, 2, SPACE);
		}
	}
	while (i != std::string::npos);
	if (length())
	{
		int i = 0;
		std::string::size_type token_start = 0;
		while (true)
		{
			const auto space = line_.find(CHAR_SPACE, token_start);
			if (space == token_start)
			{
				clear();
				break;
			}
			if (space == std::string::npos)
			{
				tokens_[i] = line_.substr(token_start);
				tokens_quantity_ = i + 1;
				break;
			}
			else
			{
				tokens_[i] = line_.substr(token_start, space - token_start);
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
		tokens_quantity_ = 0;
	}
}

// CLI
void ROBO_CLI_device::prompt()
{
	if (authorization_)
	{
		print("Password: ");
	}
	else
	{
		print(device_name_.c_str());
		if (section_name_.length())
		{
			print(SECTION_DIVIDER);
			print(section_name_.c_str());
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
	device_name_ = device_name;
}

bool ROBO_CLI_device::authorization() const
{
	return authorization_;
}

bool ROBO_CLI_device::connected() const
{
	return socket_.connected();
}

bool ROBO_CLI_device::end_of_file() const
{
	return end_of_file_;
}

bool ROBO_CLI_device::end_of_text() const
{
	return end_of_text_;
}

void ROBO_CLI_device::error()
{
	println(ERROR_MESSAGE);
}

bool ROBO_CLI_device::process_socket()
{
	socket_.process();
	if (!socket_.connected())
	{
		return false;
	}

	const std::string received = socket_.read();
	if (received.size() > MAX_PENDING_INPUT - buffer_read_.size())
	{
		quit();
		return false;
	}
	buffer_read_ += received;
	return true;
}

bool ROBO_CLI_device::flush()
{
	const auto started = ROBO_timer::millis();
	write_buffer();
	while (socket_.connected() && (!buffer_write_.empty() || !socket_.buffer_write_empty()))
	{
		if (!process_socket())
		{
			return false;
		}

		write_buffer();
		if (buffer_write_.empty() && socket_.buffer_write_empty())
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
	return socket_.connected();
}

bool ROBO_CLI_device::append_input(char character)
{
	if (command_line_.line_.size() >= MAX_LINE_SIZE)
	{
		quit();
		return false;
	}
	command_line_.line_ += character;
	return true;
}

void ROBO_CLI_device::append_output(std::string_view text)
{
	if (!socket_.connected())
	{
		return;
	}
	if (text.size() > MAX_OUTPUT_BATCH - buffer_write_.size())
	{
		quit();
		return;
	}
	buffer_write_.append(text);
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
	if (!socket_.connected() || !process_socket())
	{
		return false;
	}
	bool status = false;
	std::size_t processed = 0;
	while (socket_.connected() && processed < buffer_read_.size())
	{
		const uint8_t character = static_cast<uint8_t>(buffer_read_[processed++]);
		if (__command_states::COMPLETE == command_state_)
		{
			command_state_ = __command_states::NONE;
		}
		switch (command_state_)
		{
			case __command_states::NONE:
				{
					if (COMMANDS::IAC == character)
					{
						command_state_ = __command_states::IAC;
					}
					break;
				}
			case __command_states::IAC:
				{
					if (COMMANDS::IAC == character)
					{
						command_state_ = __command_states::NONE;
						break;
					}
					command_ = character;
					switch (character)
					{
						case COMMANDS::WILL:
						case COMMANDS::WONT:
						case COMMANDS::DO:
						case COMMANDS::DONT:
							{
								command_state_ = __command_states::OPTION;
								break;
							}
						case COMMANDS::SB:
							{
								command_state_ = __command_states::SUBNEGOTIATION;
								break;
							}
						default:
							{
								command_state_ = __command_states::NONE;
							}
					}
					break;
				}
			case __command_states::OPTION:
				{
					option_ = character;
					command_state_ = __command_states::COMPLETE;
					break;
				}
			case __command_states::SUBNEGOTIATION:
				{
					if (COMMANDS::IAC == character)
					{
						command_state_ = __command_states::SUBNEGOTIATION_IAC;
					}
					break;
				}
			case __command_states::SUBNEGOTIATION_IAC:
				{
					command_state_ = character == COMMANDS::SE ? __command_states::COMPLETE : __command_states::SUBNEGOTIATION;
					break;
				}
			case __command_states::COMPLETE:
				{
					break;
				}
		}
		if (__command_states::NONE == command_state_)
		{
			if (character >= ALLOWED_CHARACTERS::MIN_CHARACTER && character <= ALLOWED_CHARACTERS::MAX_CHARACTER)
			{
				int character_type = CHARACTER_TYPES::UNKNOWN;
				switch (escape_state_)
				{
					case __escape_states::NONE:
						if (character == ESCAPE_CHARACTERS::ESCAPE)
						{
							character_type = CHARACTER_TYPES::ESCAPE;
							escape_state_ = __escape_states::BRASKET;
						}
						break;
					case __escape_states::BRASKET:
						character_type = CHARACTER_TYPES::ESCAPE;
						if (character == ESCAPE_CHARACTERS::OPENING_BRASKET)
						{
							escape_state_ = __escape_states::CHARACTER;
						}
						else
						{
							escape_state_ = __escape_states::NONE;
						}
						break;
					case __escape_states::CHARACTER:
						character_type = CHARACTER_TYPES::ESCAPE;
						if (character >= 0x20 && character <= 0x3F)
						{
							break;
						}
						escape_state_ = __escape_states::NONE;
						if (character == ESCAPE_CHARACTERS::CURSOR_UP)
						{
							if (!authorization_ && command_line_.previous_length() && !previous_)
							{
								for (int i = 0; i < command_line_.length(); ++i)
								{
									print(ESC::BACKSPACE);
								}
								command_line_.to_previous();
								print(command_line_.line().c_str());
								previous_ = true;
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
								if (!authorization_)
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
							if (authorization_)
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
										escape_state_ = __escape_states::BRASKET;
										break;
									}
								case SPECIAL_CHARACTERS::SPACE:
									{
										if (command_line_.length())
										{
											if (command_line_.line_.at(command_line_.length() - 1) != SPECIAL_CHARACTERS::SPACE)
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
										if (!authorization_)
										{
											command_line_.parse();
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
										print(command_line_.line_.c_str());
										break;
									}
								case SPECIAL_CHARACTERS::CHAR_DELETE:
								case SPECIAL_CHARACTERS::CHAR_BACKSPACE:
									{
										if (command_line_.length())
										{
											print(ESC::BACKSPACE);
											command_line_.line_.pop_back();
										}
										break;								
									}
								case SPECIAL_CHARACTERS::CHAR_EOT:
									{
										command_line_.clear_line();
										end_of_text_ = true;
										status = true;
										break;
									}
								case SPECIAL_CHARACTERS::CHAR_EOF:
									{
										end_of_file_ = true;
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
	if (processed && socket_.connected())
	{
		buffer_read_.erase(0, processed);
	}
	write_buffer();
	return status && socket_.connected();
}

void ROBO_CLI_device::quit()
{
	socket_.close();
	buffer_read_.clear();
	buffer_write_.clear();
}

void ROBO_CLI_device::request()
{
	command_line_.clear();
	prompt();
	previous_ = false;
	end_of_text_ = false;
	end_of_file_ = false;
}

void ROBO_CLI_device::set_authorization(const bool authorization)
{
	authorization_ = authorization;
}

void ROBO_CLI_device::set_device_name(const std::string& device_name)
{
	device_name_ = device_name;
}

void ROBO_CLI_device::set_socket_fd(int socket_fd)
{
	quit();
	command_line_ = {};
	command_state_ = __command_states::NONE;
	escape_state_ = __escape_states::NONE;
	command_ = 0;
	option_ = 0;
	previous_ = false;
	end_of_text_ = false;
	end_of_file_ = false;
	socket_.set_socket_fd(socket_fd);
	std::string telnet_commands;
	telnet_commands += char(COMMANDS::IAC);
	telnet_commands += char(COMMANDS::WILL);
	telnet_commands += char(OPTIONS::ECHO);
	telnet_commands += char(COMMANDS::IAC);
	telnet_commands += char(COMMANDS::WILL);
	telnet_commands += char(OPTIONS::SUPPRESS_GO_AHEAD);
	socket_.write(telnet_commands);
}

void ROBO_CLI_device::write_buffer()
{
	if (socket_.connected() && socket_.buffer_write_empty() && !buffer_write_.empty())
	{
		socket_.write(buffer_write_);
		buffer_write_.clear();
	}
}
