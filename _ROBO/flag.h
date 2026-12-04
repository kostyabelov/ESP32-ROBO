#pragma once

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
			const bool result = m_flag;
			m_flag = false;
			return result;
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
