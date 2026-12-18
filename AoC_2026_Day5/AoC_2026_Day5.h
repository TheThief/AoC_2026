#pragma once

#include "common/stream_line.h"
#include "common/quoted.h"
#include "common/parse.h"

import std;

namespace aoc2026::day5
{
	struct button
	{
		button(std::string_view token)
		{
			if (token == "oct")
			{
				type = effect::to_octal;
			}
			else if (token == "bksp")
			{
				type = effect::backspace;
			}
			else if (token[0] == '*')
			{
				type = effect::multiply;
				a = parse<uint8_t>(token.substr(1));
			}
			else if (token[0] == '/')
			{
				type = effect::divide;
				a = parse<uint8_t>(token.substr(1));
			}
			else if (token.find("->") != std::string_view::npos)
			{
				type = effect::replace;
				a = parse<uint8_t>(token.substr(0, token.find("->")));
				b = parse<uint8_t>(token.substr(token.find("->") + 2));
			}
			else
			{
				type = effect::append;
				a = parse<uint8_t>(token);
			}
		}

		enum class effect : std::uint8_t
		{
			append,
			multiply,
			divide,
			replace,
			to_octal,
			backspace
		};

		effect type;
		uint8_t a = 0; // digit for append/multiply/divide, source digit for replace
		uint8_t b = 0; // target digit for replace
	};

	struct puzzle_input
	{
		std::vector<button> buttons;

		friend std::istream& operator>>(std::istream& is, puzzle_input& input)
		{
			input.buttons = std::ranges::istream_view<quoted_string<'[', ']'>>(is)
				| std::views::transform(unwrap)
				| std::ranges::to<std::vector<button>>();
			return is;
		}
	};

	auto apply = [](std::int64_t value, const button& btn) -> std::int64_t
	{
		std::int64_t result = value;
		switch (btn.type)
		{
		case button::effect::append:
			result = value == 0 ? btn.a : value * 10 + btn.a;
			break;
		case button::effect::multiply:
			result = value * btn.a;
			break;
		case button::effect::divide:
			result = value / btn.a;
			break;
		case button::effect::replace:
		{
			std::string s = std::to_string(value);
			std::ranges::replace(s, '0' + btn.a, '0' + btn.b);
			result = std::stoll(s);
			break;
		}
		case button::effect::to_octal:
			result = std::stoll(std::format("{:o}", value));
			break;
		case button::effect::backspace:
			result = value / 10;
			break;
		}
		// part 2 has an explicit 9999 limit, but part 1 can't go above 999 so it's safe to limit both
		return result > 9999 ? value : result;
	};

	std::int64_t part1(const puzzle_input& input)
	{
		std::set<std::int64_t> visited = { 0 };

		std::vector<std::int64_t> frontier = { 0 };
		std::vector<std::int64_t> next_frontier;
		for (std::size_t depth = 3; !frontier.empty() && depth > 0; --depth)
		{
			for (const auto& current : frontier)
			{
				for (const auto& btn : input.buttons)
				{
					const auto nv = apply(current, btn);
					const auto [it, inserted] = visited.insert(nv);
					if (inserted && depth != 1)
						next_frontier.push_back(nv);
				}
			}
			std::swap(next_frontier, frontier);
			next_frontier.clear();
		}

		return std::ranges::fold_left(visited, std::int64_t{ 0 }, std::plus<>{});
	}

	std::int64_t part2(const puzzle_input& input)
	{
		std::set<std::int64_t> visited = { 0 };
		std::vector<std::int64_t> stack = { 0 };
		while (!stack.empty())
		{
			std::int64_t current = stack.back();
			stack.pop_back();
			for (const auto& btn : input.buttons)
			{
				const auto nv = apply(current, btn);
				if (visited.insert(nv).second)
					stack.push_back(nv);
			}
		}

		return std::ranges::fold_left(visited, std::int64_t{ 0 }, std::plus<>{});
	}
}
