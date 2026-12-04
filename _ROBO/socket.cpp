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
	const ssize_t bytes_read = ::recv(m_socket_fd, buffer, size, MSG_DONTWAIT);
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
		const ssize_t bytes_written = ::send(m_socket_fd, buffer, size, MSG_DONTWAIT);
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
	return m_buffer_write.length() == 0;
}

void ROBO_socket::close()
{
	if (m_socket_fd != -1)
	{
		::close(m_socket_fd);
		m_socket_fd = -1;
	}
	m_buffer_read.erase();
	m_buffer_write.erase();
}

bool ROBO_socket::connected() const
{
	return m_socket_fd != -1;
}

void ROBO_socket::process()
{
	if (connected())
	{
		const ssize_t bytes_read = read(m_buffer, BUFFER_SIZE);
		if (bytes_read > 0)
		{
			m_buffer_read.append(m_buffer, static_cast<size_t>(bytes_read));
		}
	}
	if (connected() && !m_buffer_write.empty())
	{
		const ssize_t bytes_written = write(m_buffer_write.c_str(), m_buffer_write.length());
		if (bytes_written > 0)
		{
			if (static_cast<size_t>(bytes_written) < m_buffer_write.length())
			{
				m_buffer_write.erase(0, bytes_written);
			}
			else
			{
				m_buffer_write.erase();
			}
		}
	}
}

std::string ROBO_socket::read()
{
	std::string buffer;
	buffer.swap(m_buffer_read);
	return buffer;
}

void ROBO_socket::set_socket_fd(int socket_fd)
{
	close();
	m_socket_fd = socket_fd;
	if (connected())
	{
		int one = 1;
		if (setsockopt(m_socket_fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)) == -1)
		{
			close();
		}
	}
}

void ROBO_socket::write(const std::string& buffer)
{
	if (connected())
	{
		m_buffer_write += buffer;
	}
}

ROBO_socket::~ROBO_socket()
{
	close();
}
