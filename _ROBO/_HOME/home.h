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
		struct __DISPLAY
		{
			struct S_connection
			{
				struct colors
				{
					static constexpr auto UNKNOWN = ROBO_IPS_240x240::COLOR_MAIN;
					static constexpr auto LINE = RGBto565(0, 255, 0);
					static constexpr auto GENERATOR = RGBto565(255, 255, 0);
					static constexpr auto OVERRIDEN = RGBto565(255, 0, 0);
				};
				struct headers
				{
					static constexpr auto UNKNOWN = "[-]";
					static constexpr auto LINE = "[L]";
					static constexpr auto GENERATOR = "[G]";
					static constexpr auto OVERRIDEN = "[!]";
				};
			};
		};
	protected:
		ROBO_AHT21& _AHT21;
		ROBO_BMP280& _BMP280;
	public:
		inline ROBO_AHT21& AHT21()
		{
			return _AHT21;
		}
		inline ROBO_BMP280& BMP280()
		{
			return _BMP280;
		}
		HOME(ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			_AHT21(AHT21),
			_BMP280(BMP280)
		{}
};
