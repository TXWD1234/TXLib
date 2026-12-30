// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXData

#pragma once
#include "tx/basic_types.hpp"
#include "tx/impl/basic_storage.hpp"
#include <concepts>
#include <utility>
#include <span>

namespace tx {
/**
 * Consumption Buffer / Consume Array. Elements are deleted after extraction.
 * Intended to be used for one time consumption register, application such as
 * randomized generation.
 * Note: 
 * - Values in the provided buffer should already be created.
 * - After any consumption, the array becomes unordered.
 */
template <class T>
    requires std::movable<T>
class ConsumeArrayOverlay {
public:
	// ================ Lifetime ================

	ConsumeArrayOverlay(T* bufferPtr, u32 bufferSize)
	    : m_state({ bufferPtr, bufferSize }, bufferSize) {}
	ConsumeArrayOverlay(std::span<T> buffer)
	    : ConsumeArrayOverlay(buffer.data(), buffer.size()) {}

public:
	// ================ Public Interface ================

	[[nodiscard]] constexpr std::span<T> span() { return m_state.data; }
	[[nodiscard]] constexpr std::span<const T> span() const { return m_state.data; }

	// element is deleted after the function is called
	[[nodiscard]] constexpr T consume(u32 index) {
		T temp = std::move(m_state.data[index]);
		m_state.data[index] = std::move(m_state.data[--m_state.back]);
		return temp;
	}

	[[nodiscard]] constexpr u32 size() const { return m_state.back; }
	[[nodiscard]] constexpr bool empty() const { return !m_state.back; }
	[[nodiscard]] constexpr u32 capacity() const { return m_state.data.size; }

private:
	struct State_impl {
		tx::BasicSpan<T> data;
		u32 back;
	} m_state;
};
} // namespace tx