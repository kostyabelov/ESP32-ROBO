#pragma once

#include <bitset>
#include <mutex>

#include <esp_log.h>

class ROBO_bitset_bit
{
	private:
		static std::size_t _increasing;
		std::size_t _bit;
	public:
		operator std::size_t() const
		{
			return _bit;
		}
		ROBO_bitset_bit()
		{
			_bit = _increasing++;
		}
};

class ROBO_bitset
{
	private:
		static constexpr auto __max_bit = 256;
		std::mutex _mutex;
		std::bitset<__max_bit> _bitset;
	public:
		bool is_set(const std::size_t bit);
		bool is_set();
		bool is_set_reset(const std::size_t bit);
		void reset(const std::size_t bit);
		void reset();
		void set(const std::size_t bit);
};
