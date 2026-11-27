#include "bitset.h"

bool ROBO_bitset::is_set(const std::size_t bit) const
{
	const bool result = _bitset.test(bit);
	return result;
}

bool ROBO_bitset::is_set() const
{
	const bool result = _bitset.any();
	return result;
}

bool ROBO_bitset::is_set_reset(const std::size_t bit)
{
	const bool result = _bitset.test(bit);
	_bitset.reset(bit);
	return result;
}

void ROBO_bitset::reset(const std::size_t bit)
{
	_bitset.reset(bit);
}

void ROBO_bitset::reset()
{
	_bitset.reset();
}

void ROBO_bitset::set(const std::size_t bit)
{
	_bitset.set(bit);
}

std::size_t ROBO_bitset_bit::_increasing{0};
