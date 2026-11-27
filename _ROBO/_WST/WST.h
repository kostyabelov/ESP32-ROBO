#pragma once

#include "_ROBO/SHT30.h"

class WST
{
	private:
		ROBO_SHT30& _SHT30;
	public:
		inline const ROBO_SHT30& SHT30()
		{
			return _SHT30;
		}
		WST(ROBO_SHT30& SHT30):
			_SHT30(SHT30)
		{}
};
