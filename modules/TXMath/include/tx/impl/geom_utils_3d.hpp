// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXMath

#pragma once
#include "tx/basic_types.hpp"
#include "tx/impl/geometry.hpp"
#include "tx/impl/numeric_utils.hpp"
#include <concepts>
#include <cmath>

namespace tx {
constexpr f32 dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
constexpr f32 lengthsq(vec3 v) { return dot(v, v); }
constexpr f32 length(vec3 v) { return std::sqrt(dot(v, v)); }
constexpr vec3 normalize(vec3 v) { return v / length(v); }
constexpr vec3 normalize(vec3 v, f32 length) { return v / length; }
constexpr vec3 abs(vec3 v) { return vec3{ std::abs(v.x), std::abs(v.y), std::abs(v.z) }; }

template <class T, std::floating_point F>
constexpr Vec<3, T> lerp(Vec<3, T> start, Vec<3, T> end, F t) {
	return Vec<3, T>(tx::lerp(start.x, end.x, t),
	                 tx::lerp(start.y, end.y, t),
	                 tx::lerp(start.z, end.z, t));
}

// ################ Transformation Matrices ################

namespace matrix {
constexpr mat4 translate(vec3 pos) {
	// clang-format off
    return mat4::fromRows(
        vec4{ 1, 0, 0, pos.x },
        vec4{ 0, 1, 0, pos.y },
        vec4{ 0, 0, 1, pos.z },
        vec4{ 0, 0, 0, 1     });
	// clang-format on
}
constexpr mat4 scale(vec3 s) {
	return mat4::diagonal(vec4{ s, 1.0f });
}
constexpr mat4 rotateX(f32 rad) {
	f32 c = std::cos(rad), s = std::sin(rad);
	// clang-format off
    return mat4::fromRows(
		vec4{ 1,  0,  0,  0 },
        vec4{ 0,  c, -s,  0 },
        vec4{ 0,  s,  c,  0 },
        vec4{ 0,  0,  0,  1 });
	// clang-format on
}
constexpr mat4 rotateY(f32 rad) {
	f32 c = std::cos(rad), s = std::sin(rad);
	// clang-format off
	return mat4::fromRows(
		vec4{ c,  0,  s,  0 },
	    vec4{ 0,  1,  0,  0 },
	    vec4{ -s, 0,  c,  0 },
	    vec4{ 0,  0,  0,  1 });
	// clang-format on
}
constexpr mat4 rotateZ(f32 rad) {
	f32 c = std::cos(rad), s = std::sin(rad);
	// clang-format off
	return mat4::fromRows(
		vec4{ c, -s,  0,  0 },
	    vec4{ s,  c,  0,  0 },
	    vec4{ 0,  0,  1,  0 },
	    vec4{ 0,  0,  0,  1 });
	// clang-format on
}
} // namespace matrix
} // namespace tx