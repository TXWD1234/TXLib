// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

#include "tx/impl/framework/input.hpp"
#include "tx/impl/framework/window_context.hpp"
#include <GLFW/glfw3.h>

namespace tx::gm {
// clang-format off
static_assert(static_cast<int>(InputKey   ::A      ) == GLFW_KEY_A     );
static_assert(static_cast<int>(InputKey   ::Escape ) == GLFW_KEY_ESCAPE);
static_assert(static_cast<int>(InputKey   ::Menu   ) == GLFW_KEY_MENU  );
static_assert(static_cast<int>(InputAction::Release) == GLFW_RELEASE   );
static_assert(static_cast<int>(InputAction::Press  ) == GLFW_PRESS     );
static_assert(static_cast<int>(InputMod   ::Shift  ) == GLFW_MOD_SHIFT );
// clang-format on

namespace impl {
bool InputInterface::keyDown(impl::WindowContext* window, InputKey key) {
	return glfwGetKey(window->handle, static_cast<int>(key));
}
bool InputInterface::mouseDown(impl::WindowContext* window, InputMouse mouse) {
	return glfwGetMouseButton(window->handle, static_cast<int>(mouse));
}
dvec2 InputInterface::mousePos(impl::WindowContext* window) {
	dvec2 ret;
	glfwGetCursorPos(window->handle, &ret.x, &ret.y);
	return ret;
}
void InputInterface::mouseLock(impl::WindowContext* window) {
	glfwSetInputMode(window->handle, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}
void InputInterface::mouseHide(impl::WindowContext* window) {
	glfwSetInputMode(window->handle, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
}
void InputInterface::mouseNormal(impl::WindowContext* window) {
	glfwSetInputMode(window->handle, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void InputContext::poll() const { window->pollEvents(); }
} // namespace impl

void Input::onKey(std::function<void(InputKey, InputAction, InputMod)> cb) {
	m_context->window->WindowState.key = cb;
}
void Input::onScroll(std::function<void(f64)> cb) {
	m_context->window->WindowState.scroll = cb;
}


} // namespace tx::gm