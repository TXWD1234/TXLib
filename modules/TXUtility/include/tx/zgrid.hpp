// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXUtility

#pragma once
#include "tx/basic_types.hpp"
#include "tx/intrin.hpp"
#include "tx/impl/geometry.hpp"

// ################ Z Grid ################
/**
 * A superior method to build flat 2D grid system then row major flattening.
 * Also known as Morton Grid / Morton Code.
 * Use the Z-order curve to accomplish maximum cache locality when accessing
 * adjacent grids.
 */

namespace tx {
// ================ Core Encoding/Decoding ================

inline constexpr u32 ZGridMaskX = 0x55555555u; // 0101...
inline constexpr u32 ZGridMaskY = 0xAAAAAAAAu; // 1010...

namespace impl {
// fallback implementation when missing intrinsic support
// specified to X componnet; for Y component, << 1 the result
[[nodiscard]] constexpr u32 ZGridToComponentBit(u16 scalar) noexcept {
	u32 v = scalar;
	v = (v | (v << 8)) & 0x00FF00FFu;
	v = (v | (v << 4)) & 0x0F0F0F0Fu;
	v = (v | (v << 2)) & 0x33333333u;
	v = (v | (v << 1)) & 0x55555555u;
	return v;
}
// fallback implementation when missing intrinsic support
// specified to X componnet; for Y component, >> 1 the parameter
[[nodiscard]] constexpr u16 ZGridToScalarBit(u32 componenet) noexcept {
	u32 v = componenet;
	v &= 0x55555555u;
	v = (v ^ (v >> 1)) & 0x33333333u;
	v = (v ^ (v >> 2)) & 0x0F0F0F0Fu;
	v = (v ^ (v >> 4)) & 0x00FF00FFu;
	v = (v ^ (v >> 8)) & 0x0000FFFFu;
	return static_cast<u16>(v);
}
/// @param index ZGrid index
/// @return masked component
template <u32 Mask>
[[nodiscard]] constexpr u32 ZGridIndexComponent(u32 index) noexcept {
	return index & Mask;
}
/// @param index ZGrid index
/// @param add masked component
/// @return masked component
template <u32 Mask>
[[nodiscard]] constexpr u32 ZGridIndexComponentAdd(u32 index, u32 add) noexcept {
	return ((index | ~Mask) + add) & Mask;
}
/// @param index ZGrid index
/// @param sub masked component
/// @return masked component
template <u32 Mask>
[[nodiscard]] constexpr u32 ZGridIndexComponentSub(u32 index, u32 sub) noexcept {
	return ((index & Mask) - sub) & Mask;
}
/// @param index ZGrid index
/// @param component masked component
/// @return ZGrid index
template <u32 Mask>
[[nodiscard]] constexpr u32 ZGridIndexComponentApply(u32 index, u32 component) noexcept {
	return (index & ~Mask) | component;
}
} // namespace impl


// spread scalar to the interleaved (encoded with 0 on the other axis) component
[[nodiscard]] constexpr u32 ZGridToComponentX(u16 x) noexcept {
	if constexpr (intrin::BMI2_Available) {
		if !consteval { return intrin::pdep_u32(x, ZGridMaskX); }
	}
	return impl::ZGridToComponentBit(x);
}
// spread scalar to the interleaved (encoded with 0 on the other axis) component
[[nodiscard]] constexpr u32 ZGridToComponentY(u16 y) noexcept {
	if constexpr (intrin::BMI2_Available) {
		if !consteval { return intrin::pdep_u32(y, ZGridMaskY); }
	}
	return impl::ZGridToComponentBit(y) << 1;
}

// compact the interleaved component back to scalar
[[nodiscard]] constexpr u32 ZGridToScalarX(u32 x) noexcept {
	if constexpr (intrin::BMI2_Available) {
		if !consteval { return intrin::pext_u32(x, ZGridMaskX); }
	}
	return impl::ZGridToScalarBit(x);
}
// compact the interleaved component back to scalar
[[nodiscard]] constexpr u32 ZGridToScalarY(u32 y) noexcept {
	if constexpr (intrin::BMI2_Available) {
		if !consteval { return intrin::pext_u32(y, ZGridMaskY); }
	}
	return impl::ZGridToScalarBit(y >> 1);
}

[[nodiscard]] constexpr u32 ZGridToIndex(uvec2 pos) noexcept {
	return ZGridToComponentX(pos.x) |
	       ZGridToComponentY(pos.y);
}
[[nodiscard]] constexpr uvec2 ZGridToPos(u32 index) noexcept {
	return uvec2{ ZGridToScalarX(index),
	              ZGridToScalarY(index >> 1) };
}

// ================ Index Component Arithmetic ================
/**
 * The goal of index level arithmetic is to eliminate the index -> pos -> index
 * round trip when doing operation with an encoded ZGrid index, and instead
 * operate on the ZGrid index directly.
 */
/**
 * Note that ZGridIndexComponent*X/Y also works for isolated component wise
 * operation.
 * *There is one bit-op avoidable overhead for subtraction specifically, but it
 * is so negiligle that it's not even worth worrying.*
 */

[[nodiscard]] constexpr u32 ZGridIndexComponentX(u32 index) noexcept {
	return impl::ZGridIndexComponent<ZGridMaskX>(index);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentY(u32 index) noexcept {
	return impl::ZGridIndexComponent<ZGridMaskY>(index);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentAddX(u32 index, u16 val) noexcept {
	val = ZGridToComponentX(val); // auto spread for public api
	return impl::ZGridIndexComponentAdd<ZGridMaskX>(index, val);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentAddY(u32 index, u16 val) noexcept {
	val = ZGridToComponentY(val); // auto spread for public api
	return impl::ZGridIndexComponentAdd<ZGridMaskY>(index, val);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentSubX(u32 index, u16 val) noexcept {
	val = ZGridToComponentX(val); // auto spread for public api
	return impl::ZGridIndexComponentSub<ZGridMaskX>(index, val);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentSubY(u32 index, u16 val) noexcept {
	val = ZGridToComponentY(val); // auto spread for public api
	return impl::ZGridIndexComponentSub<ZGridMaskY>(index, val);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentApplyX(u32 index, u32 x) noexcept {
	return impl::ZGridIndexComponentApply<ZGridMaskX>(index, x);
}
[[nodiscard]] constexpr u32 ZGridIndexComponentApplyY(u32 index, u32 y) noexcept {
	return impl::ZGridIndexComponentApply<ZGridMaskY>(index, y);
}
} // namespace tx