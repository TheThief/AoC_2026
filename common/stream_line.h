#pragma once

import std;

#include "stream_utils.h"
#include "unwrap.h"

// -----------------------------------------------------------------------------
// line<T> wrapper
// -----------------------------------------------------------------------------

template<typename T>
struct line
{
	T value;

	friend std::istream& operator>>(std::istream& is, line& l)
	{
		std::string line_string;
		if (!std::getline(is, line_string))
			return is;

		std::ispanstream ss(line_string);
		ss >> l.value >> std::ws;
		if (!ss.eof()) // failed to parse entire line
		{
			is.setstate(std::ios_base::failbit);
		}

		return is;
	}

	template<typename Self>
	operator unwrap_result_t<T>(this Self&& self)
	{
		return unwrap(std::forward_like<Self>(self.value));
	}

	bool operator==(const line<T>&) const = default;
};

template<typename T>
struct unwrap_result<line<T>>
{
	using type = unwrap_result_t<T>;
};

template<typename T>
struct unwrapper<line<T>>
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
// Fast-path specialization for raw lines
// -----------------------------------------------------------------------------

template<>
struct line<std::string>
{
	std::string value;

	friend std::istream& operator>>(std::istream& is, line& l)
	{
		std::getline(is, l.value);
		return is;
	}

	template<typename Self>
	operator unwrap_result_t<std::string>(this Self&& self)
	{
		return unwrap(std::forward_like<Self>(self.value));
	}

	bool operator==(const line<std::string>&) const = default;
};

// -----------------------------------------------------------------------------
// Specialization for blank-line-delimited optional values
// -----------------------------------------------------------------------------

template<typename T>
struct line<std::optional<T>>
{
	std::optional<T> value;

	friend std::istream& operator>>(std::istream& is, line& l)
	{
		std::string line_string;
		if (!std::getline(is, line_string))
			return is;

		if (!line_string.empty())
		{
			std::ispanstream ss(line_string);
			T value;
			if (ss >> value)
			{
				l.value = std::move(value);
				ss >> std::ws;
				if (!ss.eof()) // failed to parse entire line
				{
					is.setstate(std::ios_base::failbit);
				}
			}
			else
			{
				l.value = std::nullopt;
				is.setstate(std::ios_base::failbit);
			}
		}
		else
		{
			l.value = std::nullopt;
		}

		return is;
	}

	template<typename Self>
	operator unwrap_result_t<std::optional<T>>(this Self&& self)
	{
		return unwrap(std::forward_like<Self>(self.value));
	}

	bool operator==(const line<std::optional<T>>&) const = default;
};
