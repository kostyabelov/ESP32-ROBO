#include "std.h"
#include <cstdio>
#include <cctype>
#include <algorithm>
#include <charconv>
#include <cmath>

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
		return l == 0 ? false : l == 1 ? true : !b;
	}
	std::string to_string(const esp_ip4_addr_t esp_ip4_addr)
	{
		static constexpr auto IP_CSTR_SIZE{16};
		char IP_cstr[IP_CSTR_SIZE]{0};
		const auto* addr = reinterpret_cast<const uint8_t*>(&esp_ip4_addr.addr);
		snprintf(IP_cstr, IP_CSTR_SIZE, "%d.%d.%d.%d", addr[0], addr[1], addr[2], addr[3]);
		return IP_cstr;
	}
	void to_upper(std::string& s)
	{
		std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
	}
	void trim(std::string& s)
	{
		const auto first = s.find_first_not_of(WHITE_SPACES);
		if (first == std::string::npos)
		{
			s.clear();
			return;
		}
		const auto last = s.find_last_not_of(WHITE_SPACES);
		s.erase(last + 1);
		s.erase(0, first);
	}
	int_optional_t stoi_optional(const std::string_view str) noexcept
	{
		if (str.empty())
		{
			return std::nullopt;
		}
		int value = 0;
		const char* end = str.data() + str.size();
		const auto [ptr, ec] = std::from_chars(str.data(), end, value);

		if (ec != std::errc{} || ptr != end)
		{
			return std::nullopt;
		}
		return value;
	}
	int_optional_t stoi_optional(const std::string_view str, const int min_value, const int max_value) noexcept
	{
		const auto value = stoi_optional(str);
		if (!value || *value < min_value || *value > max_value)
		{
			return std::nullopt;
		}
		return value;
	}
	float_optional_t stof_optional(const std::string_view str) noexcept
	{
		if (str.empty())
		{
			return std::nullopt;
		}
		float value = 0.0f;
		const char* end = str.data() + str.size();
		const auto [ptr, ec] = std::from_chars(str.data(), end, value);
		if (ec != std::errc{} || ptr != end || !std::isfinite(value))
		{
			return std::nullopt;
		}
		return value;
	}
	float_optional_t stof_optional(const std::string_view str, const float min_value, const float max_value) noexcept
	{
		const auto value = stof_optional(str);
		if (!value || *value < min_value || *value > max_value)
		{
			return std::nullopt;
		}
		return value;
	}

}
