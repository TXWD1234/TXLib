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

	bool empty() const { return size == 0; }
	T* begin() { return data; }
	const T* begin() const { return data; }
	T* end() { return data + size; }
	const T* end() const { return data + size; }
	T& front() { return *data; }
	const T& front() const { return *data; }
	T& back() { return *(data + size - 1); }
	const T& back() const { return *(data + size - 1); }
	T& operator[](u32 index) { return data[index]; }
	const T& operator[](u32 index) const { return data[index]; }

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
	BasicSpan(T* data_, u32 size_)
	    : data(data_), size(size_) {}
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
		return *this;
	}
	template <class A>
	BasicSpan& operator=(const BasicStorage<T, A>& buffer) {
		data = buffer.data;
		size = buffer.size;
		return *this;
	}

	bool operator==(const BasicSpan<T>& other) const {
		return other.data == data && other.size == size;
	}

	operator std::span<T>() const { return std::span<T>(data, data + size); }

	bool empty() const { return size == 0; }
	T* begin() { return data; }
	const T* begin() const { return data; }
	T* end() { return data + size; }
	const T* end() const { return data + size; }
	T& front() { return *data; }
	const T& front() const { return *data; }
	T& back() { return *(data + size - 1); }
	const T& back() const { return *(data + size - 1); }
	T& operator[](u32 index) { return data[index]; }
	const T& operator[](u32 index) const { return data[index]; }

	T* data = nullptr;
	u32 size = 0;
};
} // namespace tx