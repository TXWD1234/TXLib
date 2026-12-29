// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXData

#pragma once
#include <memory>
#include <iterator>
#include <cstddef>

namespace tx::impl {
// Basically std::view_interface but for containers.
// Avoid using std::view_interface and prefer this instead when making
// containers that owns memory, for semantic clarity and safety.
template <class Derived>
class ContainerViewingInterface {
	constexpr Derived& self() noexcept { return static_cast<Derived&>(*this); }
	constexpr const Derived& self() const noexcept { return static_cast<const Derived&>(*this); }

public:
	[[nodiscard]] constexpr bool empty() const {
		return self().begin() == self().end();
	}

	[[nodiscard]] constexpr size_t size() const {
		return self().end() - self().begin();
	}

	[[nodiscard]] constexpr decltype(auto) front() { return *self().begin(); }
	[[nodiscard]] constexpr decltype(auto) front() const { return *self().begin(); }

	[[nodiscard]] constexpr decltype(auto) back() { return *(self().end() - 1); }
	[[nodiscard]] constexpr decltype(auto) back() const { return *(self().end() - 1); }

	template <class Index>
	constexpr decltype(auto) operator[](Index&& idx) {
		return self().begin()[idx];
	}

	template <class Index>
	constexpr decltype(auto) operator[](Index&& idx) const {
		return self().begin()[idx];
	}

	[[nodiscard]] constexpr auto data()
	    requires requires(Derived& c) {
			{c.begin()} -> std::contiguous_iterator; }
	{ return std::to_address(self().begin()); }
	[[nodiscard]] constexpr auto data() const
	    requires requires(const Derived& c) {
			{c.begin()} -> std::contiguous_iterator; }
	{ return std::to_address(self().begin()); }
};
} // namespace tx::impl