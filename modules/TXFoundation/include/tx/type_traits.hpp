// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXFoundation

#pragma once
#include "tx/basic_types.hpp"
#include <type_traits>
#include <concepts>
#include <iterator>
#include <tuple>
#include <utility>
#include <ranges>

namespace tx {

template <class>
inline constexpr bool false_v = false;

// #############################################
// $$$$$$$$$$$$$$$$ Type Traits $$$$$$$$$$$$$$$$
// #############################################

// Conditional Presence
// Also used for lambda place holders
struct Nothing {
	template <typename... Args>
	constexpr void operator()(Args&&...) const noexcept {}
};

struct Forwarder {
	template <class T>
	constexpr T&& operator()(T&& v) const noexcept { return std::forward<T>(v); }
};

template <auto V>
struct nttp_holder {
	using value_type = decltype(V);
	static constexpr auto value = V;

	constexpr operator value_type() const noexcept { return value; }
	constexpr value_type operator()() const noexcept { return value; }
};
template <auto V>
inline constexpr auto nttp_holder_v = V;

// propagate constness from type From to type To
template <class From, class To>
using const_propagate = std::conditional_t<
    std::is_const_v<std::remove_reference_t<From>>, const To, To>;

// Flawed
/**
 * *A rampant defiant of the C++ inheritance system.*
 * USE IN CAUTION. Don't touch this if you don't know what you are doing.
 * Allow any class to access the protected member of a class.
 * 
 * Usage:
 * ```cpp
 * static_cast<tx::protected_accessor<Parent, Consumer>*>(&parent)->protectedMember
 * ```
 */
template <class Parent, class Consumer>
struct protected_accessor : public Parent {
	friend Consumer;
};

template <class T, class Pred>
constexpr bool satisfies_v =
    std::is_invocable_r_v<bool, Pred, std::type_identity<T>> &&
    Pred{}(std::type_identity<T>{});
template <class Pred, class... Ts>
constexpr bool satisfies_all_v =
    (std::is_invocable_r_v<bool, Pred, std::type_identity<Ts>> && ...) &&
    (Pred{}(std::type_identity<Ts>{}) && ...);
template <class Pred, class... Ts>
constexpr bool satisfies_any_v =
    (std::is_invocable_r_v<bool, Pred, std::type_identity<Ts>> && ...) &&
    (Pred{}(std::type_identity<Ts>{}) || ...);

// ################ Type List ################
/**
 * Key Insights:
 * - **A type_list is still a type.**
 * - There can be multiple variadic template lists in partial specialization's
 *   template
 */

template <class... Args>
struct type_list_t {
	using type_list_tag = void;
	/**
	 * Usage:
	 * typename List::template apply_t<Template>
	 */
	template <template <class...> class Template>
	using apply_t = Template<Args...>;
	// *I've seen the future, and the future is lambda!*
	/**
	 * Usage:
	 * List::apply([]<class... Args>(tx::type_list_t<Args...>) { ... })
	 * 
	 * Doing this is also valid:
	 * []<class... Args>(tx::type_list_t<Args...>) { ... } (List{})
	 */
	template <class Func>
	static constexpr decltype(auto) apply(Func&& f) {
		return f(type_list_t{});
	}
};
// type_list
template <class T>
concept type_list = requires { typename T::type_list_tag; };

template <tx::type_list List>
struct type_list_count;
template <class... Args>
struct type_list_count<type_list_t<Args...>> {
	static constexpr size_t value = sizeof...(Args);
};
template <tx::type_list List>
constexpr size_t type_list_count_v = type_list_count<List>::value;

template <tx::type_list List>
    requires(type_list_count<List>::value > 0)
struct type_list_front;
template <class T, class... Args>
struct type_list_front<type_list_t<T, Args...>> {
	using type = T;
};
template <tx::type_list List>
using type_list_front_t = typename type_list_front<List>::type;

template <tx::type_list, class...>
struct type_list_append;
template <class... Args, class... Ts>
struct type_list_append<type_list_t<Args...>, Ts...> {
	using type = type_list_t<Args..., Ts...>;
};
template <tx::type_list, class...>
struct type_list_append_front;
template <class... Args, class... Ts>
struct type_list_append_front<type_list_t<Args...>, Ts...> {
	using type = type_list_t<Ts..., Args...>;
};
template <tx::type_list List, class... Ts>
using type_list_append_t = typename type_list_append<List, Ts...>::type;
template <tx::type_list List, class... Ts>
using type_list_append_front_t = typename type_list_append_front<List, Ts...>::type;

template <tx::type_list>
struct type_list_flatten;
template <>
struct type_list_flatten<type_list_t<>> {
	using type = type_list_t<>;
};
template <class... Args>
struct type_list_flatten<type_list_t<type_list_t<Args...>>> {
	using type = type_list_t<Args...>;
};
template <class... Args, tx::type_list... Others>
struct type_list_flatten<type_list_t<type_list_t<Args...>, Others...>> {
	using type = typename type_list_append_front<
	    typename type_list_flatten<type_list_t<Others...>>::type, Args...>::type;
};
template <tx::type_list List>
using type_list_flatten_t = typename type_list_flatten<List>::type;

template <tx::type_list... Lists>
struct type_list_combine {
	using type = typename type_list_flatten<type_list_t<Lists...>>::type;
};
template <tx::type_list... Lists>
using type_list_combine_t = typename type_list_combine<Lists...>::type;

template <tx::type_list List, size_t Begin, size_t End>
    requires(Begin <= End && End <= type_list_count<List>::value)
struct type_list_sublist;
template <size_t Begin, size_t End, class T, class... Args>
    requires(Begin > 0)
struct type_list_sublist<type_list_t<T, Args...>, Begin, End> {
	using type = typename type_list_sublist<type_list_t<Args...>, Begin - 1, End - 1>::type;
};
template <size_t End, class T, class... Args>
    requires(End > 0)
struct type_list_sublist<type_list_t<T, Args...>, 0, End> {
	using type = typename type_list_append_front<
	    typename type_list_sublist<type_list_t<Args...>, 0, End - 1>::type, T>::type;
};
template <class... Args>
struct type_list_sublist<type_list_t<Args...>, 0, 0> {
	using type = type_list_t<>;
};
template <tx::type_list List, size_t Begin, size_t End>
using type_list_sublist_t = typename type_list_sublist<List, Begin, End>::type;

template <tx::type_list List, size_t Index>
    requires(Index < type_list_count<List>::value)
struct type_list_at {
	using type = typename type_list_front<
	    typename type_list_sublist<
	        List, Index, Index + 1>::type>::type;
};
template <tx::type_list List, size_t Index>
using type_list_at_t = typename type_list_at<List, Index>::type;

template <tx::type_list List>
    requires(type_list_count<List>::value > 0)
struct type_list_back {
	using type = typename type_list_at<
	    List, type_list_count<List>::value - 1>::type;
};
template <tx::type_list List>
using type_list_back_t = typename type_list_back<List>::type;

template <tx::type_list List,
          template <class...> class Transformer, class... TransformerArgs>
using type_list_transform_t = decltype(List::apply(
    []<class... Args>(tx::type_list_t<Args...>) {
	    using transformed = tx::type_list_t<Transformer<Args, TransformerArgs...>...>;
	    if constexpr (
	        tx::type_list_count_v<List> != 0 &&
	        transformed::apply([]<class... TArgs>(tx::type_list_t<TArgs...>) {
		        return satisfies_all_v<
		            decltype([]<class T>(std::type_identity<T>) {
			            return requires { typename T::type; };
		            }),
		            TArgs...>;
	        })) {
		    return transformed::apply([]<class... TArgs>(tx::type_list_t<TArgs...>) {
			    return tx::type_list_t<typename TArgs::type...>{};
		    });
	    }
	    return transformed{};
    }));

template <tx::type_list List, template <class...> class Template>
using type_list_apply_t = typename List::template apply_t<Template>;

template <tx::type_list List>
struct type_list_homogeneous;
template <class T, class... O>
    requires(sizeof...(O) > 1)
struct type_list_homogeneous<tx::type_list_t<T, O...>> {
	using type = typename tx::type_list_homogeneous<
	    tx::type_list_t<O...>>::type;
	static constexpr bool value =
	    tx::type_list_homogeneous<tx::type_list_t<O...>>::value &&
	    std::same_as<T, type>;
};
template <class T, class O>
struct type_list_homogeneous<tx::type_list_t<T, O>> {
	using type = T;
	static constexpr bool value = std::same_as<T, O>;
};
template <>
struct type_list_homogeneous<tx::type_list_t<>> {
	using type = tx::Nothing;
	static constexpr bool value = true;
};
template <class T>
struct type_list_homogeneous<tx::type_list_t<T>> {
	using type = T;
	static constexpr bool value = true;
};
template <tx::type_list List>
inline constexpr bool type_list_homogeneous_v =
    tx::type_list_homogeneous<List>::value;
template <tx::type_list List>
using type_list_homogeneous_t =
    typename tx::type_list_homogeneous<List>::type;


// ################ Arg List ################

template <std::size_t Index, class... Args>
    requires(Index < sizeof...(Args))
constexpr decltype(auto) arg_list_at(Args&&... args) {
	return std::get<Index>(std::forward_as_tuple(std::forward<Args>(args)...));
}
template <class... Args>
constexpr decltype(auto) arg_list_front(Args&&... args) {
	return arg_list_at<0>(std::forward<Args>(args)...);
}
template <class... Args>
constexpr decltype(auto) arg_list_back(Args&&... args) {
	return arg_list_at<sizeof...(Args) - 1>(std::forward<Args>(args)...);
}

template <class... Args>
constexpr size_t arg_list_count(Args&&...) {
	return sizeof...(Args);
}

// ################ Argument Parsing ################
// > *Welcome to the darkest corner of TXLib.*
// Warning: This is completely a template abomination, use at your own risk.

// ================ Last Argument ================

namespace impl {
// determind the presence of last argument
template <class Pred, class... Args>
constexpr bool verify_last_arg_v = requires {
	requires tx::type_list_count_v<tx::type_list_t<Args...>> > 0;
	requires Pred {}
	(std::type_identity<tx::type_list_back_t<tx::type_list_t<Args...>>>{});
};

// acquire the type of the last argument
template <class Fallback, class Pred, class... Args>
using parse_last_arg_t = typename decltype([] {
	if constexpr (impl::verify_last_arg_v<Pred, Args...>)
		return std::type_identity<
		    tx::type_list_back_t<tx::type_list_t<Args...>>>{};
	else
		return std::type_identity<Fallback>{};
}())::type;

// acquire the type list containing the remaining arguments after extracting
// the last argument
template <class Pred, class... Args>
using forward_last_arg_remainder_t = decltype([] {
	using list = tx::type_list_t<Args...>;
	if constexpr (impl::verify_last_arg_v<Pred, Args...>)
		return tx::type_list_sublist_t<
		    list, 0, tx::type_list_count_v<list> - 1>{};
	else
		return list{};
}());
} // namespace impl







// ================ ######## ================
// **************** Concepts ****************
// ================ ######## ================

// turn type_traits into concepts
template <class T, template <class...> class Trait, class... Args>
concept satisfies_trait = Trait<T, Args...>::value;

template <class T, class Pred>
concept satisfies = satisfies_v<T, Pred>;
template <class Pred, class... Ts>
concept satisfies_all = satisfies_all_v<Pred, Ts...>;
template <class Pred, class... Ts>
concept satisfies_any = satisfies_any_v<Pred, Ts...>;


// is instantiatin of
template <typename T, template <typename...> class Template>
struct is_instantiation_of : std::false_type {};
template <template <typename...> class Template, typename... Args>
struct is_instantiation_of<Template<Args...>, Template> : std::true_type {};
template <typename T, template <typename...> class Template>
concept instantiation_of = is_instantiation_of<T, Template>::value;

// any_of
template <class T, class... Ts>
concept any_of = (std::same_as<T, Ts> || ...);

// numeric
template <class T>
concept numeric = (std::integral<T> || std::floating_point<T>) &&
                  !std::same_as<T, bool>;

// index
template <class T>
concept index = (std::integral<T>) && !std::same_as<T, bool>;

// byte_like
template <class T>
concept byte_like = sizeof(T) == 1 &&
                    (std::integral<T> || std::same_as<T, std::byte>);

// transparent
template <class T>
concept transparent = requires { typename T::is_transparent; };

template <class T, class ET>
concept array_type =
    std::is_array_v<std::remove_reference_t<T>> &&
    std::is_same_v<std::remove_extent_t<std::remove_reference_t<T>>, ET>;

template <class C>
concept indexable =
    std::ranges::random_access_range<C> ||
    (std::is_pointer_v<std::remove_cvref_t<C>> &&
	 !std::is_void_v<std::remove_pointer_t<std::remove_cvref_t<C>>>);

template <class C, class ET>
concept element_type = indexable<C> && requires(const C& t, size_t i) {
	requires std::same_as<std::remove_cvref_t<decltype(t[i])>, ET>;
};
// special arrays
template <class C>
concept index_array = indexable<C> && requires(const C& t, size_t i) {
	requires tx::index<std::remove_cvref_t<decltype(t[i])>>;
};

// std add on

// std::invocable with return type
template <class Func, class RetT, class... Args>
concept invocable_r = std::is_invocable_r_v<RetT, Func, Args...>;

// apply any predicate to a list of type list (chained with and)
template <class Pred, class... ArgLists>
concept type_list_satisfy_all =
    (tx::type_list<ArgLists> && ...) &&
    (Pred{}(ArgLists{}) && ...);
// apply any predicate to a list of type list (chained with or)
template <class Pred, class... ArgLists>
concept type_list_satisfy_any =
    (tx::type_list<ArgLists> && ...) &&
    (Pred{}(ArgLists{}) || ...);

// infrastructure for invocable_multi
namespace impl::details {
template <class Func>
using test_invocable =
    decltype([]<class... Args>(tx::type_list_t<Args...>) {
	    return std::invocable<Func, Args...>;
    });
template <class Func>
using test_invocable_r =
    decltype([]<class Ret, class... Args>(tx::type_list_t<Ret, Args...>) {
	    return tx::invocable_r<Func, Ret, Args...>;
    });
} // namespace impl::details

// invocable with multiple argument lists
template <class Func, class... ArgLists>
concept invocable_multi_and =
    type_list_satisfy_all<impl::details::test_invocable<Func>, ArgLists...>;
// invocable with multiple argument lists
template <class Func, class... ArgLists>
concept invocable_multi_or =
    type_list_satisfy_any<impl::details::test_invocable<Func>, ArgLists...>;
// invocable_r with multiple argument lists
// return type is the first type in ArgList
template <class Func, class... ArgLists>
concept invocable_r_multi_and =
    type_list_satisfy_all<impl::details::test_invocable_r<Func>, ArgLists...>;
// invocable_r with multiple argument lists
// return type is the first type in ArgList
template <class Func, class... ArgLists>
concept invocable_r_multi_or =
    type_list_satisfy_any<impl::details::test_invocable_r<Func>, ArgLists...>;

// iterator with value type
template <class It, class T>
concept iterator_value_type =
    std::same_as<std::remove_cv_t<std::iter_value_t<It>>, T>;
template <class It, class T>
concept input_iterator_value_type =
    std::input_iterator<It> &&
    iterator_value_type<It, T>;
template <class It, class T>
concept forward_iterator_value_type =
    std::forward_iterator<It> &&
    iterator_value_type<It, T>;
template <class It, class T>
concept bidirectional_iterator_value_type =
    std::bidirectional_iterator<It> &&
    iterator_value_type<It, T>;
template <class It, class T>
concept random_access_iterator_value_type =
    std::random_access_iterator<It> &&
    iterator_value_type<It, T>;
template <class It, class T>
concept contiguous_iterator_value_type =
    std::contiguous_iterator<It> &&
    iterator_value_type<It, T>;


enum class TypeEnum : u32 {
	Float,
	Int,
	U8,
	U32,
	Vec2,
	Coord
};

template <class T>
struct type_enum {
	static_assert(false_v<T>, "tx::type_enum: Unsupported type.");
};
template <>
struct type_enum<float> {
	static constexpr TypeEnum value = TypeEnum::Float;
};
template <>
struct type_enum<int> {
	static constexpr TypeEnum value = TypeEnum::Int;
};
template <>
struct type_enum<u8> {
	static constexpr TypeEnum value = TypeEnum::U8;
};
template <>
struct type_enum<u32> {
	static constexpr TypeEnum value = TypeEnum::U32;
};

template <class T>
inline constexpr TypeEnum type_enum_v = type_enum<T>::value;


template <TypeEnum T>
struct enum_type;

template <>
struct enum_type<TypeEnum::Float> {
	using type = float;
};
template <>
struct enum_type<TypeEnum::Int> {
	using type = int;
};
template <>
struct enum_type<TypeEnum::U8> {
	using type = u8;
};
template <>
struct enum_type<TypeEnum::U32> {
	using type = u32;
};

template <TypeEnum T>
using enum_type_t = typename enum_type<T>::type;

} // namespace tx