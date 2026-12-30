// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXData

#pragma once
#include "tx/impl/numeric_utils.hpp"
#include "tx/impl/allocator.hpp"
#include "tx/basic_types.hpp"
#include "tx/exception.hpp"
#include "tx/type_traits.hpp"
#include <climits>
#include <concepts>
#include <memory>
#include <cstring>
#include <numeric>
#include <utility>

namespace tx {
// ################ General Utilities ################

// ================ Index Arithmetic ================

struct IndexRange {
	u32 offset = 0;
	u32 size = 0;

	[[nodiscard]] constexpr u32 begin() const noexcept { return offset; }
	[[nodiscard]] constexpr u32 end() const noexcept { return offset + size; }
	[[nodiscard]] constexpr bool empty() const noexcept { return size == 0; }

	[[nodiscard]] constexpr static IndexRange fromBounds(
	    u32 begin, u32 end) noexcept { return IndexRange{ begin, end - begin }; }
	[[nodiscard]] constexpr static IndexRange fromSize(
	    u32 offset, u32 size) noexcept { return IndexRange{ offset, size }; }
};

template <std::input_iterator It>
constexpr u32 findIteratorIndex(It begin, It it) {
	return static_cast<u32>(std::distance(begin, it));
}

namespace impl {
inline constexpr u32 ByteSize = 8;

// @param size must be power of 2
template <std::unsigned_integral T>
[[nodiscard]] constexpr T findPowTwoWrappedPhysIndex(T index, T size) {
	impl::assert_impl(
	    [&] { return tx::isPowTwo(size); },
	    [=] { return std::format(
		          "Invalid parameter. Size must be power of 2. "
		          "size = {}",
		          size); });
	return index & (size - (T)1);
}
/// assumes @param size is not 0
template <std::unsigned_integral T>
[[nodiscard]] constexpr T findWrappedPhysIndex(T index, T size) noexcept {
	return index % size;
}
/// assumes @param size is not 0
template <std::signed_integral T>
[[nodiscard]] constexpr T findSignedWrappedPhysIndex(T index, T size) noexcept {
	T rem = index % size;
	T mask = rem >> (sizeof(T) * CHAR_BIT - 1); // rem < 0 ? 0xFFFFFFFF : 0x0
	return rem + (size & mask);
}
} // namespace impl

// ================ Memory Management ================

template <class T,
          tx::invocable_r<T*, u32> AllocFunc,
          std::invocable<T*, u32> DeallocFunc>
inline T* resize(
    T*& data, u32 currentSize,
    u32 targetCapacity, u32 currentCapacity,
    AllocFunc&& allocFunc, DeallocFunc&& deallocFunc) {
	if (targetCapacity < currentSize) return data;

	T* newData = allocFunc(targetCapacity);

	if (data) {
		std::uninitialized_move(data, data + currentSize, newData);
		std::destroy(data, data + currentSize);
		deallocFunc(data, currentCapacity);
	}

	data = newData;
	return data;
}

template <class T,
          tx::allocator Allocator = std::allocator<T>,
          class AllocatorTrait = std::allocator_traits<Allocator>>
    requires tx::allocator_trait<AllocatorTrait>
inline T* resize(
    T*& data, u32 currentSize,
    u32 targetSize, u32 currentCapacity,
    Allocator alloc = Allocator()) {
	using alloc_t = typename AllocatorTrait::template rebind_alloc<T>;
	using alloc_traits = typename AllocatorTrait::template rebind_traits<T>;
	alloc_t bound_alloc = alloc_t(alloc);

	return resize(
	    data, currentSize, targetSize, currentCapacity,
	    [&](u32 size) { return alloc_traits::allocate(bound_alloc, size); },
	    [&](T* ptr, u32 size) { alloc_traits::deallocate(bound_alloc, ptr, size); });
}

// Wrapper function that groups std::uninitialized_move and std::destroy
// @return the last iterator of the destination
template <typename InputIt, typename ForwardIt>
inline ForwardIt uninitialized_relocate(InputIt first, InputIt last, ForwardIt destFirst) {
	ForwardIt destLast = std::uninitialized_move(first, last, destFirst);
	std::destroy(first, last);
	return destLast;
}

// ================ Raw Memory Methods ================

namespace impl {
// std::launder(reinterpret_cast<T*>(ptr))
template <class T>
inline T* at(u8* ptr) {
	return std::launder(reinterpret_cast<T*>(ptr));
}
// std::launder(reinterpret_cast<const T*>(ptr))
template <class T>
inline const T* at(const u8* ptr) {
	return std::launder(reinterpret_cast<const T*>(ptr));
}
// std::bit_cast but for raw pointers
// memcpy(&ret, ptr, sizeof(T))
// read only
template <class T>
inline T as(const u8* ptr) {
	T ret;
	std::memcpy(&ret, ptr, sizeof(T));
	return ret;
}

// wrapper of std::construct_at
template <class T, class... Args>
    requires std::constructible_from<T, Args...>
inline T* construct(u8* ptr, Args&&... args) {
	return std::construct_at(
	    reinterpret_cast<T*>(ptr), std::forward<Args>(args)...);
}

template <class T, class... Args>
    requires std::constructible_from<T, Args...> &&
	         std::assignable_from<T&, T>
constexpr T& reconstruct(T& obj, Args&&... args) {
	return (obj = T(std::forward<Args>(args)...));
}
} // namespace impl

// ================ Algorithms ================

namespace impl {
template <class CompFunc, class AT, class BT>
concept comparison_func =
    tx::invocable_r<CompFunc, bool, const BT&, const AT&> &&
    tx::invocable_r<CompFunc, bool, const AT&, const BT&>;
template <class AT, class BT, comparison_func<AT, BT> CompFunc>
constexpr bool isSame(const AT& a, const BT& b, CompFunc&& cmp) {
	return !cmp(a, b) && !cmp(b, a);
}
} // namespace impl

// buffer must be sorted
// not found returns 0xFFFFFFFF
template <class T, class BT,
          impl::comparison_func<T, BT> CompFunc = std::less<>>
constexpr u32 binarySearch(
    const T& val,
    BT* bufferPtr, u32 bufferSize,
    CompFunc&& cmp = CompFunc{}) {
	auto it = std::lower_bound(bufferPtr, bufferPtr + bufferSize, val, cmp);
	if (it != bufferPtr + bufferSize && impl::isSame(*it, val, cmp))
		return findIteratorIndex(bufferPtr, it);
	return InvalidU32;
}

// ---------------- Unordered Remove ----------------
// swap-and-pop

/// @return new size
template <class T>
    requires std::movable<T>
constexpr u32 uremove(T* ptr, u32 size, u32 index) {
	std::swap(ptr[size - 1], ptr[index]);
	return size - 1;
}

/// remove one of the value
/// no-op if value does not exist; return @param size
/// @return new size
template <class T>
    requires std::movable<T>
constexpr u32 uremoveValue(T* ptr, u32 size, const T& val) {
	auto it = std::find(ptr, ptr + size, val);
	if (it == ptr + size) return size;
	return uremove(
	    ptr, size, tx::findIteratorIndex(ptr, it));
}

// ================ Alignment ================

constexpr size_t CacheLineSize = 64;

template <class T>
constexpr size_t CacheLineCapacity = CacheLineSize / sizeof(T);

template <class T>
struct alignas(CacheLineSize) alignas(T) CacheLineStorage {
	static constexpr size_t ElementCount =
	    std::lcm(sizeof(T), CacheLineSize) / sizeof(T);
	std::byte data[ElementCount * sizeof(T)];
};

constexpr u64 nextAlign(u64 index, u64 align) {
	impl::assert_impl(impl::assert::is_power_two(align));
	return (index + align - 1) & ~(align - 1);
}
template <class T>
constexpr u64 nextAlign(u64 index) {
	return nextAlign(index, alignof(T));
}
constexpr u8* nextAlign(u8* ptr, u64 align) {
	return reinterpret_cast<u8*>(static_cast<uintptr_t>(
	    nextAlign(reinterpret_cast<uintptr_t>(ptr), align)));
}
template <class T>
constexpr u8* nextAlign(u8* ptr) {
	return nextAlign(ptr, alignof(T));
}
template <class T>
    requires(!std::same_as<T, u8>)
constexpr T* nextAlign(T* ptr, u64 align) {
	impl::assert_impl(
	    [=] { return align >= alignof(T); },
	    [=] { return std::format(
		          "Bad align. Target align smaller then original align. "
		          "targetAlign = {}; originalAlign = {}",
		          align, alignof(T)); });
	return reinterpret_cast<T*>(
	    nextAlign(reinterpret_cast<u8*>(ptr), align));
}
template <class T, class U>
    requires(!std::same_as<T, u8> && alignof(U) >= alignof(T))
constexpr T* nextAlign(T* ptr) {
	return nextAlign(ptr, alignof(U));
}

constexpr u64 lastAlign(u64 index, u64 align) {
	impl::assert_impl(impl::assert::is_power_two(align));
	return index & ~(align - 1);
}
template <class T>
constexpr u64 lastAlign(u64 index) {
	return lastAlign(index, alignof(T));
}
constexpr u8* lastAlign(u8* ptr, u64 align) {
	return reinterpret_cast<u8*>(static_cast<uintptr_t>(
	    lastAlign(reinterpret_cast<uintptr_t>(ptr), align)));
}
template <class T>
constexpr u8* lastAlign(u8* ptr) {
	return lastAlign(ptr, alignof(T));
}

// ################ Utilities ################

// ================ Consume Buffer ================
namespace impl {
template <class T>
    requires(!std::same_as<T, u8>)
constexpr T* consumeBuffer(u8*& ptr, u32 count) {
	T* old = reinterpret_cast<T*>(ptr);
	ptr += count * sizeof(T);
	return old;
}
template <class T>
constexpr T* consumeBuffer(T*& ptr, u32 count) {
	T* old = ptr;
	ptr += count;
	return old;
}
} // namespace impl
template <class T>
    requires(!std::same_as<T, u8>)
constexpr std::span<T> consumeBuffer(u8*& buffer, u32& bufferSize, u32 count) {
	impl::assert_impl(impl::assert::bad_expansion(0, bufferSize, count * sizeof(T)));
	bufferSize -= count * sizeof(T);
	return std::span(impl::consumeBuffer<T>(buffer, count), count);
}
template <class T>
constexpr std::span<T> consumeBuffer(T*& buffer, u32& bufferSize, u32 size) {
	impl::assert_impl(impl::assert::bad_expansion(0, bufferSize, size));
	bufferSize -= size;
	return std::span(impl::consumeBuffer(buffer, size), size);
}
template <class T>
    requires(!std::same_as<T, u8>)
constexpr std::span<T> consumeBuffer(std::span<u8>& buffer, u32 count) {
	impl::assert_impl(impl::assert::bad_expansion(0, buffer.size(), count * sizeof(T)));
	T* old = reinterpret_cast<T*>(buffer.data());
	buffer = buffer.subspan(count * sizeof(T));
	return std::span(old, count);
}
template <class T>
constexpr std::span<T> consumeBuffer(std::span<T>& buffer, u32 count) {
	impl::assert_impl(impl::assert::bad_expansion(0, buffer.size(), count));

	std::span<T> old = buffer.first(count);
	buffer = buffer.subspan(count);
	return old;
}

// ================ PSA ================
/**
 * --- PSA Terminology ---
 * Inclusive PSA
 * size = N + 1, [0] = 0, [N] = sum of all N elements
 * 
 * Exclusive Begin PSA
 * size = N, [0] = 0, [N - 1] = sum of all N elements except last element
 * Can also be interpreted as storing the begin index of all elements.
 * 
 * Exclusive End PSA
 * size = N, [0] = value of the first element, [N - 1] = sum of all N elements
 * Can also be interpreted as storing the end index of all elements.
 */

/// @param array either be inclusive psa; otherwise index must not be N - 1
constexpr u32 psaDiff(const tx::index_array auto& array, u32 index) {
	return array[index + 1] - array[index];
}
/// @param array either be inclusive psa; otherwise index must not be N - 1
constexpr IndexRange psaRange(const tx::index_array auto& array, u32 index) {
	return IndexRange::fromBounds(array[index], array[index + 1]);
}
} // namespace tx