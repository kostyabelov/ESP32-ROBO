#pragma once

#include <string>

class ROBO_socket
{
	private:
		static constexpr auto TAG = "ROBO_socket";
		static constexpr auto BUFFER_SIZE = 1560;
		char buffer_[BUFFER_SIZE]{};
		std::string buffer_read_{};
		std::string buffer_write_{};
		int socket_fd_{-1};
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
