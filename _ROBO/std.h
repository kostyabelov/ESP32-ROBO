#pragma once

#include <string>
#include <string_view>
#include <optional>
#include <esp_netif.h>
#include "timer.h"

static constexpr auto BIT_0{0x01};
static constexpr auto BIT_1{0x02};
static constexpr auto BIT_2{0x04};
static constexpr auto BIT_3{0x08};
static constexpr auto BIT_4{0x10};
static constexpr auto BIT_5{0x20};
static constexpr auto BIT_6{0x40};
static constexpr auto BIT_7{0x80};
static constexpr auto MILLIS_IN_SECOND{1000};
static constexpr auto UNCONDITIONALLY{true};
static constexpr auto CHAR_0{'0'};
static constexpr auto CHAR_1{'1'};

using byte_optional_t = std::optional<uint8_t>;
using uint16_optional_t = std::optional<uint16_t>;
using int_optional_t = std::optional<int>;
using float_optional_t = std::optional<float>;
using string_optional_t = std::optional<std::string>;
using ROBO_timer_optional_t = std::optional<ROBO_timer::tick_t>;

namespace ROBO_std
{
	static constexpr auto WHITE_SPACES{" \t\n\r\f\v"};
	uint8_t CRC8(const uint8_t initialization, const uint8_t polynomial, const uint8_t* data, const uint16_t size);
	bool toggle(const bool b, const long l);
	std::string to_string(const esp_ip4_addr_t esp_ip4_addr);
	void to_upper(std::string& s);
	void trim(std::string& s);
	int_optional_t stoi_optional(const std::string_view str) noexcept;
	int_optional_t stoi_optional(const std::string_view str, const int min_value, const int max_value) noexcept;
	float_optional_t stof_optional(const std::string_view str) noexcept;
	float_optional_t stof_optional(const std::string_view str, const float min_value, const float max_value) noexcept;
}
