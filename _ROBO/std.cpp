#include "std.h"
#include <algorithm>
#include "lwip/dns.h"

namespace ROBO_std
{
	uint8_t CRC8(const uint8_t initialization, const uint8_t polynomial, const uint8_t* data, const uint16_t size)
	{
		uint8_t result{initialization};
		for (uint16_t i = 0; i < size; ++i)
		{
			result ^= data[i];
			for (int j = 0; j < 8; ++j)
			{
				result = (result & 0x80) ? (result << 1) ^ polynomial : (result << 1);
			}
		}
		return result;
	}
	bool toggle(const bool b, const long l)
	{
		return 0 == l ? false : ( 1 == l ? true : !b);
	}
	std::string to_string(const esp_ip4_addr_t esp_ip4_addr)
	{
		static constexpr auto __IP_cstr_size = 16;
		char IP_cstr[__IP_cstr_size] = {0};
		uint8_t* addr = (uint8_t*)&esp_ip4_addr.addr;
		snprintf(IP_cstr, __IP_cstr_size, "%d.%d.%d.%d", addr[0], addr[1], addr[2], addr[3]);
		return IP_cstr;
	}
	void to_upper(std::string& s)
	{
		std::transform(s.begin(), s.end(), s.begin(), ::toupper);
	}
	void trim(std::string& s)
	{
		size_t first_non_space = s.find_first_not_of(__white_spaces);
		s.erase(0, first_non_space);
		size_t last_non_space = s.find_last_not_of(__white_spaces);
		s.erase(last_non_space + 1);
	}
}

namespace ROBO_std
{
	float stof(const std::string& str) noexcept
	{
		try
		{
			return std::stof(str);
		}
		catch (...)
		{
			return 0;
		}
	}
	double stod(const std::string& str) noexcept
	{
		try
		{
			return std::stod(str);
		}
		catch (...)
		{
			return 0;
		}
	}
	int stoi(const std::string& str) noexcept
	{
		try
		{
			return std::stoi(str);
		}
		catch (...)
		{
			return 0;
		}
	}
	long stol(const std::string& str) noexcept
	{
		try
		{
			return std::stol(str);
		}
		catch (...)
		{
			return 0;
		}
	}
	long long stoll(const std::string& str) noexcept
	{
		try
		{
			return std::stoll(str);
		}
		catch (...)
		{
			return 0;
		}
	}
}
