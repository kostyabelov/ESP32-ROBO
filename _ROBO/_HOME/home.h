#pragma once

#include "../AHT21.h"
#include "../BMP280.h"
#include "../IPS_240x240.h"

class HOME
{
	public:
		enum class __S_connection
		{
			unknown,
			line,
			generator
		};
		typedef std::optional<__S_connection> __type_S_connection_optional;
		struct __DISPLAY
		{
			struct S_connection
			{
				struct colors
				{
					static constexpr auto unknown = ROBO_IPS_240x240::__color_MAIN;
					static constexpr auto line = RGBto565(0, 255, 0);
					static constexpr auto generator = RGBto565(255, 255, 0);
					static constexpr auto overriden = RGBto565(255, 0, 0);
				};
				struct headers
				{
					static constexpr auto unknown = "[-]";
					static constexpr auto line = "[L]";
					static constexpr auto generator = "[G]";
					static constexpr auto overriden = "[!]";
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
