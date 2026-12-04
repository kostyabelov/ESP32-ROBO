#pragma once

#include "_ROBO/SHT30.h"

class WST
{
	private:
		ROBO_SHT30& m_SHT30;
	public:
		inline ROBO_SHT30& SHT30()
		{
			return m_SHT30;
		}
		WST(ROBO_SHT30& SHT30):
			m_SHT30(SHT30)
		{}
};
