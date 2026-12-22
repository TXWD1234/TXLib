// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

// Internal Header: This file must only be included by .cpp files or other
// internal headers.

#pragma once
#include "tx/impl/framework/framework.hpp"
#include "tx/impl/framework/window.hpp"

namespace tx::gm::impl {
struct FrameworkAccessor {
	static Window* window(Framework& fw) { return fw.m_window.get(); }
};
} // namespace tx::gm::impl