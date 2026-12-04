#include "bitset.h"

bool ROBO_bitset::is_set(const std::size_t bit) const
{
	return m_bitset.test(bit);
}

bool ROBO_bitset::is_set() const
{
	return m_bitset.any();
}

bool ROBO_bitset::is_set_reset(const std::size_t bit)
{
	const bool result = m_bitset.test(bit);
	m_bitset.reset(bit);
	return result;
}

void ROBO_bitset::reset(const std::size_t bit)
{
	m_bitset.reset(bit);
}

void ROBO_bitset::reset()
{
	m_bitset.reset();
}

void ROBO_bitset::set(const std::size_t bit)
{
	m_bitset.set(bit);
}

std::size_t ROBO_bitset_bit::m_increasing{0};
