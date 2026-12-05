#pragma once

#include <bitset>

class ROBO_bitset_bit
{
	private:
		inline static std::size_t m_increasing{0};
		const std::size_t m_bit;
	public:
		operator std::size_t() const
		{
			return m_bit;
		}
		ROBO_bitset_bit():
			m_bit(m_increasing++)
		{}
};

class ROBO_bitset
{
	private:
		static constexpr auto MAX_BIT = 256;
		std::bitset<MAX_BIT> m_bitset;
	public:
		bool is_set(const std::size_t bit) const;
		bool is_set() const;
		bool is_set_reset(const std::size_t bit);
		void reset(const std::size_t bit);
		void reset();
		void set(const std::size_t bit);
};
