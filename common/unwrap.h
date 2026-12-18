#pragma once

import std;

// -----------------------------------------------------------------------------
// Unwrap type traits
// -----------------------------------------------------------------------------

template<typename T>
struct unwrap_result
{
	using type = T;
};

template<typename T>
struct unwrap_result<T&>
{
	using type = typename unwrap_result<T>::type;
};

template<typename T>
using unwrap_result_t = typename unwrap_result<T>::type;

template<typename T>
concept needs_unwrap = !std::same_as<std::remove_cvref_t<T>, unwrap_result_t<std::remove_cvref_t<T>>>;

// -----------------------------------------------------------------------------
// Customization point struct (immune to header include order)
// -----------------------------------------------------------------------------

template<typename T>
struct unwrapper
{
	template<typename U>
	static constexpr decltype(auto) apply(U&& u) noexcept
	{
		return std::forward<U>(u);
	}
};

struct unwrap_fn
{
	template<typename T>
	constexpr decltype(auto) operator()(T&& t) const
	{
		return unwrapper<std::remove_cvref_t<T>>::apply(std::forward<T>(t));
	}
};

inline constexpr unwrap_fn unwrap{};

// -----------------------------------------------------------------------------
// Standard library container specializations
// -----------------------------------------------------------------------------

template<typename T, typename U>
struct unwrap_result<std::pair<T, U>>
{
	using type = std::pair<unwrap_result_t<T>, unwrap_result_t<U>>;
};

template<typename T, typename U>
	requires needs_unwrap<std::pair<T, U>>
struct unwrapper<std::pair<T, U>>
{
	template<typename Pair>
	static auto apply(Pair&& p) -> unwrap_result_t<std::pair<T, U>>
	{
		return {
			unwrap(std::forward_like<Pair>(p.first)),
			unwrap(std::forward_like<Pair>(p.second))
		};
	}
};

template<typename T, typename Alloc>
struct unwrap_result<std::vector<T, Alloc>>
{
	using elem_t = unwrap_result_t<T>;
	using alloc_t = typename std::allocator_traits<Alloc>::template rebind_alloc<elem_t>;
	using type = std::vector<elem_t, alloc_t>;
};

template<typename T, typename Alloc>
	requires needs_unwrap<std::vector<T, Alloc>>
struct unwrapper<std::vector<T, Alloc>>
{
	template<typename Vec>
	static auto apply(Vec&& v) -> unwrap_result_t<std::vector<T, Alloc>>
	{
		if constexpr (std::is_rvalue_reference_v<Vec&&>)
		{
			return std::forward<Vec>(v)
				| std::views::as_rvalue
				| std::views::transform([](auto&& elem) { return unwrap(std::move(elem)); })
				| std::ranges::to<unwrap_result_t<std::vector<T, Alloc>>>();
		}
		else
		{
			return v
				| std::views::transform([](const auto& elem) { return unwrap(elem); })
				| std::ranges::to<unwrap_result_t<std::vector<T, Alloc>>>();
		}
	}
};

template<typename T, std::size_t count>
struct unwrap_result<std::array<T, count>>
{
	using type = std::array<unwrap_result_t<T>, count>;
};

template<typename T, std::size_t count>
	requires needs_unwrap<std::array<T, count>>
struct unwrapper<std::array<T, count>>
{
	template<typename Arr>
	static auto apply(Arr&& a) -> unwrap_result_t<std::array<T, count>>
	{
#if defined(__cpp_structured_bindings) && __cpp_structured_bindings >= 202411L
		auto&& [...elems] = std::forward<Arr>(a);
		return { unwrap(std::forward_like<Arr>(elems))... };
#else
		return[&]<std::size_t... Is>(std::index_sequence<Is...>) {
			return unwrap_result_t<std::array<T, count>>{
				unwrap(std::forward_like<Arr>(a[Is]))...
			};
		}(std::make_index_sequence<count>{});
#endif
	}
};

template<typename T>
struct unwrap_result<std::optional<T>>
{
	using type = std::optional<unwrap_result_t<T>>;
};

template<typename T>
	requires needs_unwrap<std::optional<T>>
struct unwrapper<std::optional<T>>
{
	template<typename Opt>
	static auto apply(Opt&& opt) -> unwrap_result_t<std::optional<T>>
	{
		if (opt.has_value())
		{
			return unwrap(std::forward_like<Opt>(*opt));
		}
		return std::nullopt;
	}
};
