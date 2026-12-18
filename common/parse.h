#pragma once

import std;

template <std::integral T = int>
T parse(std::string_view sv, int base = 10)
{
	T value;
	auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value, base);

	if (ec == std::errc::result_out_of_range) {
		throw std::out_of_range("Integer value out of range");
	}
	if (ec != std::errc{} || ptr != sv.data() + sv.size()) {
		throw std::invalid_argument("Invalid integer format");
	}

	return value;
}
