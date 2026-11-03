#pragma once

#include "base_thread.h"

class ROBO_NVS_storage: public ROBO_base_thread
{
	private:
		static constexpr auto __TAG = "ROBO_NVS_storage";
	protected:
		bool _idle = {true};
		inline void set_busy()
		{
			_idle = false;
		}
		inline void set_idle()
		{
			_idle = true;
		}
	public:
		virtual bool detect() const = 0;
  		inline bool idle() const
		{
			return _idle;
		}
		virtual void read(const off_t offset, const size_t size, uint8_t* data) = 0;
		virtual void write(const off_t offset, const size_t size, const uint8_t* data) = 0;
		ROBO_NVS_storage():
			ROBO_base_thread()
		{}
};
