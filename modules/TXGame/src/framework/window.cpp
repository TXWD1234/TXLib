// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

#include "tx/impl/framework/window_context.hpp"
#include "tx/impl/framework/window.hpp"
#include "tx/math.h"
#include <GLFW/glfw3.h>

namespace tx::gm {
namespace impl {
uvec2 WindowInterface::getDimension(WindowContext* window) {
	int w, h;
	glfwGetWindowSize(window->handle, &w, &h);
	return uvec2(w, h);
}
} // namespace impl

void Window::onResize(std::function<void(uvec2)> cb) {
	m_context->WindowState.resize = cb;
}

} // namespace tx::gm