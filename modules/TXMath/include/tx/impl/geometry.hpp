// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXMath

#pragma once
#include "tx/basic_types.hpp"
#include "tx/type_traits.hpp"
#include <array>
#include <cmath>
#include <concepts>
#include <ostream>
#include <type_traits>
#include <utility>

namespace tx {

/**
 * Utility Convention
 * All mathematical utility should exist outside of the class implementation as
 * free functions. The public interface of the class implementation should only
 * provide access to data.
 */

// ################ Vector Implementation ################

namespace impl::details {
template <class From, class To>
struct primitives_conversion {
	static constexpr To execute(From v) { return static_cast<To>(v); }
};
template <>
struct primitives_conversion<f32, i32> {
	static constexpr i32 execute(f32 v) { return static_cast<i32>(std::floor(v)); }
};
} // namespace impl::details

template <size_t D, class T = f32>
class Vec {
	static_assert(D >= 1, "tx::Vec: D must be >= 1");

public:
	template <std::convertible_to<T>... Ts>
	    requires(sizeof...(Ts) == D && D > 1)
	constexpr Vec(Ts... scalars) : data{ static_cast<T>(scalars)... } {}
	constexpr explicit Vec(T s) { data.fill(s); };
	constexpr Vec() = default;

	template <std::convertible_to<T> U>
	constexpr explicit Vec(const Vec<D, U>& other) {
		for (u32 i = 0; i < D; i++)
			data[i] = impl::details::primitives_conversion<U, T>::
			    execute(other[i]);
	}

public:
	template <class Self>
	[[nodiscard]] constexpr tx::const_propagate<Self, T>&
	operator[](this Self&& self, size_t index) {
		// DevNote: add assert
		return self.data[index];
	}

	auto operator<=>(const Vec&) const = default;

private:
	std::array<T, D> data{};
};

// vec2 specialization
template <class T>
class Vec<2, T> {
public:
	constexpr Vec(T x_, T y_) : x(x_), y(y_) {}
	constexpr explicit Vec(T s) : x(s), y(s) {}
	constexpr Vec() = default;

	template <std::convertible_to<T> U>
	constexpr explicit Vec(Vec<2, U> other)
	    : x(impl::details::primitives_conversion<U, T>::execute(other.x)),
	      y(impl::details::primitives_conversion<U, T>::execute(other.y)) {}

	template <class Self>
	[[nodiscard]] constexpr auto&
	operator[](this Self&& self, size_t index) {
		// DevNote: add assert
		if (index == 0) return self.x;
		return self.y;
	}
	auto operator<=>(const Vec&) const = default;

	T x{}, y{};
};
// vec3 specialization
template <class T>
class Vec<3, T> {
public:
	constexpr Vec(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}
	constexpr Vec(Vec<2, T> xy, T z_) : x(xy.x), y(xy.y), z(z_) {}
	constexpr explicit Vec(T s) : x(s), y(s), z(s) {}
	constexpr Vec() = default;

	template <std::convertible_to<T> U>
	constexpr explicit Vec(Vec<3, U> other)
	    : x(impl::details::primitives_conversion<U, T>::execute(other.x)),
	      y(impl::details::primitives_conversion<U, T>::execute(other.y)),
	      z(impl::details::primitives_conversion<U, T>::execute(other.z)) {}

	template <class Self>
	[[nodiscard]] constexpr auto&
	operator[](this Self&& self, size_t index) {
		// DevNote: add assert
		if (index == 0) return self.x;
		if (index == 1) return self.y;
		return self.z;
	}
	auto operator<=>(const Vec&) const = default;

	T x{}, y{}, z{};
};
// vec4 specialization
template <class T>
class Vec<4, T> {
public:
	constexpr Vec(T x_, T y_, T z_, T w_) : x(x_), y(y_), z(z_), w(w_) {}
	constexpr Vec(Vec<3, T> xyz, T w_) : x(xyz.x), y(xyz.y), z(xyz.z), w(w_) {}
	constexpr Vec(Vec<2, T> xy, Vec<2, T> zw) : x(xy.x), y(xy.y), z(zw.x), w(zw.y) {}
	constexpr explicit Vec(T s) : x(s), y(s), z(s), w(s) {}
	constexpr Vec() = default;

	template <std::convertible_to<T> U>
	constexpr explicit Vec(const Vec<4, U>& other)
	    : x(impl::details::primitives_conversion<U, T>::execute(other.x)),
	      y(impl::details::primitives_conversion<U, T>::execute(other.y)),
	      z(impl::details::primitives_conversion<U, T>::execute(other.z)),
	      w(impl::details::primitives_conversion<U, T>::execute(other.w)) {}

	template <class Self>
	[[nodiscard]] constexpr auto&
	operator[](this Self&& self, size_t index) {
		// DevNote: add assert
		if (index == 0) return self.x;
		if (index == 1) return self.y;
		if (index == 2) return self.z;
		return self.w;
	}
	auto operator<=>(const Vec&) const = default;

	T x{}, y{}, z{}, w{};
};

// ================ Generic Operators ================

// DevNote: Move to foundation?
namespace impl {
template <size_t Num, std::invocable<std::integral_constant<size_t, 0>> Func>
constexpr void iterateIndexSequence(Func&& f) {
	[&]<size_t... Is>(std::index_sequence<Is...>) {
		(static_cast<void>(f(std::integral_constant<size_t, Is>{})), ...);
	}(std::make_index_sequence<Num>());
}
} // namespace impl

template <size_t D, class T>
constexpr Vec<D, T>& operator+=(Vec<D, T>& a, const Vec<D, T>& b) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { a[I] += b[I]; });
	return a;
}
template <size_t D, class T>
constexpr Vec<D, T>& operator-=(Vec<D, T>& a, const Vec<D, T>& b) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { a[I] -= b[I]; });
	return a;
}
template <size_t D, class T>
constexpr Vec<D, T>& operator*=(Vec<D, T>& a, const Vec<D, T>& b) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { a[I] *= b[I]; });
	return a;
}
template <size_t D, class T, std::convertible_to<T> U>
constexpr Vec<D, T>& operator*=(Vec<D, T>& a, U s) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { a[I] *= static_cast<T>(s); });
	return a;
}
template <size_t D, class T>
constexpr Vec<D, T>& operator/=(Vec<D, T>& a, const Vec<D, T>& b) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { a[I] /= b[I]; });
	return a;
}
template <size_t D, class T, std::convertible_to<T> U>
constexpr Vec<D, T>& operator/=(Vec<D, T>& a, U s) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { a[I] /= static_cast<T>(s); });
	return a;
}

template <size_t D, class T>
constexpr Vec<D, T> operator+(Vec<D, T> a, const Vec<D, T>& b) { return a += b; }
template <size_t D, class T>
constexpr Vec<D, T> operator-(Vec<D, T> a, const Vec<D, T>& b) { return a -= b; }
template <size_t D, class T>
constexpr Vec<D, T> operator*(Vec<D, T> a, const Vec<D, T>& b) { return a *= b; }
template <size_t D, class T, std::convertible_to<T> U>
constexpr Vec<D, T> operator*(Vec<D, T> a, U b) { return a *= b; }
template <size_t D, class T, std::convertible_to<T> U>
constexpr Vec<D, T> operator*(U b, Vec<D, T> a) { return a *= b; }
template <size_t D, class T>
constexpr Vec<D, T> operator/(Vec<D, T> a, const Vec<D, T>& b) { return a /= b; }
template <size_t D, class T, std::convertible_to<T> U>
constexpr Vec<D, T> operator/(Vec<D, T> a, U b) { return a /= b; }

template <size_t D, class T>
constexpr Vec<D, T> operator-(Vec<D, T> v) {
	impl::iterateIndexSequence<D>(
	    [&]<size_t I>(std::integral_constant<size_t, I>) { v[I] = -v[I]; });
	return v;
}

// ================ Specialized Operators ================

template <class T>
constexpr Vec<2, T>& operator+=(Vec<2, T>& a, Vec<2, T> b) {
	a.x += b.x;
	a.y += b.y;
	return a;
}
template <class T>
constexpr Vec<2, T>& operator-=(Vec<2, T>& a, Vec<2, T> b) {
	a.x -= b.x;
	a.y -= b.y;
	return a;
}
template <class T>
constexpr Vec<2, T>& operator*=(Vec<2, T>& a, Vec<2, T> b) {
	a.x *= b.x;
	a.y *= b.y;
	return a;
}
template <class T, std::convertible_to<T> U>
constexpr Vec<2, T>& operator*=(Vec<2, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	a.x *= scalar;
	a.y *= scalar;
	return a;
}
template <class T>
constexpr Vec<2, T>& operator/=(Vec<2, T>& a, Vec<2, T> b) {
	a.x /= b.x;
	a.y /= b.y;
	return a;
}
template <class T, std::convertible_to<T> U>
constexpr Vec<2, T>& operator/=(Vec<2, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	a.x /= scalar;
	a.y /= scalar;
	return a;
}

template <class T>
constexpr Vec<2, T> operator+(Vec<2, T> a, Vec<2, T> b) {
	return { a.x + b.x, a.y + b.y };
}
template <class T>
constexpr Vec<2, T> operator-(Vec<2, T> a, Vec<2, T> b) {
	return { a.x - b.x, a.y - b.y };
}
template <class T>
constexpr Vec<2, T> operator*(Vec<2, T> a, Vec<2, T> b) {
	return { a.x * b.x, a.y * b.y };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<2, T> operator*(Vec<2, T> a, U s) {
	const T scalar = static_cast<T>(s);
	return { a.x * scalar, a.y * scalar };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<2, T> operator*(U s, Vec<2, T> a) {
	const T scalar = static_cast<T>(s);
	return { scalar * a.x, scalar * a.y };
}
template <class T>
constexpr Vec<2, T> operator/(Vec<2, T> a, Vec<2, T> b) {
	return { a.x / b.x, a.y / b.y };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<2, T> operator/(Vec<2, T> a, U s) {
	const T scalar = static_cast<T>(s);
	return { a.x / scalar, a.y / scalar };
}
template <class T>
constexpr Vec<2, T> operator-(Vec<2, T> v) {
	return { -v.x, -v.y };
}

template <class T>
constexpr Vec<3, T>& operator+=(Vec<3, T>& a, const Vec<3, T>& b) {
	a.x += b.x;
	a.y += b.y;
	a.z += b.z;
	return a;
}
template <class T>
constexpr Vec<3, T>& operator-=(Vec<3, T>& a, const Vec<3, T>& b) {
	a.x -= b.x;
	a.y -= b.y;
	a.z -= b.z;
	return a;
}
template <class T>
constexpr Vec<3, T>& operator*=(Vec<3, T>& a, const Vec<3, T>& b) {
	a.x *= b.x;
	a.y *= b.y;
	a.z *= b.z;
	return a;
}
template <class T, std::convertible_to<T> U>
constexpr Vec<3, T>& operator*=(Vec<3, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	a.x *= scalar;
	a.y *= scalar;
	a.z *= scalar;
	return a;
}
template <class T>
constexpr Vec<3, T>& operator/=(Vec<3, T>& a, const Vec<3, T>& b) {
	a.x /= b.x;
	a.y /= b.y;
	a.z /= b.z;
	return a;
}
template <class T, std::convertible_to<T> U>
constexpr Vec<3, T>& operator/=(Vec<3, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	a.x /= scalar;
	a.y /= scalar;
	a.z /= scalar;
	return a;
}

template <class T>
constexpr Vec<3, T> operator+(const Vec<3, T>& a, const Vec<3, T>& b) {
	return { a.x + b.x, a.y + b.y, a.z + b.z };
}
template <class T>
constexpr Vec<3, T> operator-(const Vec<3, T>& a, const Vec<3, T>& b) {
	return { a.x - b.x, a.y - b.y, a.z - b.z };
}
template <class T>
constexpr Vec<3, T> operator*(const Vec<3, T>& a, const Vec<3, T>& b) {
	return { a.x * b.x, a.y * b.y, a.z * b.z };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<3, T> operator*(const Vec<3, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	return { a.x * scalar, a.y * scalar, a.z * scalar };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<3, T> operator*(U s, const Vec<3, T>& a) {
	const T scalar = static_cast<T>(s);
	return { scalar * a.x, scalar * a.y, scalar * a.z };
}
template <class T>
constexpr Vec<3, T> operator/(const Vec<3, T>& a, const Vec<3, T>& b) {
	return { a.x / b.x, a.y / b.y, a.z / b.z };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<3, T> operator/(const Vec<3, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	return { a.x / scalar, a.y / scalar, a.z / scalar };
}
template <class T>
constexpr Vec<3, T> operator-(const Vec<3, T>& v) {
	return { -v.x, -v.y, -v.z };
}

template <class T>
constexpr Vec<4, T>& operator+=(Vec<4, T>& a, const Vec<4, T>& b) {
	a.x += b.x;
	a.y += b.y;
	a.z += b.z;
	a.w += b.w;
	return a;
}
template <class T>
constexpr Vec<4, T>& operator-=(Vec<4, T>& a, const Vec<4, T>& b) {
	a.x -= b.x;
	a.y -= b.y;
	a.z -= b.z;
	a.w -= b.w;
	return a;
}
template <class T>
constexpr Vec<4, T>& operator*=(Vec<4, T>& a, const Vec<4, T>& b) {
	a.x *= b.x;
	a.y *= b.y;
	a.z *= b.z;
	a.w *= b.w;
	return a;
}
template <class T, std::convertible_to<T> U>
constexpr Vec<4, T>& operator*=(Vec<4, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	a.x *= scalar;
	a.y *= scalar;
	a.z *= scalar;
	a.w *= scalar;
	return a;
}
template <class T>
constexpr Vec<4, T>& operator/=(Vec<4, T>& a, const Vec<4, T>& b) {
	a.x /= b.x;
	a.y /= b.y;
	a.z /= b.z;
	a.w /= b.w;
	return a;
}
template <class T, std::convertible_to<T> U>
constexpr Vec<4, T>& operator/=(Vec<4, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	a.x /= scalar;
	a.y /= scalar;
	a.z /= scalar;
	a.w /= scalar;
	return a;
}

template <class T>
constexpr Vec<4, T> operator+(const Vec<4, T>& a, const Vec<4, T>& b) {
	return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
}
template <class T>
constexpr Vec<4, T> operator-(const Vec<4, T>& a, const Vec<4, T>& b) {
	return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
}
template <class T>
constexpr Vec<4, T> operator*(const Vec<4, T>& a, const Vec<4, T>& b) {
	return { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<4, T> operator*(const Vec<4, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	return { a.x * scalar, a.y * scalar, a.z * scalar, a.w * scalar };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<4, T> operator*(U s, const Vec<4, T>& a) {
	const T scalar = static_cast<T>(s);
	return { scalar * a.x, scalar * a.y, scalar * a.z, scalar * a.w };
}
template <class T>
constexpr Vec<4, T> operator/(const Vec<4, T>& a, const Vec<4, T>& b) {
	return { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w };
}
template <class T, std::convertible_to<T> U>
constexpr Vec<4, T> operator/(const Vec<4, T>& a, U s) {
	const T scalar = static_cast<T>(s);
	return { a.x / scalar, a.y / scalar, a.z / scalar, a.w / scalar };
}
template <class T>
constexpr Vec<4, T> operator-(const Vec<4, T>& v) {
	return { -v.x, -v.y, -v.z, -v.w };
}

// ################ Matrix Implementation ################

// column major
template <size_t R, size_t C, class T = f32>
class Mat {
	static_assert(C >= 1 && R >= 1, "tx::Mat: R and C must both be >= 1.");

private:
	using vec = Vec<R, T>;

public:
	// ================ Construction ================

	template <std::same_as<vec>... Ts>
	    requires(sizeof...(Ts) == C)
	constexpr Mat(Ts... columns) : data{ columns... } {}
	constexpr Mat() = default;

	// ================ Methods ================

	/**
	 * Fill the diagonal elements with @param scalar and everything else 0
	 */
	static constexpr Mat diagonal(T scalar) {
		Mat mat;
		for (u32 i = 0; i < std::min(R, C); i++)
			mat.data[i][i] = scalar;
		return mat;
	}
	/**
	 * Fill the diagonal elements with it's respective component in @param diag
	 * and everything else 0
	 */
	static constexpr Mat diagonal(Vec<std::min(R, C), T> diag) {
		Mat mat;
		for (u32 i = 0; i < std::min(R, C); i++)
			mat.data[i][i] = diag[i];
		return mat;
	}

	template <std::same_as<Vec<C, T>>... Ts>
	    requires(sizeof...(Ts) == R)
	static constexpr Mat fromRows(Ts... rows) {
		return [&]<size_t... Is>(std::index_sequence<Is...>) {
			Mat mat;
			(mat.setRow(Is, rows), ...);
			return mat;
		}(std::make_index_sequence<R>());
	}

public:
	// ================ Public Interface ================

	template <class Self>
	[[nodiscard]] constexpr tx::const_propagate<Self, vec>&
	column(this Self&& self, u32 index) {
		// DevNote: Add assert
		return self.data[index];
	}
	template <class Self>
	[[nodiscard]] constexpr tx::const_propagate<Self, vec>&
	operator[](this Self&& self, u32 index) {
		return self.column(index);
	}

	[[nodiscard]] constexpr Vec<C, T> row(u32 r) const {
		Vec<C, T> result;
		for (u32 c = 0; c < C; c++) result[c] = data[c][r];
		return result;
	}
	constexpr void setRow(u32 r, const Vec<C, T>& v) {
		for (u32 c = 0; c < C; c++) data[c][r] = v[c];
	}

	bool operator==(const Mat&) const = default;

private:
	std::array<vec, C> data{};
};

// ================ Operators ================

template <size_t R, size_t C, class T>
constexpr Mat<R, C, T>& operator+=(Mat<R, C, T>& a, const Mat<R, C, T>& b) {
	for (u32 c = 0; c < C; c++) a[c] += b[c];
	return a;
}
template <size_t R, size_t C, class T>
constexpr Mat<R, C, T> operator+(Mat<R, C, T> a, const Mat<R, C, T>& b) {
	return a += b;
}

template <size_t R, size_t C, class T>
constexpr Vec<R, T> operator*(const Mat<R, C, T>& m, const Vec<C, T>& v) {
	Vec<R, T> result{};
	for (u32 c = 0; c < C; c++) result += m[c] * v[c];
	return result;
}
template <size_t R, size_t C, size_t K, class T>
constexpr Mat<R, C, T> operator*(const Mat<R, K, T>& a, const Mat<K, C, T>& b) {
	Mat<R, C, T> result{};
	for (u32 i = 0; i < C; i++) result[i] = a * b[i];
	return result;
}
template <size_t R, size_t C, class T>
constexpr Mat<R, C, T>& operator*=(Mat<R, C, T>& a, const Mat<C, C, T>& b) {
	a = a * b;
	return a;
}

// ################ Utility ################

inline namespace primitives {
using vec2 = Vec<2, f32>;
using dvec2 = Vec<2, f64>;
using ivec2 = Vec<2, i32>;
using uvec2 = Vec<2, u32>;

using vec3 = Vec<3, f32>;
using dvec3 = Vec<3, f64>;
using ivec3 = Vec<3, i32>;
using uvec3 = Vec<3, u32>;

using vec4 = Vec<4, f32>;
using dvec4 = Vec<4, f64>;
using ivec4 = Vec<4, i32>;
using uvec4 = Vec<4, u32>;

using mat2 = Mat<2, 2, f32>;
using mat3 = Mat<3, 3, f32>;
using mat4 = Mat<4, 4, f32>;
} // namespace primitives
using Coord = ivec2;

inline std::ostream& operator<<(std::ostream& in_cout, const vec2& in_vec2) {
	in_cout << "( " << in_vec2.x << ", " << in_vec2.y << " )";
	return in_cout;
}
inline std::ostream& operator<<(std::ostream& in_cout, const Coord& in_coord) {
	in_cout << "( " << in_coord.x << ", " << in_coord.y << " )";
	return in_cout;
}

// ################ Constants ################
// clang-format off

inline constexpr vec2 IHat      {1.0f, 0.0f};
inline constexpr vec2 JHat      {0.0f, 1.0f};
inline constexpr vec2 Origin    {0.0f, 0.0f};
inline constexpr vec2 InvalidVec{NAN , NAN };

inline constexpr vec2 directionVec[] = {
    {  1.0f,  0.0f },
    {  1.0f,  1.0f },
    {  0.0f,  1.0f },
    { -1.0f,  1.0f },
    { -1.0f,  0.0f },
    { -1.0f, -1.0f },
    {  0.0f, -1.0f },
    {  1.0f, -1.0f }
};

inline constexpr Coord _8wayIncrement[] = {
    {  1,  0 },
    {  1,  1 },
    {  0,  1 },
    { -1,  1 },
    { -1,  0 },
    { -1, -1 },
    {  0, -1 },
    {  1, -1 }
};
inline constexpr Coord _4wayIncrement[] = {
	{  1,  0 },
	{ -1,  0 },
	{  0,  1 },
	{  0, -1 }
};
inline constexpr int _2wayIncrement[] = {
	1, -1
};
inline constexpr Coord CoordOrigin{ 0, 0 };
// clang-format on
} // namespace tx


#include <functional>
// std::hash specialization so tx::Coord can be used in std::unordered_map
namespace std {
template <>
struct hash<tx::Coord> {
	size_t operator()(const tx::Coord& c) const noexcept {
		size_t h1 = std::hash<int>{}(c.x);
		size_t h2 = std::hash<int>{}(c.y);
		// Standard hash combining algorithm (from Boost)
		return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
	}
};
} // namespace std

#include "tx/type_traits.hpp"
namespace tx {
template <>
struct type_enum<vec2> {
	static constexpr TypeEnum value = TypeEnum::Vec2;
};
template <>
struct type_enum<Coord> {
	static constexpr TypeEnum value = TypeEnum::Coord;
};

template <>
struct enum_type<TypeEnum::Vec2> {
	using type = vec2;
};
template <>
struct enum_type<TypeEnum::Coord> {
	using type = Coord;
};
} // namespace tx