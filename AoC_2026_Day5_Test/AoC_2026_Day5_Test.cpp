#include "CppUnitTest.h"

#include "AoC_2026_Day5/AoC_2026_Day5.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std::literals::string_view_literals;

namespace aoc2026::day5::test
{
	const std::string_view test_input_1 = "[9] [*9] [/2] [1->9] [oct] [bksp]"sv;
	const int64_t expected_test_output_1 = 4268;
	const int64_t expected_test_output_2 = 35332647;

	TEST_CLASS(Part1)
	{
	public:
		TEST_METHOD(Example1)
		{
			puzzle_input input;
			std::ispanstream(test_input_1) >> input;
			Assert::AreEqual(expected_test_output_1, part1(input));
		}
	};

	TEST_CLASS(Part2)
	{
		TEST_METHOD(Example2)
		{
			puzzle_input input;
			std::ispanstream(test_input_1) >> input;
			Assert::AreEqual(expected_test_output_2, part2(input));
		}
	};
}
