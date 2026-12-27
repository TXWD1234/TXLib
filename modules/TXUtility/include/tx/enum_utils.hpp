// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXUtility

#pragma once
#include "tx/type_traits.hpp"
#include <type_traits>

namespace tx {
template <class T>
    requires std::is_enum_v<T>
constexpr std::underlying_type_t<T>
enumval(T in) noexcept {
	return static_cast<std::underlying_type_t<T>>(in);
}

template <class T, std::same_as<T>... Rest>
    requires std::is_enum_v<T> && (sizeof...(Rest) >= 1)
constexpr T enumCombine(T first, Rest... rest) noexcept {
	return static_cast<T>((enumval(first) | ... | enumval(rest)));
}
template <class T>
    requires std::is_enum_v<T>
constexpr bool enumIncludeAny(T aggregate, T tag) noexcept {
	return enumval(aggregate) & enumval(tag);
}
template <class T>
    requires std::is_enum_v<T>
constexpr bool enumIncludeAll(T aggregate, T tag) noexcept {
	return (enumval(aggregate) & enumval(tag)) == enumval(tag);
}
} // namespace tx