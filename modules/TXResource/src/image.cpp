// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXResource

#include "tx/impl/image.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <utility>
#include <stdexcept>
#include <format>

namespace tx {
Image::Image(const std::filesystem::path& filePath) {
	static const bool init = [] {
		stbi_set_flip_vertically_on_load(true);
		return true;
	}();

	i32 w, h, c;
	m_data = stbi_load(
	    filePath.string().c_str(),
	    &w, &h, &c, RequiredChannelCount);
	if (!m_data) throw std::runtime_error(
		std::format("tx::Image: Failed to load image. {}", stbi_failure_reason()));
	m_meta.dimension = uvec2(w, h);
	m_meta.channelCount = c;
}
Image::~Image() {
	if (m_data) stbi_image_free(m_data);
}

Image::Image(Image&& other) noexcept
    : m_data(std::exchange(other.m_data, nullptr)),
      m_meta(std::exchange(other.m_meta, {})) {}
Image& Image::operator=(Image&& other) noexcept {
	if (this == &other) return *this;
	if (m_data) stbi_image_free(m_data);
	m_data = std::exchange(other.m_data, nullptr);
	m_meta = std::exchange(other.m_meta, {});
	return *this;
}
} // namespace tx