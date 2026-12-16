// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGraphics

#pragma once
#include "tx/impl/gl_core/fence_manager.hpp"
#include "tx/impl/gl_core/uniform.hpp"
#include "tx/type_traits.hpp"

namespace tx::RenderEngine {
template <tx::instantiation_of<FenceManagerBase> FMT, class... T>
inline void syncUO(FMT& fm, UniformObject<T>&... uos) {
	(uos.sync(FMSubmiter{ fm }, FMSubmiter{ fm }), ...);
}
template <class T>
struct SSBOSyncEntry {
	SSBO<T>& ssbo;
	std::span<const T> dataBuffer;
};
template <class Range, class T>
    requires std::convertible_to<Range, std::span<const T>>
SSBOSyncEntry(SSBO<T>&, Range&&) -> SSBOSyncEntry<T>;
template <tx::instantiation_of<FenceManagerBase> FMT, class... T>
inline void syncSSBO(FMT& fm, SSBOSyncEntry<T>... ssbos) {
	[&]<size_t... Is>(std::index_sequence<Is...>) {
		(ssbos.ssbo.sync(ssbos.dataBuffer, Is, FMSubmiter{ fm }, FMSubmiter{ fm }), ...);
	}(std::make_index_sequence<sizeof...(T)>());
}
} // namespace tx::RenderEngine