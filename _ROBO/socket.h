#pragma once

#include <string>

class ROBO_socket
{
	private:
		static constexpr auto __TAG = "ROBO_socket";
		static constexpr auto __buffer_size = 1560;
		char _buffer[__buffer_size]{};
		std::string _buffer_read{};
		std::string _buffer_write{};
		int _socket_fd{-1};
		ssize_t read(char* buffer, const size_t size);
		ssize_t write(const char* buffer, const size_t size);
	public:
		ROBO_socket() = default;
		ROBO_socket(const ROBO_socket&) = delete;
		ROBO_socket& operator=(const ROBO_socket&) = delete;
		bool buffer_write_empty() const;
		void close();
		bool connected() const;
		void process();
		std::string read();
		void set_socket_fd(int socket_fd);
		void write(const std::string& buffer);
		~ROBO_socket();
};
