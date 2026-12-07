#pragma once

import std;

template<typename R, typename T>
concept range_of = std::ranges::range<R> && std::same_as<std::ranges::range_value_t<R>, T>;

template<typename R, typename T>
concept forward_range_of = std::ranges::forward_range<R> && range_of<R, T>;

template<typename R, typename T>
concept random_access_range_of = std::ranges::random_access_range<R> && range_of<R, T>;

template<typename R, typename T>
concept contiguous_range_of = std::ranges::contiguous_range<R> && range_of<R, T>;

template<std::ranges::input_range Rng, typename F, typename P = std::identity>
	requires std::indirect_unary_predicate<F, std::projected<std::ranges::iterator_t<Rng>, P>>
auto find_val_if(Rng&& rng, F pred, P proj = P{})
{
	return *std::ranges::find_if(begin(rng), end(rng), std::move(pred), std::move(proj));
}

auto index_of(std::ranges::input_range auto&& rng, const auto& value)
{
	return std::ranges::distance(rng | std::ranges::views::take_while([&value](auto&& v) { return v != value; }));
}

template<std::ranges::input_range Rng, typename F>
	requires std::indirect_unary_predicate<F, std::ranges::iterator_t<Rng>>
auto index_of_if(Rng&& rng, F pred)
{
	return std::ranges::distance(rng | std::ranges::views::take_while(std::not_fn(std::move(pred))));
}

namespace views {

	auto enumerate_2d =
		std::views::enumerate |
		std::views::transform([](auto&& row_pair) {
		auto&& [y, row] = row_pair;
		return row
			| std::views::enumerate
			| std::views::transform([y](auto&& col_pair) {
			auto&& [x, v] = col_pair;
			return std::pair{ std::pair{ y, x }, v };
				});
			})
		| std::views::join;

	// Yields every pair (a, b) of distinct elements where a precedes b.
	// Owns a copy of the base range and produces pairs with a custom iterator,
	// so no intermediate view temporaries are created (and thus none dangle).
	template <std::ranges::forward_range V>
		requires std::ranges::view<V>
	class combinations_2_view : public std::ranges::view_interface<combinations_2_view<V>> {
		V base_{};

		template <bool Const>
		class iterator {
			using Base = std::conditional_t<Const, const V, V>;
			using BaseIter = std::ranges::iterator_t<Base>;
			using BaseSent = std::ranges::sentinel_t<Base>;

			BaseIter first_{};
			BaseIter second_{};
			BaseSent end_{};

			friend class combinations_2_view;
			friend class iterator<!Const>;

			constexpr iterator(BaseIter first, BaseSent end)
				: first_(first), second_(first), end_(end) {
				if (first_ != end_) {
					++second_;
					if (second_ == end_) {
						first_ = second_; // Empty combination set when base has < 2 elements
					}
				}
			}

		public:
			using iterator_concept = std::forward_iterator_tag;
			using iterator_category = std::forward_iterator_tag;
			using value_type = std::tuple<std::ranges::range_value_t<Base>,
				std::ranges::range_value_t<Base>>;
			using difference_type = std::ranges::range_difference_t<Base>;

			iterator() = default;

			// Allow implicit conversion from non-const iterator to const_iterator
			constexpr iterator(iterator<!Const> other)
				requires Const&& std::convertible_to<std::ranges::iterator_t<V>, BaseIter>
			&& std::convertible_to<std::ranges::sentinel_t<V>, BaseSent>
				: first_(std::move(other.first_)),
				second_(std::move(other.second_)),
				end_(std::move(other.end_)) {}

			constexpr auto operator*() const {
				using Ref = std::ranges::range_reference_t<Base>;
				return std::tuple<Ref, Ref>{*first_, * second_};
			}

			constexpr iterator& operator++() {
				++second_;
				if (second_ == end_) {
					++first_;
					second_ = std::ranges::next(first_, 1, end_);
					if (second_ == end_) {
						first_ = second_; // Reached the end
					}
				}
				return *this;
			}

			constexpr iterator operator++(int) {
				auto tmp = *this;
				++(*this);
				return tmp;
			}

			constexpr bool operator==(const iterator& other) const {
				return first_ == other.first_ && second_ == other.second_;
			}

			constexpr bool operator==(std::default_sentinel_t) const {
				return first_ == end_;
			}
		};

	public:
		combinations_2_view() = default;

		constexpr explicit combinations_2_view(V base)
			: base_(std::move(base)) {}

		constexpr V base() const& requires std::copy_constructible<V> { return base_; }
		constexpr V base()&& { return std::move(base_); }

		// Non-const begin/end (supports filter_view and other non-const-iterable views)
		constexpr auto begin() {
			return iterator<false>{std::ranges::begin(base_), std::ranges::end(base_)};
		}

		constexpr auto end() {
			return std::default_sentinel;
		}

		// Const begin/end (enabled automatically when V is const-iterable)
		constexpr auto begin() const requires std::ranges::forward_range<const V> {
			return iterator<true>{std::ranges::begin(base_), std::ranges::end(base_)};
		}

		constexpr auto end() const requires std::ranges::forward_range<const V> {
			return std::default_sentinel;
		}

		// O(1) size() provided automatically when V is a sized_range
		constexpr auto size() requires std::ranges::sized_range<V> {
			const auto n = std::ranges::size(base_);
			return n < 2 ? decltype(n){0} : n * (n - 1) / 2;
		}

		constexpr auto size() const requires std::ranges::sized_range<const V> {
			const auto n = std::ranges::size(base_);
			return n < 2 ? decltype(n){0} : n * (n - 1) / 2;
		}
	};

	template <class R>
	combinations_2_view(R&&) -> combinations_2_view<std::views::all_t<R>>;

	struct combinations_2_fn : std::ranges::range_adaptor_closure<combinations_2_fn> {
		template <std::ranges::viewable_range R>
			requires std::ranges::forward_range<R>
		constexpr auto operator()(R&& r) const {
			return combinations_2_view{ std::views::all(std::forward<R>(r)) };
		}
	};

	inline constexpr combinations_2_fn combinations_2{};

} // namespace views

namespace std::ranges {

	template <class V>
	inline constexpr bool enable_borrowed_range<::views::combinations_2_view<V>> =
		enable_borrowed_range<V>;

} // namespace std::ranges
