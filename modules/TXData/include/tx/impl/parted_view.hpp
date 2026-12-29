// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXData

#pragma once
#include "tx/basic_types.hpp"
#include <span>

namespace tx {
/**
 * Intentionally ignores buffer size for performance reasons.
 * It is up to the caller to guarantee the validity of the buffer.
 */
template <class T>
class UniformPartedView {
public:
	UniformPartedView() = default;
	UniformPartedView(T* data, u32 partSize) : m_data(data), m_partSize(partSize) {}

	UniformPartedView(const UniformPartedView& other) = default;
	UniformPartedView& operator=(const UniformPartedView& other) = default;
	UniformPartedView(UniformPartedView&& other) = default;
	UniformPartedView& operator=(UniformPartedView&& other) = default;

public:
	using partition = std::span<T>;

	[[nodiscard]] constexpr partition at(u32 partIndex)
	    const noexcept { return at(m_data, m_partSize, partIndex); }
	[[nodiscard]] constexpr partition operator[](u32 partIndex)
	    const noexcept { return at(partIndex); }

	[[nodiscard]] constexpr static partition at(
	    T* data, u32 partSize, u32 partIndex) noexcept {
		return std::span<T>(data + partIndex * partSize,
		                    data + partIndex * partSize + partSize);
	}

private:
	T* m_data = nullptr;
	u32 m_partSize = 0;
};
} // namespace tx