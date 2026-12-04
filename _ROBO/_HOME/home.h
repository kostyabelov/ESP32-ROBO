#pragma once

#include "../AHT21.h"
#include "../BMP280.h"
#include "../IPS_240x240.h"

class HOME
{
	public:
		enum class __S_connection
		{
			UNKNOWN,
			LINE,
			GENERATOR
		};
		using S_connection_optional_t = std::optional<__S_connection>;
		struct DISPLAY
		{
			struct S_CONNECTION
			{
				struct COLORS
				{
					static constexpr auto UNKNOWN = ROBO_IPS_240x240::COLOR_MAIN;
					static constexpr auto LINE = RGBto565(0, 255, 0);
					static constexpr auto GENERATOR = RGBto565(255, 255, 0);
					static constexpr auto OVERRIDEN = RGBto565(255, 0, 0);
				};
				struct HEADERS
				{
					static constexpr auto UNKNOWN = "[-]";
					static constexpr auto LINE = "[L]";
					static constexpr auto GENERATOR = "[G]";
					static constexpr auto OVERRIDEN = "[!]";
				};
			};
		};
	protected:
		ROBO_AHT21& AHT21_;
		ROBO_BMP280& BMP280_;
	public:
		inline ROBO_AHT21& AHT21()
		{
			return AHT21_;
		}
		inline ROBO_BMP280& BMP280()
		{
			return BMP280_;
		}
		HOME(ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			AHT21_(AHT21),
			BMP280_(BMP280)
		{}
};
