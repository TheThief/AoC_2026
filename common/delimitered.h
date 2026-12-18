#pragma once

import std;

#include "stream_required.h"
#include "unwrap.h"

// -----------------------------------------------------------------------------
// Wrapper structs
// -----------------------------------------------------------------------------

template<typename T, char sep>
struct delimitered_value
{
	T value;

	template<typename Self>
	operator unwrap_result_t<T>(this Self&& self)
	{
		return unwrap(std::forward_like<Self>(self.value));
	}
};

template<typename T, char sep>
struct delimitered_container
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

template<typename T, char sep>
struct unwrap_result<delimitered_value<T, sep>>
{
	using type = unwrap_result_t<T>;
};

template<typename T, char sep>
struct unwrapper<delimitered_value<T, sep>>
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

template<typename T, char sep>
struct unwrap_result<delimitered_container<T, sep>>
{
	using type = unwrap_result_t<T>;
};

template<typename T, char sep>
struct unwrapper<delimitered_container<T, sep>>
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

template<typename T, char sep>
std::istream& operator>>(std::istream& in, delimitered_value<T, sep>& t)
{
	if (!(in >> t.value)) // if we failed to read the value
		return in;          // return failure state
	if (in.peek() == sep) // if next character is the separator
		in.ignore();        // extract it from the stream and we're done
	else                  // if the next character is anything else
		in.clear();        // clear the EOF state, read was successful
	return in;
}

template<char sep>
std::istream& operator>>(std::istream& in, delimitered_value<std::string, sep>& t)
{
	std::getline(in, t.value, sep);
	return in;
}

template<typename T, typename U, char sep>
std::istream& operator>>(std::istream& in, delimitered_container<std::pair<T, U>, sep>& t)
{
	// slight difference here:
	// getline potentially doesn't consume sep if there isn't one in the input,
	// in which case we don't fail until we try to read second value
	if constexpr (std::same_as<T, std::string>)
	{
		in >> std::ws;
		std::getline(in, t.value.first, sep);
	}
	else
	{
		in >> t.value.first >> required{ sep };
	}
	in >> t.value.second;

	return in;
}

template<typename T, char sep, typename Alloc = std::allocator<T>>
std::istream& operator>>(std::istream& is, delimitered_container<std::vector<T, Alloc>, sep>& t)
{
	t.value.clear();
	while (true)
	{
		auto pos = is.tellg();
		std::stringbuf next;
		if (!is.get(next, sep)) // if we failed to read the value
		{
			return is;          // return failure state (stream may not be in a consistent state, can't rewind)
		}
		std::istream is2(&next);
		T value;
		if (!(is2 >> value))   // if we failed to read the value
		{
			is.seekg(pos);
			is.setf(std::ios_base::failbit);
			return is;          // return failure state
		}
		t.value.push_back(std::move(value));
		is2 >> std::ws;
		if (is2.eof())         // if next character matches the separator
		{
			if (is.eof())
				break;
			is.ignore();        // extract it from the stream and loop round
			continue;
		}
		else                   // if the next character is anything else
		{
			is.clear();         // clear the EOF state, read was successful
			is.seekg(pos + is2.tellg());
			break;
		}
	}
	return is;
}

template<typename T, std::size_t count, char sep>
std::istream& operator>>(std::istream& is, delimitered_container<std::array<T, count>, sep>& t)
{
	for (std::size_t i = 0; i < count; ++i)
	{
		auto pos = is.tellg();
		std::stringbuf next;
		if (!is.get(next, sep)) // if we failed to read the value
		{
			return is;           // return failure state (stream may not be in a consistent state, can't rewind)
		}
		std::istream is2(&next);
		T value;
		if (!(is2 >> value))    // if we failed to read the value
		{
			is.seekg(pos);
			is.setf(std::ios_base::failbit);
			return is;           // return failure state
		}
		t.value[i] = std::move(value);
		is2 >> std::ws;
		if (is2.eof())          // if next character matches the separator
		{
			if (!is.eof())
				is.ignore();     // extract it from the stream and loop round
			continue;
		}
		else                    // if the next character is anything else
		{
			is.clear();          // clear the EOF state, read was successful
			is.seekg(pos + is2.tellg());
			break;
		}
	}
	return is;
}

// -----------------------------------------------------------------------------
// Convenience aliases
// -----------------------------------------------------------------------------

template<typename T>
using comma_separated = delimitered_value<T, ','>;

template<typename T, typename U, char sep = ','>
using delimitered_pair = delimitered_container<std::pair<T, U>, sep>;

template<typename T, char sep = ',', typename Alloc = std::allocator<T>>
using delimitered_vector = delimitered_container<std::vector<T, Alloc>, sep>;

template<typename T, std::size_t count, char sep = ','>
using delimitered_array = delimitered_container<std::array<T, count>, sep>;
