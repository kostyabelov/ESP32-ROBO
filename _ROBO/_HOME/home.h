#pragma once

#include "../AHT21.h"
#include "../BMP280.h"
#include "../IPS_240x240.h"

class HOME
{
	public:
		enum class e_S_connection_states
		{
			UNKNOWN,
			LINE,
			GENERATOR
		};
		using S_connection_optional_t = std::optional<e_S_connection_states>;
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
		ROBO_AHT21& m_AHT21;
		ROBO_BMP280& m_BMP280;
	public:
		inline ROBO_AHT21& AHT21()
		{
			return m_AHT21;
		}
		inline ROBO_BMP280& BMP280()
		{
			return m_BMP280;
		}
		HOME(ROBO_AHT21& AHT21, ROBO_BMP280& BMP280):
			m_AHT21(AHT21),
			m_BMP280(BMP280)
		{}
};
