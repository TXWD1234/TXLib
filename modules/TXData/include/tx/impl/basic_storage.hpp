// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXData

#pragma once
#include "tx/impl/allocator.hpp"
#include "tx/basic_types.hpp"
#include <memory>
#include <span>

namespace tx {
/**
 * @brief A basic RAII wrapper for heap memory
 */
template <class T, tx::allocator Allocator = std::allocator<T>>
struct BasicStorage {
	using traits = tx::typed_allocator_traits<Allocator, T>;
	using value_type = T;

	BasicStorage(u32 size, const Allocator& alloc = Allocator{})
	    : data(traits::allocate(alloc, size)),
	      size(size), allocator(alloc) {}
	BasicStorage() = default;
	~BasicStorage() { destruct_impl(); }

	BasicStorage(const BasicStorage&) = delete;
	BasicStorage& operator=(const BasicStorage&) = delete;
	BasicStorage(BasicStorage&& other)
	    : data(other.data), size(other.size), allocator(other.allocator) {
		other.null_impl();
	}
	BasicStorage& operator=(BasicStorage&& other) {
		if (this == &other) return *this;
		destruct_impl();
		data = other.data;
		size = other.size;
		allocator = other.allocator;
		other.null_impl();
		return *this;
	}

	operator std::span<T>() const { return std::span<T>(data, data + size); }

	T* data = nullptr;
	u32 size = 0;
	[[no_unique_address]] Allocator allocator;

private:
	void null_impl() {
		data = nullptr;
		size = 0;
	}
	void destruct_impl() {
		if (data) traits::deallocate(allocator, data, size);
	}
};
/**
 * note: allocator POCMA stubbed and potentially will not be implemented.
 */
template <class T>
struct BasicSpan {
	BasicSpan() = default;
	BasicSpan(T* begin, T* end)
	    : data(begin), size(static_cast<u32>(end - begin)) {}
	BasicSpan(std::span<T> buffer)
	    : data(buffer.data()), size(buffer.size()) {}
	template <class A>
	BasicSpan(const BasicStorage<T, A>& buffer)
	    : data(buffer.data), size(buffer.size) {}

	BasicSpan& operator=(std::span<T> buffer) {
		data = buffer.data();
		size = buffer.size();
	}
	template <class A>
	BasicSpan& operator=(const BasicStorage<T, A>& buffer) {
		data = buffer.data;
		size = buffer.size;
	}

	bool operator==(const BasicSpan<T>& other) const {
		return other.data == data && other.size == size;
	}

	operator std::span<T>() const { return std::span<T>(data, data + size); }

	T* data = nullptr;
	u32 size = 0;
};
} // namespace tx