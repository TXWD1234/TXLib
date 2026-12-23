// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXResource

#pragma once
#include "tx/math.h"
#include <span>
#include <filesystem>

namespace tx {

class Image {
private:
	static constexpr u8 RequiredChannelCount = 4;

public:
	Image(const std::filesystem::path& filePath);
	~Image();

	Image(const Image&) = delete;
	Image& operator=(const Image&) = delete;
	Image(Image&& other) noexcept;
	Image& operator=(Image&& other) noexcept;

	u8* data() { return m_data; };
	const u8* data() const { return m_data; };
	u32 size() const {
		return m_meta.dimension.x * m_meta.dimension.y *
		       RequiredChannelCount;
	}
	std::span<u8> span() { return std::span<u8>(m_data, size()); }
	std::span<const u8> span() const { return std::span<const u8>(m_data, size()); }

	uvec2 dimension() const { return m_meta.dimension; }
	u8 channelCount() const { return m_meta.channelCount; };
	bool valid() const { return m_data; }

private:
	u8* m_data = nullptr;
	struct Meta_impl {
		uvec2 dimension{};
		u8 channelCount{};
	} m_meta;
};
} // namespace tx