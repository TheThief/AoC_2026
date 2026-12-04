#pragma once

#include "common/stream_line.h"
#include "common/ranges_utils.h"

import std;

namespace aoc2026::day3
{
	struct puzzle_input
	{
		std::vector<std::string> grid;

		friend std::istream& operator>>(std::istream& is, puzzle_input& input)
		{
			input.grid = std::ranges::istream_view<line<std::string>>(is) | std::ranges::to<std::vector<std::string>>();
			return is;
		}
	};

	auto trees_by_row =
		std::views::enumerate |
		std::views::transform(
			[](auto&& row_pair) {
				auto&& [y, row] = row_pair;
				return row |
					std::views::enumerate |
					std::views::filter(
						[](auto&& col_pair) {
							auto&& [x, v] = col_pair;
							return v == '#';
						}) |
					std::views::transform(
						[y](auto&& col_pair) {
							auto&& [x, v] = col_pair;
							return std::pair{ y, x };
						});
			});

	std::int64_t part1(const puzzle_input& input)
	{
		std::set all_trees =
			input.grid |
			trees_by_row |
			std::views::join |
			std::ranges::to<std::set>();

		std::vector tree_pairs =
			input.grid |
			trees_by_row |
			std::views::transform([](auto&& row) {
				return row | views::combinations_2;
			}) |
			std::views::join |
			std::ranges::to<std::vector>();

		std::int64_t result = std::ranges::count_if(
			tree_pairs,
			[&](auto&& pos_pair) {
				auto&& [pos0, pos1] = pos_pair;
				std::pair offset = { pos1.first - pos0.first, pos1.second - pos0.second };
				std::pair rot_offset = { -offset.second, offset.first };
				std::pair pos2 = { pos0.first + rot_offset.first, pos0.second + rot_offset.second };
				std::pair pos3 = { pos1.first + rot_offset.first, pos1.second + rot_offset.second };
				return all_trees.contains(pos2) && all_trees.contains(pos3);
			});
		return result;
	}

	std::int64_t part2(const puzzle_input& input)
	{
		std::set all_trees =
			input.grid |
			trees_by_row |
			std::views::join |
			std::ranges::to<std::set>();

		std::vector tree_pairs =
			all_trees |
			views::combinations_2 |
			std::ranges::to<std::vector>();

		std::int64_t result = std::ranges::count_if(
			tree_pairs,
			[&](auto&& pos_pair) {
				auto&& [pos0, pos1] = pos_pair;
				std::pair offset = { pos1.first - pos0.first, pos1.second - pos0.second };
				std::pair rot_offset = { -offset.second, offset.first };
				std::pair pos2 = { pos0.first + rot_offset.first, pos0.second + rot_offset.second };
				std::pair pos3 = { pos1.first + rot_offset.first, pos1.second + rot_offset.second };
				return offset.second > 0 && all_trees.contains(pos2) && all_trees.contains(pos3);
			});
		return result;
	}
}
