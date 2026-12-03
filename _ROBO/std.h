#pragma once

#include <string>
#include <optional>
#include <esp_netif.h>
#include "timer.h"

static constexpr auto __bit_0 = 0x01;
static constexpr auto __bit_1 = 0x02;
static constexpr auto __bit_2 = 0x04;
static constexpr auto __bit_3 = 0x08;
static constexpr auto __bit_4 = 0x10;
static constexpr auto __bit_5 = 0x20;
static constexpr auto __bit_6 = 0x40;
static constexpr auto __bit_7 = 0x80;
static constexpr auto __millis_in_second = 1000;
static constexpr auto __unconditionally = true;
static constexpr auto __char_0 = '0';
static constexpr auto __char_1 = '1';

using byte_optional_t = std::optional<uint8_t>;
using int_optional_t = std::optional<int>;
using float_optional_t = std::optional<float>;
using string_optional_t = std::optional<std::string>;
using ROBO_timer_optional_t = std::optional<ROBO_timer::tick_t>;

namespace ROBO_std
{
	static constexpr auto __white_spaces = " \t\n\r\f\v";
	uint8_t CRC8(const uint8_t initialization, const uint8_t polynomial, const uint8_t* data, const uint16_t size);
	bool toggle(const bool b, const long l);
	std::string to_string(const esp_ip4_addr_t esp_ip4_addr);
	void to_upper(std::string& s);
	void trim(std::string& s);
	int_optional_t stoi_optional(const std::string& str) noexcept;
	int_optional_t stoi_optional(const std::string& str, const int min_value, const int max_value) noexcept;
	float_optional_t stof_optional(const std::string& str) noexcept;
	float_optional_t stof_optional(const std::string& str, const float min_value, const float max_value) noexcept;
}
