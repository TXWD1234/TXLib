// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXData

#pragma once
#include "tx/impl/parted_view.hpp"
#include "tx/impl/container_viewing_interface.hpp"
#include "tx/impl/data_utils.hpp"
#include "tx/impl/basic_storage.hpp"
#include "tx/basic_types.hpp"
#include "tx/type_traits.hpp"
#include <stdexcept>
#include <span>

namespace tx {
template <class T>
class AlternatingBufferOverlay
    : public impl::ContainerViewingInterface<
          AlternatingBufferOverlay<T>> {
private:
	using View = UniformPartedView<T>;

public:
	struct Parameters {
		// the expected count of sub buffers the aggregate buffer will be
		// divided into
		u32 bufferCount = 2;
	};

	/// @param aggregateBufferPtr the aggregate buffer assigned to this overlay
	/// @param aggregateBufferSize the size of the provided buffer (in element)
	///
	/// If bufferSize / bufferCount is not an exact fit, the leftover memory
	/// will simply be discarded. Such case should be avoided.
	AlternatingBufferOverlay(
	    T* aggregateBufferPtr, u32 aggregateBufferSize, Parameters param = {})
	    : m_buffer(aggregateBufferPtr, aggregateBufferSize),
	      m_bufferSize(aggregateBufferSize),
	      m_bufferCount(param.bufferCount) {
		if (param.bufferCount == 0) throw std::runtime_error(
			"tx::AlternatingBufferOverlay: Bad construction. "
			"param.bufferCount must not be 0.");
		m_bufferSize /= param.bufferCount;
	}
	AlternatingBufferOverlay(std::span<T> aggregateBuffer, Parameters param = {})
	    : AlternatingBufferOverlay(
	          aggregateBuffer.data(), static_cast<u32>(aggregateBuffer.size()),
	          param) {}

public:
	// ================ Public Interface ================

	[[nodiscard]] static constexpr u32 findAggregateSize(
	    u32 bufferSize, u32 bufferCount = 2) noexcept {
		return bufferSize * bufferCount;
	}

	template <class Self>
	[[nodiscard]] constexpr std::span<tx::const_propagate<Self, T>>
	buffer(this Self&& self, i32 index = 0) noexcept {
		return View::at(impl::findSignedWrappedPhysIndex(
		                    self.m_index + index, static_cast<i32>(self.m_bufferCount)),
		                self.m_buffer.data, self.m_bufferSize);
	}
	constexpr std::span<T> swap() noexcept {
		m_index = (m_index + 1) % static_cast<i32>(m_bufferCount);
		return buffer();
	}

	template <class Self>
	[[nodiscard]] constexpr auto begin(
	    this Self&& self) noexcept { return self.buffer().begin(); }
	template <class Self>
	[[nodiscard]] constexpr auto end(
	    this Self&& self) noexcept { return self.buffer().end(); }

private:
	tx::BasicSpan<T> m_buffer; // aggregate buffer
	i32 m_index = 0;
	u32 m_bufferSize = 0, m_bufferCount = 0; // sub buffer
};
} // namespace tx