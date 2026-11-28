#include "socket.h"
#include "lwip/sockets.h"
#include <cerrno>

ssize_t ROBO_socket::read(char* buffer, const size_t size)
{
	if (!connected())
	{
		return -1;
	}
	if (size == 0)
	{
		return 0;
	}
	const ssize_t bytes_read = ::recv(_socket_fd, buffer, size, MSG_DONTWAIT);
	if (bytes_read > 0)
	{
		return bytes_read;
	}
	if (bytes_read < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
	{
		return 0;
	}
	close();
	return -1;
}

ssize_t ROBO_socket::write(const char* buffer, const size_t size)
{
	if (connected())
	{
		const ssize_t bytes_written = ::send(_socket_fd, buffer, size, MSG_DONTWAIT);
		if (-1 == bytes_written)
		{
			if (EAGAIN == errno || EWOULDBLOCK == errno)
			{
				return 0;
			}
			else
			{
				close();
				return -1;
			}
		}
		return bytes_written;
	}
	return -1;
}

bool ROBO_socket::buffer_write_empty() const
{
	return _buffer_write.length() == 0;
}

void ROBO_socket::close()
{
	if (_socket_fd != -1)
	{
		::close(_socket_fd);
		_socket_fd = -1;
	}
	_buffer_read.erase();
	_buffer_write.erase();
}

bool ROBO_socket::connected() const
{
	return _socket_fd != -1;
}

void ROBO_socket::process()
{
	if (connected())
	{
		const ssize_t bytes_read = read(_buffer, __buffer_size);
		if (bytes_read > 0)
		{
			for (int i = 0; i < bytes_read; ++i)
			{
				if (_buffer[i])
				{
					_buffer_read += _buffer[i];
				}
			}
		}
	}
	if (connected() && !_buffer_write.empty())
	{
		const ssize_t bytes_written = write(_buffer_write.c_str(), _buffer_write.length());
		if (bytes_written > 0)
		{
			if (static_cast<size_t>(bytes_written) < _buffer_write.length())
			{
				_buffer_write.erase(0, bytes_written);
			}
			else
			{
				_buffer_write.erase();
			}
		}
	}
}

std::string ROBO_socket::read()
{
	std::string buffer;
	buffer.swap(_buffer_read);
	return buffer;
}

void ROBO_socket::set_socket_fd(int socket_fd)
{
	close();
	_socket_fd = socket_fd;
	if (connected())
	{
		int one = 1;
		if (setsockopt(_socket_fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)) == -1)
		{
			close();
		}
	}
}

void ROBO_socket::write(const std::string& buffer)
{
	if (connected())
	{
		_buffer_write += buffer;
	}
}

ROBO_socket::~ROBO_socket()
{
	close();
}
