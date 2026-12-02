#pragma once

import std;

namespace aoc2026::day2
{
	struct puzzle_input
	{
		std::string program;

		friend std::istream& operator>>(std::istream& is, puzzle_input& input)
		{
			is >> input.program;
			return is;
		}
	};

	std::int64_t part1(const puzzle_input& input)
	{
		constexpr std::string_view colors = "roygbv";
		auto waypoints = std::views::repeat(colors) | std::views::join;
		auto position = waypoints.begin();
		for (const auto c : input.program)
		{
			position = std::ranges::find(++position, waypoints.end(), c);
		}
		return std::distance(waypoints.begin(), position);
	}

	std::int64_t part2(const puzzle_input& input)
	{
		constexpr std::string_view order = "rvbgyo";
		puzzle_input sorted = input;
		std::ranges::sort(sorted.program, std::less{},
			[&order](const char c) {
				return order.find(c);
			});
		return part1(sorted);
	}
}
