#pragma once

#include "common/stream_line.h"
#include "common/ranges_utils.h"

import std;

namespace aoc2026::day4
{
	struct puzzle_input
	{
		std::vector<std::string> barcodes;

		friend std::istream& operator>>(std::istream& is, puzzle_input& input)
		{
			input.barcodes = std::ranges::istream_view<line<std::string>>(is) | std::ranges::to<std::vector<std::string>>();
			return is;
		}
	};

	auto is_valid = [](forward_range_of<char> auto&& barcode, std::size_t k) -> bool
	{
		std::string fixed_barcode = std::string(k, '?');

		for (auto&& [i, c] : barcode | std::views::enumerate)
		{
			if (c != '?')
			{
				std::size_t j = i % k;
				if (fixed_barcode[j] == '?')
					fixed_barcode[j] = c;
				else if (fixed_barcode[j] != c)
					return false;
			}
		}
		return true;
	};

	auto min_instructions = [](forward_range_of<char> auto&& barcode) -> std::int64_t
	{
		for (std::size_t k = 1; ; ++k)
		{
			if (is_valid(barcode, k))
				return k; // worst case, k==sizeof(barcode) will return
		}
	};

	std::int64_t part1(const puzzle_input& input)
	{
		return std::ranges::fold_left(
			input.barcodes | std::views::transform(min_instructions),
			std::int64_t{0},
			std::plus<>{});
	}

	std::int64_t part2(const puzzle_input& input)
	{
		return min_instructions(input.barcodes | std::views::join);
	}
}
