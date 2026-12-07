#pragma once

import std;

// A duration that formats in the most readable unit: μs below 1ms, ms below 1s, s above.
struct adaptive_duration
{
	std::chrono::nanoseconds value;

	template<typename D>
	constexpr explicit adaptive_duration(D&& d)
		: value(std::chrono::duration_cast<std::chrono::nanoseconds>(std::forward<D>(d)))
	{}
};

template<>
struct std::formatter<adaptive_duration>
{
	constexpr auto parse(std::format_parse_context& ctx) const
	{
		return ctx.begin();
	}

	template<typename FormatContext>
	auto format(const adaptive_duration& v, FormatContext& ctx) const
	{
		const auto seconds = std::chrono::duration<double>(v.value).count();
		if (seconds >= 1.0)
			return std::format_to(ctx.out(), "{:.3f}s", seconds);

		const auto millis = std::chrono::duration<double, std::milli>(v.value).count();
		if (millis >= 1.0)
			return std::format_to(ctx.out(), "{:.3f}ms", millis);

		return std::format_to(ctx.out(), "{:.3f}μs", std::chrono::duration<double, std::micro>(v.value).count());
	}
};
