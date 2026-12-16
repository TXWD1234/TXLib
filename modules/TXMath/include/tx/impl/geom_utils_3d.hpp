// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXMath

#pragma once
#include "tx/basic_types.hpp"
#include "tx/impl/geometry.hpp"
#include "tx/impl/numeric_utils.hpp"

namespace tx {
constexpr f32 dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
constexpr f32 lengthsq(vec3 v) { return dot(v, v); }
constexpr f32 length(vec3 v) { return std::sqrt(dot(v, v)); }
constexpr vec3 normalize(vec3 v) { return v / length(v); }
constexpr vec3 normalize(vec3 v, f32 length) { return v / length; }
constexpr vec3 abs(vec3 v) { return vec3{ std::abs(v.x), std::abs(v.y), std::abs(v.z) }; }

} // namespace tx