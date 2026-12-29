// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXUtility

#pragma once
#include "tx/basic_types.hpp"
#include "tx/zgrid.hpp"
#include "tx/impl/geometry.hpp"

namespace tx {
enum class GridDirections : u8 {
	// clang-format off
	None        = u8{0x0},
	Right       = u8{0x1} << 0,
	TopRight    = u8{0x1} << 1,
	Top         = u8{0x1} << 2,
	TopLeft     = u8{0x1} << 3,
	Left        = u8{0x1} << 4,
	BottomLeft  = u8{0x1} << 5,
	Bottom      = u8{0x1} << 6,
	BottomRight = u8{0x1} << 7
	// clang-format on
};

/**
 * Note that bit mask semantics are not supported by the following coordinate
 * mapping utilities.
 */

template <GridDirections D>
[[nodiscard]] consteval ivec2 gridIncrement() noexcept {
	using enum GridDirections;
	// clang-format off
	if      constexpr (D == Right      ) return {  1,  0 };
	else if constexpr (D == TopRight   ) return {  1,  1 };
	else if constexpr (D == Top        ) return {  0,  1 };
	else if constexpr (D == TopLeft    ) return { -1,  1 };
	else if constexpr (D == Left       ) return { -1,  0 };
	else if constexpr (D == BottomLeft ) return { -1, -1 };
	else if constexpr (D == Bottom     ) return {  0, -1 };
	else if constexpr (D == BottomRight) return {  1, -1 };
	else                                 return {  0,  0 };
	// clang-format on
}
[[nodiscard]] constexpr ivec2 gridIncrement(GridDirections dir) noexcept {
	using enum GridDirections;
	// clang-format off
	switch (dir) {
		case Right:       return {  1,  0 };
		case TopRight:    return {  1,  1 };
		case Top:         return {  0,  1 };
		case TopLeft:     return { -1,  1 };
		case Left:        return { -1,  0 };
		case BottomLeft:  return { -1, -1 };
		case Bottom:      return {  0, -1 };
		case BottomRight: return {  1, -1 };
		default:          return {  0,  0 };
	}
	// clang-format on
}

template <GridDirections D>
[[nodiscard]] constexpr u32 ZGridOffset(u32 index) noexcept {
	using enum GridDirections;
	// clang-format off
	if      constexpr (D == Right      ) return tx::ZGridIndexComponentAddX(index, 1) | tx::ZGridIndexComponentY   (index)   ;
	else if constexpr (D == TopRight   ) return tx::ZGridIndexComponentAddX(index, 1) | tx::ZGridIndexComponentAddY(index, 1);
	else if constexpr (D == Top        ) return tx::ZGridIndexComponentX   (index)    | tx::ZGridIndexComponentAddY(index, 1);
	else if constexpr (D == TopLeft    ) return tx::ZGridIndexComponentSubX(index, 1) | tx::ZGridIndexComponentAddY(index, 1);
	else if constexpr (D == Left       ) return tx::ZGridIndexComponentSubX(index, 1) | tx::ZGridIndexComponentY   (index)   ;
	else if constexpr (D == BottomLeft ) return tx::ZGridIndexComponentSubX(index, 1) | tx::ZGridIndexComponentSubY(index, 1);
	else if constexpr (D == Bottom     ) return tx::ZGridIndexComponentX   (index)    | tx::ZGridIndexComponentSubY(index, 1);
	else if constexpr (D == BottomRight) return tx::ZGridIndexComponentAddX(index, 1) | tx::ZGridIndexComponentSubY(index, 1);
	else                                 return index;
	// clang-format on
}
[[nodiscard]] constexpr u32 ZGridOffset(u32 index, GridDirections dir) noexcept {
	using enum GridDirections;
	// clang-format off
	switch (dir) {
		case Right:       return tx::ZGridIndexComponentAddX(index, 1) | tx::ZGridIndexComponentY   (index)   ;
		case TopRight:    return tx::ZGridIndexComponentAddX(index, 1) | tx::ZGridIndexComponentAddY(index, 1);
		case Top:         return tx::ZGridIndexComponentX   (index)    | tx::ZGridIndexComponentAddY(index, 1);
		case TopLeft:     return tx::ZGridIndexComponentSubX(index, 1) | tx::ZGridIndexComponentAddY(index, 1);
		case Left:        return tx::ZGridIndexComponentSubX(index, 1) | tx::ZGridIndexComponentY   (index)   ;
		case BottomLeft:  return tx::ZGridIndexComponentSubX(index, 1) | tx::ZGridIndexComponentSubY(index, 1);
		case Bottom:      return tx::ZGridIndexComponentX   (index)    | tx::ZGridIndexComponentSubY(index, 1);
		case BottomRight: return tx::ZGridIndexComponentAddX(index, 1) | tx::ZGridIndexComponentSubY(index, 1);
		default:          return index;
	}
	// clang-format on
}
} // namespace tx