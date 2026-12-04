#pragma once

class ROBO_flag
{
	private:
		bool flag_{false};
	public:
		inline bool is_set() const
		{
			return flag_;
		}
		inline bool is_set_reset()
		{
			const bool result = flag_;
			flag_ = false;
			return result;
		}
		inline void set()
		{
			flag_ = true;
		}
		inline void reset()
		{
			flag_ = false;
		}
};
