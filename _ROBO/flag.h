#pragma once

#include <utility>

class ROBO_flag
{
	private:
		bool m_flag{false};
	public:
		inline bool is_set() const
		{
			return m_flag;
		}
		inline bool is_set_reset()
		{
			return std::exchange(m_flag, false);
		}
		inline void set()
		{
			m_flag = true;
		}
		inline void reset()
		{
			m_flag = false;
		}
};
