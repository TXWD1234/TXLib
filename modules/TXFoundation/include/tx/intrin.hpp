// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXFoundation

#pragma once
#include "tx/basic_types.hpp"

// =========================================================================
// **************** <immintrin.h> Portability Adaptor Layer ****************
// =========================================================================

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
#include <immintrin.h>

namespace tx::intrin {
inline constexpr bool Available = true;
}

namespace tx::intrin {

// ################ BMI 2 ################

constexpr const char* BMI2_Name = "Bit Manipulation Instruction Set 2 (BMI2)";

#if defined(__BMI2__)
constexpr bool BMI2_Available = true;
#define TXLib_PDEP_Available
#else
constexpr bool BMI2_Available = false;
#endif

inline u32 pdep_u32(u32 value, u32 mask) {
#ifdef TXLib_PDEP_Available
	return _pdep_u32(value, mask);
#else
	(void)x;
	(void)y;
	return 0u;
#endif
}
inline u32 pext_u32(u32 value, u32 mask) {
#ifdef TXLib_PDEP_Available
	return _pext_u32(value, mask);
#else
	(void)x;
	(void)y;
	return 0u;
#endif
}

} // namespace tx::intrin
#else
namespace tx::intrin {
inline constexpr bool Available = false;
}
#endif