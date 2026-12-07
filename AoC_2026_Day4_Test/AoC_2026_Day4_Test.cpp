#include "CppUnitTest.h"

#include "AoC_2026_Day4/AoC_2026_Day4.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std::literals::string_view_literals;

namespace aoc2026::day4::test
{
	const std::string_view test_input_1 = "rgbrgbrgbr"sv;
	const std::string_view test_input_2 = "?rv"sv;
	const std::string_view test_input_3 = "o??v???y"sv;
	const std::string_view test_input_4 = "??bg?v??"sv;
	const std::string_view test_input_5 = "??b?????"sv;
	const std::string_view test_input_6 = "???"sv;

	const int64_t expected_test_output_1 = 3;
	const int64_t expected_test_output_2 = 2;
	const int64_t expected_test_output_3 = 5;
	const int64_t expected_test_output_4 = 4;
	const int64_t expected_test_output_5 = 1;
	const int64_t expected_test_output_6 = 1;

	const std::string_view test_input_7 =
R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)"sv;

	const int64_t expected_test_output_7 = 16;

	const std::string_view test_input_8 =
R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r)"sv;

	const int64_t expected_test_output_8 = 16;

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
	};

	TEST_CLASS(Part2)
	{
		TEST_METHOD(Example8)
		{
			puzzle_input input;
			std::ispanstream(test_input_8) >> input;
			Assert::AreEqual(expected_test_output_8, part2(input));
		}
	};
}
