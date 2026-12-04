#include "bitset.h"

bool ROBO_bitset::is_set(const std::size_t bit) const
{
	return bitset_.test(bit);
}

bool ROBO_bitset::is_set() const
{
	return bitset_.any();
}

bool ROBO_bitset::is_set_reset(const std::size_t bit)
{
	const bool result = bitset_.test(bit);
	bitset_.reset(bit);
	return result;
}

void ROBO_bitset::reset(const std::size_t bit)
{
	bitset_.reset(bit);
}

void ROBO_bitset::reset()
{
	bitset_.reset();
}

void ROBO_bitset::set(const std::size_t bit)
{
	bitset_.set(bit);
}

std::size_t ROBO_bitset_bit::increasing_{0};
