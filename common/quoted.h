#pragma once

import std;

#include "stream_required.h"
#include "unwrap.h"

// -----------------------------------------------------------------------------
// Wrapper structs
// -----------------------------------------------------------------------------

template<typename T, char start = '"', char end = start>
struct quoted_value
{
	T value;

	template<typename Self>
	operator unwrap_result_t<T>(this Self&& self)
	{
		return unwrap(std::forward_like<Self>(self.value));
	}
};

// -----------------------------------------------------------------------------
// Unwrap customisations
// -----------------------------------------------------------------------------

template<typename T, char start, char end>
struct unwrap_result<quoted_value<T, start, end>>
{
	using type = unwrap_result_t<T>;
};

template<typename T, char start, char end>
struct unwrapper<quoted_value<T, start, end>>
{
	template<typename Self>
	static decltype(auto) apply(Self&& t)
	{
		if constexpr (std::is_rvalue_reference_v<Self&&>)
			return unwrap_result_t<T>(unwrap(std::move(t.value)));
		else
			return unwrap(t.value);
	}
};

// -----------------------------------------------------------------------------
// Stream extraction operators
// -----------------------------------------------------------------------------

template<typename T, char start, char end>
std::istream& operator>>(std::istream& in, quoted_value<T, start, end>& t)
{
	if (!(in >> required{ start })) // read starting quote
		return in;                   // if we failed, return failure state
	if (!(in >> t.value))           // read the value
		return in;                   // if we failed, return failure state
	if (!(in >> required{ end }))   // read ending quote
		return in;                   // if we failed, return failure state
	return in;
}

template<char start, char end>
std::istream& operator>>(std::istream& in, quoted_value<std::string, start, end>& t)
{
	if (!(in >> required{ start })) // read starting quote
		return in;                   // if we failed, return failure state
	std::getline(in, t.value, end); // read until ending quote
	return in;
}

template<typename T, char start, char end>
std::istream& operator>>(std::istream& in, quoted_value<T&, start, end>&& t)
{
	if (!(in >> required{ start })) // read starting quote
		return in;                   // if we failed, return failure state
	if (!(in >> t.value))           // read the value
		return in;                   // if we failed, return failure state
	if (!(in >> required{ end }))   // read ending quote
		return in;                   // if we failed, return failure state
	return in;
}

template<char start, char end>
std::istream& operator>>(std::istream& in, quoted_value<std::string&, start, end>&& t)
{
	if (!(in >> required{ start })) // read starting quote
		return in;                   // if we failed, return failure state
	std::getline(in, t.value, end); // read until ending quote
	return in;
}

// -----------------------------------------------------------------------------
// Convenience aliases
// -----------------------------------------------------------------------------

template<char start = '"', char end = start>
using quoted_string = quoted_value<std::string, start, end>;
