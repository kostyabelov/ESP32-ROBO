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
	const ssize_t bytes_read = ::recv(socket_fd_, buffer, size, MSG_DONTWAIT);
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
		const ssize_t bytes_written = ::send(socket_fd_, buffer, size, MSG_DONTWAIT);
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
	return buffer_write_.length() == 0;
}

void ROBO_socket::close()
{
	if (socket_fd_ != -1)
	{
		::close(socket_fd_);
		socket_fd_ = -1;
	}
	buffer_read_.erase();
	buffer_write_.erase();
}

bool ROBO_socket::connected() const
{
	return socket_fd_ != -1;
}

void ROBO_socket::process()
{
	if (connected())
	{
		const ssize_t bytes_read = read(buffer_, BUFFER_SIZE);
		if (bytes_read > 0)
		{
			buffer_read_.append(buffer_, static_cast<size_t>(bytes_read));
		}
	}
	if (connected() && !buffer_write_.empty())
	{
		const ssize_t bytes_written = write(buffer_write_.c_str(), buffer_write_.length());
		if (bytes_written > 0)
		{
			if (static_cast<size_t>(bytes_written) < buffer_write_.length())
			{
				buffer_write_.erase(0, bytes_written);
			}
			else
			{
				buffer_write_.erase();
			}
		}
	}
}

std::string ROBO_socket::read()
{
	std::string buffer;
	buffer.swap(buffer_read_);
	return buffer;
}

void ROBO_socket::set_socket_fd(int socket_fd)
{
	close();
	socket_fd_ = socket_fd;
	if (connected())
	{
		int one = 1;
		if (setsockopt(socket_fd_, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)) == -1)
		{
			close();
		}
	}
}

void ROBO_socket::write(const std::string& buffer)
{
	if (connected())
	{
		buffer_write_ += buffer;
	}
}

ROBO_socket::~ROBO_socket()
{
	close();
}
