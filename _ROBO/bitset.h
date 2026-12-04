#pragma once

#include <bitset>

class ROBO_bitset_bit
{
	private:
		static std::size_t increasing_;
		const std::size_t bit_;
	public:
		operator std::size_t() const
		{
			return bit_;
		}
		ROBO_bitset_bit():
			bit_(increasing_++)
		{}
};

class ROBO_bitset
{
	private:
		static constexpr auto MAX_BIT = 256;
		std::bitset<MAX_BIT> bitset_;
	public:
		bool is_set(const std::size_t bit) const;
		bool is_set() const;
		bool is_set_reset(const std::size_t bit);
		void reset(const std::size_t bit);
		void reset();
		void set(const std::size_t bit);
};
