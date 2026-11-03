#include "bitset.h"

bool ROBO_bitset::is_set(const std::size_t bit)
{
	_mutex.lock();
	bool result = _bitset.test(bit);
	_mutex.unlock();
	return result;
}

bool ROBO_bitset::is_set()
{
	_mutex.lock();
	bool result = _bitset.any();
	_mutex.unlock();
	return result;
}

bool ROBO_bitset::is_set_reset(const std::size_t bit)
{
	_mutex.lock();
	bool result = _bitset.test(bit);
	_bitset.reset(bit);
	_mutex.unlock();
	return result;
}

void ROBO_bitset::reset(const std::size_t bit)
{
	_mutex.lock();
	_bitset.reset(bit);
	_mutex.unlock();
}

void ROBO_bitset::reset()
{
	_mutex.lock();
	_bitset.reset();
	_mutex.unlock();
}

void ROBO_bitset::set(const std::size_t bit)
{
	_mutex.lock();
	_bitset.set(bit);
	_mutex.unlock();
}

std::size_t ROBO_bitset_bit::_increasing = {0};
