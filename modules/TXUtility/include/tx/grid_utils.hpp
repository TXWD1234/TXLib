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
	enum class Enum : VT {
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

	static const GridDirection Right;
	static const GridDirection TopRight;
	static const GridDirection Top;
	static const GridDirection TopLeft;
	static const GridDirection Left;
	static const GridDirection BottomLeft;
	static const GridDirection Bottom;
	static const GridDirection BottomRight;
	static const GridDirection None;

	static const GridDirection Array[8];

private:
	static constexpr Enum vecToDirTable[3][3] = {
		// clang-format off
		{    Enum::TopLeft,    Enum::Top,    Enum::TopRight },
		{       Enum::Left,   Enum::None,       Enum::Right },
		{ Enum::BottomLeft, Enum::Bottom, Enum::BottomRight },
		// clang-format on
	};

public:
	// ================ Conversion Methods ================

	// ---------------- Index ----------------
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

	[[nodiscard]] static constexpr u32 toIndex(GridDirection dir) noexcept {
		return std::countr_zero(static_cast<VT>(dir.m_dir));
	}
	[[nodiscard]] static constexpr GridDirection fromIndex(u32 index) noexcept {
		return GridDirection(static_cast<Enum>(VT(1u) << index));
	}

	// ---------------- Vector ----------------

	[[nodiscard]] static constexpr ivec2 toVec(GridDirection dir) noexcept {
		// clang-format off
		switch (dir.m_dir) {
			case Enum::Right:       return {  1,  0 };
			case Enum::TopRight:    return {  1,  1 };
			case Enum::Top:         return {  0,  1 };
			case Enum::TopLeft:     return { -1,  1 };
			case Enum::Left:        return { -1,  0 };
			case Enum::BottomLeft:  return { -1, -1 };
			case Enum::Bottom:      return {  0, -1 };
			case Enum::BottomRight: return {  1, -1 };
			default:                return {  0,  0 };
		}
		// clang-format on
	}
	/// @param v.x and @param v.y must both be in range of [-1, 1]
	[[nodiscard]] static constexpr GridDirection fromVec(ivec2 v) noexcept {
		return GridDirection(vecToDirTable[-v.y + 1][v.x + 1]);
	}

	// ---------------- ZGrid ----------------

	[[nodiscard]] static constexpr u32 ZGridOffset(u32 cell, GridDirection dir) noexcept {
		// clang-format off
		switch (dir.m_dir) {
			case Enum::Right:       return tx::ZGridIndexComponentAddX(cell, 1) | tx::ZGridIndexComponentY   (cell)   ;
			case Enum::TopRight:    return tx::ZGridIndexComponentAddX(cell, 1) | tx::ZGridIndexComponentAddY(cell, 1);
			case Enum::Top:         return tx::ZGridIndexComponentX   (cell)    | tx::ZGridIndexComponentAddY(cell, 1);
			case Enum::TopLeft:     return tx::ZGridIndexComponentSubX(cell, 1) | tx::ZGridIndexComponentAddY(cell, 1);
			case Enum::Left:        return tx::ZGridIndexComponentSubX(cell, 1) | tx::ZGridIndexComponentY   (cell)   ;
			case Enum::BottomLeft:  return tx::ZGridIndexComponentSubX(cell, 1) | tx::ZGridIndexComponentSubY(cell, 1);
			case Enum::Bottom:      return tx::ZGridIndexComponentX   (cell)    | tx::ZGridIndexComponentSubY(cell, 1);
			case Enum::BottomRight: return tx::ZGridIndexComponentAddX(cell, 1) | tx::ZGridIndexComponentSubY(cell, 1);
			default:                return cell;
		}
		// clang-format on
	}

public:
	// ================ Operation Methods ================

	/**
	 * According to mathematics, rotation are counter-clockwise by default.
	 * Positive increment result in counter clockwise rotation while negative
	 * increment result in clockwise rotation.
	 */
	[[nodiscard]] static constexpr GridDirection
	rotate(GridDirection dir, i32 increment = 1) noexcept {
		return GridDirection(static_cast<Enum>(std::rotl(
		    static_cast<VT>(dir.m_dir), increment)));
	}

public:
	// ================ Instance Interface ================

	constexpr GridDirection() noexcept = default;
	constexpr GridDirection(Enum dir) noexcept : m_dir(dir) {}
	constexpr operator Enum() const noexcept { return m_dir; }

	[[nodiscard]] constexpr u32 index() const noexcept { return toIndex(m_dir); }
	[[nodiscard]] constexpr ivec2 vec() const noexcept { return toVec(m_dir); }
	[[nodiscard]] constexpr u32 ZGridOffset(u32 cell) const noexcept { return ZGridOffset(cell, m_dir); }

	constexpr GridDirection rotate(
	    i32 increment = 1) noexcept { return m_dir = rotate(m_dir, increment); }
	[[nodiscard]] constexpr GridDirection rotated(
	    i32 increment = 1) const noexcept { return rotate(m_dir, increment); }

private:
	Enum m_dir = Enum::None;
};

// clang-format off
inline constexpr GridDirection GridDirection::Right       = { Enum::Right       };
inline constexpr GridDirection GridDirection::TopRight    = { Enum::TopRight    };
inline constexpr GridDirection GridDirection::Top         = { Enum::Top         };
inline constexpr GridDirection GridDirection::TopLeft     = { Enum::TopLeft     };
inline constexpr GridDirection GridDirection::Left        = { Enum::Left        };
inline constexpr GridDirection GridDirection::BottomLeft  = { Enum::BottomLeft  };
inline constexpr GridDirection GridDirection::Bottom      = { Enum::Bottom      };
inline constexpr GridDirection GridDirection::BottomRight = { Enum::BottomRight };
inline constexpr GridDirection GridDirection::None        = { Enum::None        };
// clang-format on

inline constexpr GridDirection GridDirection::Array[8] = {
	Right,
	TopRight,
	Top,
	TopLeft,
	Left,
	BottomLeft,
	Bottom,
	BottomRight,
};

} // namespace tx