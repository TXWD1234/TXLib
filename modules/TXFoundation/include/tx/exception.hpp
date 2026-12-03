// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXFoundation

#pragma once
#include "tx/build_config.hpp"
#include "tx/impl/numeric_utils.hpp"
#include "tx/type_traits.hpp"
#include <concepts>
#include <source_location>
#include <stdexcept>
#include <string_view>
#include <format>

namespace tx {

// ===========================================
// **************** Assertion ****************
// ===========================================

class exception : public std::runtime_error {
public:
	using std::runtime_error::runtime_error;
};

class assertion_failure : public tx::exception {
public:
	using tx::exception::exception;
};

namespace impl {
template <size_t N>
struct CompileTimeString {
	char str[N];
	constexpr CompileTimeString(const char (&s)[N]) {
		std::copy_n(s, N, str);
	}
};
template <size_t N>
CompileTimeString(const char (&s)[N]) -> CompileTimeString<N>;

/**
 * # Assertion Documentation
 * 
 * Assertions only trigger in debug build, in release build they are completely
 * gone and thereby producing zero runtime overhead.
 * The expression to be asserted (`@param expr`) is always passed as a lambda,
 * so that it's only evaluated in debug build, ensuring zero overhead in
 * release.
 * The message (`@param msg`) however, can either be passed as a lambda which
 * returns something convertible to `std::string_view` (in the case of
 * formatting required), or a compile time string literal for a plain message.
 * The final error message is automaticly formatted, and contain information
 * about the assert site:
 * ```
 * \[<file-name>:<line>\] <function-name>: <message>
 * ```
 * 
 * ## Message Convention Specification
 * 
 * Error message is formatted like so:
 * ```
 * <error-type>. [root-cause]. [variable-value]; [variable-value]...
 * ``` 
 * Error type don't have to be rigid types, but error with similar behavior
 * (such as "Index out of range") should have consistent <error-type> string.
 * 
 * ## Call Site Accuracy
 * The assertion does not have to be triggered at the exact first call site
 * from the user. For example, if a function only forwards it's argument to
 * another function that does similar things and has the exact same assertion,
 * the forwarding function don't have to assert.
 */
template <tx::invocable_r<bool> Cond,
          tx::invocable_r<std::string_view> Message>
constexpr void assert_impl(
    Cond&& expr,
    Message&& msg,
    std::source_location loc = std::source_location::current()) {
	if constexpr (config::enabled_debug && config::enabled_exception) {
		if (!expr()) [[unlikely]] {
			throw tx::assertion_failure(std::format(
			    "[{}:{}] {}: {}",
			    loc.file_name(),
			    loc.line(),
			    loc.function_name(),
			    msg()));
		}
	}
}
template <CompileTimeString Message, tx::invocable_r<bool> Cond>
constexpr void assert_impl(
    Cond&& expr,
    std::source_location loc = std::source_location::current()) {
	if constexpr (config::enabled_debug && config::enabled_exception) {
		if (!expr()) [[unlikely]] {
			throw tx::assertion_failure(std::format(
			    "[{}:{}] {}: {}",
			    loc.file_name(),
			    loc.line(),
			    loc.function_name(),
			    Message.str));
		}
	}
}

template <class Expr, class Msg>
struct AssertPreset {
	[[no_unique_address]] Expr expr;
	[[no_unique_address]] Msg msg;
};
// wrapper function for the preset pattern
template <class Expr, class Msg>
constexpr void assert_impl(
    AssertPreset<Expr, Msg> preset,
    std::source_location loc = std::source_location::current()) {
	impl::assert_impl(
	    preset.expr,
	    preset.msg, loc);
}

namespace assert {
inline auto out_of_range(u32 size, u32 index) {
	return AssertPreset{
		[=] { return index < size; },
		[=] { return std::format("Bad access. Index out of range. index = {}; size = {}", index, size); }
	};
}
inline auto buffer_not_empty(u32 size) {
	return AssertPreset{
		[=] { return size; },
		[=] { return "Bad access. Buffer is empty."; }
	};
}
inline auto bad_expansion(u32 size, u32 capacity, u32 expansionCount = 1) {
	return AssertPreset{
		[=] { return size + expansionCount <= capacity; },
		[=] { return std::format(
		          "Bad expansion. Size overflows buffer capacity. size = {}; capacity = {}; expansionCount = {}",
		          size, capacity, expansionCount); }
	};
}
template <class T>
inline auto buffer_valid(T* ptr, u32 size) {
	return AssertPreset{
		[=] { return ptr && size; },
		[=] { return std::format(
		          "Invalid buffer. Pointer is null or size is zero. ptr = {}; size = {}",
		          static_cast<const void*>(ptr), size); }
	};
}
inline auto is_power_two(u32 value) {
	return AssertPreset{
		[=] { return tx::isPowTwo(value); },
		[=] { return std::format(
		          "Invalid value. Value is not power of two. value = {}",
		          value); }
	};
}

// ################ Overlay Pattern Specific Assertions ################

// Valid Check targeted specificly for objects of the Overlay Pattern
// The object provided must provide public method of `valid`
template <class T>
    requires requires(T obj) {
	    { obj.valid() } -> std::same_as<bool>;
    }
inline auto overlay_object_valid(T* obj) {
	return AssertPreset{
		[=] { return obj->valid(); },
		[=] { return "Invalid object."; }
	};
}
} // namespace assert

// ====================================================
// **************** Type Trait Utility ****************
// ====================================================

template <CompileTimeString message, class...>
struct exception_callback {
	void operator()() { throw exception(message.str); }
};

} // namespace impl
} // namespace tx