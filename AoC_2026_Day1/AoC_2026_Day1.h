#pragma once

#include "common/stream_line.h"

import std;

namespace aoc2026::day1
{
	struct puzzle_input
	{
		std::vector<std::int64_t> ids;

		friend std::istream& operator>>(std::istream& is, puzzle_input& input)
		{
			input.ids = std::ranges::istream_view<line<std::int64_t>>(is) | std::ranges::to<std::vector<std::int64_t>>();

			return is;
		}
	};

	std::int64_t part1(const puzzle_input& input)
	{
		std::unordered_map<std::int64_t, std::size_t> counts;
		for (const auto id : input.ids)
		{
			++counts[id];
		}

		std::vector sorted = counts | std::ranges::to<std::vector<std::pair<std::int64_t, std::size_t>>>();
		std::ranges::partial_sort(sorted, sorted.begin() + 3, std::greater<>{}, &std::pair<std::int64_t, std::size_t>::second);

		std::int64_t result = *std::ranges::fold_left_first(std::views::take(sorted, 3) | std::views::keys, std::multiplies<>{});
		return result;
	}

	std::int64_t part2(const puzzle_input& input)
	{
		std::map<std::int64_t, std::size_t> counts;
		for (const auto id : input.ids)
		{
			++counts[id];
		}

		std::vector sorted = counts | std::ranges::to<std::vector<std::pair<std::int64_t, std::size_t>>>();
		std::ranges::partial_sort(sorted, sorted.begin() + 3, std::less<>{}, & std::pair<std::int64_t, std::size_t>::second);

		std::int64_t result = *std::ranges::fold_left_first(std::views::take(sorted, 3) | std::views::keys, std::multiplies<>{});
		return result;
	}
}
