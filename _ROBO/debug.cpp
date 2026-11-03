#include "debug.h"

namespace ROBO_debug
{
	__value _values[__values_quantity] = {};
	ROBO_timer::__type _profile_micros = {};
	ROBO_timer::__type _loop_micros = {};
	ROBO_timer::__type _loop_last_micros = {};
	std::string __value::get()
	{
		_mutex.lock();
		std::string value = _value;
		_mutex.unlock();
		return value;
	}
	void __value::set(const std::string& value)
	{
		_mutex.lock();
		_value = value;
		_mutex.unlock();
	}
	std::string get(unsigned int index)
	{
		return index < __values_quantity ? _values[index].get() : std::string();
	}
	ROBO_timer::__type get_loop_micros()
	{
		return _loop_micros;
	}
	void set(unsigned int index, const std::string& value)
	{
		if (index < __values_quantity)
		{
			_values[index].set(value);
		}
	}
	void profile(const int index)
	{
		ROBO_timer::__type current_micros = ROBO_timer::micros();
		if (index >= 0 && index < __values_quantity)
		{
			set(index, std::to_string(current_micros - _profile_micros));
		}
		_profile_micros = current_micros;
	}
	void set_loop_micros()
	{
		ROBO_timer::__type current_micros = ROBO_timer::micros();
		if (_loop_last_micros != 0)
		{
			ROBO_timer::__type loop_micros = current_micros - _loop_last_micros;
			if (loop_micros > 0)
			{
				_loop_micros = loop_micros;
			}
		}
		_loop_last_micros = current_micros;
	}
}
