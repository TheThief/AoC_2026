#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "AoC_2026_Day2.h"
#include "common/adaptive_duration.h"

using namespace aoc2026::day2;

int main()
{
	SetConsoleOutputCP(CP_UTF8);

	std::ifstream i("input.txt");
	puzzle_input input;
	i >> input;

	{
		const auto start = std::chrono::high_resolution_clock::now();
		const auto part1_result = part1(input);
		const auto stop = std::chrono::high_resolution_clock::now();
		std::println("Part 1: {} in {}", part1_result, adaptive_duration{stop - start});
	}

	{
		const auto start = std::chrono::high_resolution_clock::now();
		const auto part2_result = part2(input);
		const auto stop = std::chrono::high_resolution_clock::now();
		std::println("Part 2: {} in {}", part2_result, adaptive_duration{stop - start});
	}
}
