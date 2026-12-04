#pragma once

#include "_ROBO/SHT30.h"

class WST
{
	private:
		ROBO_SHT30& SHT30_;
	public:
		inline ROBO_SHT30& SHT30()
		{
			return SHT30_;
		}
		WST(ROBO_SHT30& SHT30):
			SHT30_(SHT30)
		{}
};
