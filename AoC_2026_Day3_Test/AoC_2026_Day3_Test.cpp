#include "CppUnitTest.h"

#include "AoC_2026_Day3/AoC_2026_Day3.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std::literals::string_view_literals;

namespace aoc2026::day3::test
{
	const std::string_view test_input_1 =
R"(#...#
.....
.....
.....
#...#)"sv;

	const std::string_view test_input_2 =
R"(.#..#
.....
.....
.#..#
.....)"sv;

	const std::string_view test_input_3 =
R"(.....
.....
.##..
.##..
.....)"sv;

	const std::string_view test_input_4 =
R"(#.###
.##.#
##.##
.#.#.
.##.#)"sv;

	const std::string_view test_input_5 =
R"(#..#
.##.
.##.
#..#)"sv;

	const std::string_view test_input_6 =
R"(#...#
.....
..#.#
.....
#.#.#)"sv;

	const std::string_view test_input_7 =
R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)"sv;

	const std::string_view test_input_8 =
R"(.##..
.##.#
.....
#.##.
..##.)"sv;

	const std::string_view test_input_9 =
R"(#.#.#
.....
#.#.#
.....
#.#.#)"sv;

	const std::string_view test_input_10 =
R"(#####
#####
#####
#####
#####)"sv;

	const int64_t expected_test_output_1 = 1;
	const int64_t expected_test_output_2 = 1;
	const int64_t expected_test_output_3 = 1;
	const int64_t expected_test_output_4 = 1;
	const int64_t expected_test_output_5 = 2;
	const int64_t expected_test_output_6 = 2;
	const int64_t expected_test_output_7 = 2;
	const int64_t expected_test_output_8 = 2;
	const int64_t expected_test_output_9 = 5;
	const int64_t expected_test_output_10 = 30;

	const std::string_view test_input_11 =
R"(#...#
.....
.....
.....
#...#)"sv;

	const std::string_view test_input_12 =
R"(.#...
....#
.....
#....
...#.)"sv;

	const std::string_view test_input_13 =
R"(..#..
.....
#...#
.....
..#..)"sv;

	const std::string_view test_input_14 =
R"(....#..
.......
#......
.......
......#
.......
..#....)"sv;

	const std::string_view test_input_15 =
R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)"sv;

	const std::string_view test_input_16 =
R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)"sv;

	const std::string_view test_input_17 =
R"(#.###
.##.#
##.##
.#.#.
.##.#)"sv;

	const std::string_view test_input_18 =
R"(#######
#######
#######
#######
#######
#######
#######)"sv;

	const int64_t expected_test_output_11 = 1;
	const int64_t expected_test_output_12 = 1;
	const int64_t expected_test_output_13 = 1;
	const int64_t expected_test_output_14 = 1;
	const int64_t expected_test_output_15 = 6;
	const int64_t expected_test_output_16 = 6;
	const int64_t expected_test_output_17 = 5;
	const int64_t expected_test_output_18 = 196;

	TEST_CLASS(Part1)
	{
	public:
		TEST_METHOD(Example1)
		{
			puzzle_input input;
			std::ispanstream(test_input_1) >> input;
			Assert::AreEqual(expected_test_output_1, part1(input));
		}

		TEST_METHOD(Example2)
		{
			puzzle_input input;
			std::ispanstream(test_input_2) >> input;
			Assert::AreEqual(expected_test_output_2, part1(input));
		}

		TEST_METHOD(Example3)
		{
			puzzle_input input;
			std::ispanstream(test_input_3) >> input;
			Assert::AreEqual(expected_test_output_3, part1(input));
		}

		TEST_METHOD(Example4)
		{
			puzzle_input input;
			std::ispanstream(test_input_4) >> input;
			Assert::AreEqual(expected_test_output_4, part1(input));
		}

		TEST_METHOD(Example5)
		{
			puzzle_input input;
			std::ispanstream(test_input_5) >> input;
			Assert::AreEqual(expected_test_output_5, part1(input));
		}

		TEST_METHOD(Example6)
		{
			puzzle_input input;
			std::ispanstream(test_input_6) >> input;
			Assert::AreEqual(expected_test_output_6, part1(input));
		}

		TEST_METHOD(Example7)
		{
			puzzle_input input;
			std::ispanstream(test_input_7) >> input;
			Assert::AreEqual(expected_test_output_7, part1(input));
		}

		TEST_METHOD(Example8)
		{
			puzzle_input input;
			std::ispanstream(test_input_8) >> input;
			Assert::AreEqual(expected_test_output_8, part1(input));
		}

		TEST_METHOD(Example9)
		{
			puzzle_input input;
			std::ispanstream(test_input_9) >> input;
			Assert::AreEqual(expected_test_output_9, part1(input));
		}

		TEST_METHOD(Example10)
		{
			puzzle_input input;
			std::ispanstream(test_input_10) >> input;
			Assert::AreEqual(expected_test_output_10, part1(input));
		}
	};

	TEST_CLASS(Part2)
	{
	public:
		TEST_METHOD(Example11)
		{
			puzzle_input input;
			std::ispanstream(test_input_11) >> input;
			Assert::AreEqual(expected_test_output_11, part2(input));
		}

		TEST_METHOD(Example12)
		{
			puzzle_input input;
			std::ispanstream(test_input_12) >> input;
			Assert::AreEqual(expected_test_output_12, part2(input));
		}

		TEST_METHOD(Example13)
		{
			puzzle_input input;
			std::ispanstream(test_input_13) >> input;
			Assert::AreEqual(expected_test_output_13, part2(input));
		}

		TEST_METHOD(Example14)
		{
			puzzle_input input;
			std::ispanstream(test_input_14) >> input;
			Assert::AreEqual(expected_test_output_14, part2(input));
		}

		TEST_METHOD(Example15)
		{
			puzzle_input input;
			std::ispanstream(test_input_15) >> input;
			Assert::AreEqual(expected_test_output_15, part2(input));
		}

		TEST_METHOD(Example16)
		{
			puzzle_input input;
			std::ispanstream(test_input_16) >> input;
			Assert::AreEqual(expected_test_output_16, part2(input));
		}

		TEST_METHOD(Example17)
		{
			puzzle_input input;
			std::ispanstream(test_input_17) >> input;
			Assert::AreEqual(expected_test_output_17, part2(input));
		}

		TEST_METHOD(Example18)
		{
			puzzle_input input;
			std::ispanstream(test_input_18) >> input;
			Assert::AreEqual(expected_test_output_18, part2(input));
		}
	};
}
