// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXUtility

#pragma once
#include "tx/basic_types.hpp"
#include "tx/zgrid.hpp"
#include "tx/impl/geometry.hpp"
#include <bit>

namespace tx {
class GridDirection {
public:
	// ================ Definition ================

	using VT = u8; // enum value type
	enum class Type : VT {
		// clang-format off
		Right       = VT{0x1} << 0,
		TopRight    = VT{0x1} << 1,
		Top         = VT{0x1} << 2,
		TopLeft     = VT{0x1} << 3,
		Left        = VT{0x1} << 4,
		BottomLeft  = VT{0x1} << 5,
		Bottom      = VT{0x1} << 6,
		BottomRight = VT{0x1} << 7,
		None        = VT{0x0},
		// clang-format on
	};
	using enum Type;

private:
	static constexpr Type vecToDirTable[3][3] = {
		// clang-format off
		{    TopLeft,    Top,    TopRight },
		{       Left,   None,       Right },
		{ BottomLeft, Bottom, BottomRight },
		// clang-format on
	};

public:
	// ================ Static Methods ================

	/**
	 * Right       = 0
	 * TopRight    = 1
	 * Top         = 2
	 * TopLeft     = 3
	 * Left        = 4
	 * BottomLeft  = 5
	 * Bottom      = 6
	 * BottomRight = 7
	 * None        = 8
	 */

	[[nodiscard]] static constexpr u32 toIndex(Type dir) noexcept { return std::countr_zero(static_cast<VT>(dir)); }
	[[nodiscard]] static constexpr Type fromIndex(u32 idx) noexcept { return static_cast<Type>(VT(1u) << idx); }

	[[nodiscard]] static constexpr ivec2 toVec(Type dir) noexcept {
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
	/// @param v.x and @param v.y must both be in range of [-1, 1]
	[[nodiscard]] static constexpr Type fromVec(ivec2 v) noexcept {
		return vecToDirTable[-v.y + 1][v.x + 1];
	}

	[[nodiscard]] static constexpr u32 ZGridOffset(u32 cell, Type dir) noexcept {
		// clang-format off
		switch (dir) {
			case Right:       return tx::ZGridIndexComponentAddX(cell, 1) | tx::ZGridIndexComponentY   (cell)   ;
			case TopRight:    return tx::ZGridIndexComponentAddX(cell, 1) | tx::ZGridIndexComponentAddY(cell, 1);
			case Top:         return tx::ZGridIndexComponentX   (cell)    | tx::ZGridIndexComponentAddY(cell, 1);
			case TopLeft:     return tx::ZGridIndexComponentSubX(cell, 1) | tx::ZGridIndexComponentAddY(cell, 1);
			case Left:        return tx::ZGridIndexComponentSubX(cell, 1) | tx::ZGridIndexComponentY   (cell)   ;
			case BottomLeft:  return tx::ZGridIndexComponentSubX(cell, 1) | tx::ZGridIndexComponentSubY(cell, 1);
			case Bottom:      return tx::ZGridIndexComponentX   (cell)    | tx::ZGridIndexComponentSubY(cell, 1);
			case BottomRight: return tx::ZGridIndexComponentAddX(cell, 1) | tx::ZGridIndexComponentSubY(cell, 1);
			default:          return cell;
		}
		// clang-format on
	}

public:
	constexpr GridDirection() noexcept = default;
	constexpr GridDirection(Type dir) noexcept : m_dir(dir) {}
	constexpr operator Type() const noexcept { return m_dir; }

private:
	Type m_dir = Type::None;
};


} // namespace tx