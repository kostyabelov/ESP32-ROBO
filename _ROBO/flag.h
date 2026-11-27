#pragma once

class ROBO_flag
{
	private:
		bool _flag{false};
	public:
		inline bool is_set() const
		{
			return _flag;
		}
		inline bool is_set_reset()
		{
			const bool result = _flag;
			_flag = false;
			return result;
		}
		inline void set()
		{
			_flag = true;
		}
		inline void reset()
		{
			_flag = false;
		}
};
