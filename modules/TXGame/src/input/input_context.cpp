// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

#include "tx/impl/input/input_context.hpp"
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

bool InputContext::keyDown(InputKey key) {
	return glfwGetKey(m_window->handle, static_cast<int>(key));
}
bool InputContext::mouseDown(InputMouse mouse) {
	return glfwGetMouseButton(
	    m_window->handle, static_cast<int>(mouse));
}

dvec2 InputContext::mousePos() {
	dvec2 ret;
	glfwGetCursorPos(m_window->handle, &ret.x, &ret.y);
	return ret;
}

} // namespace tx::gm