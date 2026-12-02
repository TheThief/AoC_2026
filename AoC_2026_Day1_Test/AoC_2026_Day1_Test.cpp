#include "CppUnitTest.h"

#include "AoC_2026_Day1/AoC_2026_Day1.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std::literals::string_view_literals;

namespace aoc2026::day1::test
{
	const std::string_view test_input_1 =
R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)"sv;

	const std::string_view test_input_2 = test_input_1;

	const int64_t expected_test_output_1 = 186276;
	const int64_t expected_test_output_2 = 193050;

	TEST_CLASS(Test)
	{
	public:
		TEST_METHOD(Part1)
		{
			puzzle_input input;
			std::ispanstream(test_input_1) >> input;
			Assert::AreEqual(expected_test_output_1, part1(input));
		}

		TEST_METHOD(Part2)
		{
			puzzle_input input;
			std::ispanstream(test_input_2) >> input;
			Assert::AreEqual(expected_test_output_2, part2(input));
		}
	};
}
