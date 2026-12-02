#include "CppUnitTest.h"

#include "AoC_2026_Day2/AoC_2026_Day2.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std::literals::string_view_literals;

namespace aoc2026::day2::test
{
	const std::string_view test_input_1 = "obbvb"sv;
	const std::string_view test_input_2 = "roygbv"sv;
	const std::string_view test_input_3 = "vbgyor"sv;
	const std::string_view test_input_4 = "vvvvvv"sv;

	const int64_t expected_test_output_1 = 16;
	const int64_t expected_test_output_2 = 11;
	const int64_t expected_test_output_3 = 30;
	const int64_t expected_test_output_4 = 35;

	const std::string_view test_input_5 = "rybryb"sv;
	const std::string_view test_input_6 = "vrvbvg"sv;
	const std::string_view test_input_7 = "groovyyoyo"sv;
	const std::string_view test_input_8 = "roygbvroygbvroygbv"sv;

	const int64_t expected_test_output_5 = 32;
	const int64_t expected_test_output_6 = 33;
	const int64_t expected_test_output_7 = 55;
	const int64_t expected_test_output_8 = 103;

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
	};

	TEST_CLASS(Part2)
	{
	public:
		TEST_METHOD(Example5)
		{
			puzzle_input input;
			std::ispanstream(test_input_5) >> input;
			Assert::AreEqual(expected_test_output_5, part2(input));
		}

		TEST_METHOD(Example6)
		{
			puzzle_input input;
			std::ispanstream(test_input_6) >> input;
			Assert::AreEqual(expected_test_output_6, part2(input));
		}

		TEST_METHOD(Example7)
		{
			puzzle_input input;
			std::ispanstream(test_input_7) >> input;
			Assert::AreEqual(expected_test_output_7, part2(input));
		}

		TEST_METHOD(Example8)
		{
			puzzle_input input;
			std::ispanstream(test_input_8) >> input;
			Assert::AreEqual(expected_test_output_8, part2(input));
		}
	};
}
