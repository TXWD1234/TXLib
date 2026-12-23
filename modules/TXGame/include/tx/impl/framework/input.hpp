// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/math.h"
#include "tx/impl/framework/input_enums.hpp"
#include <utility>

namespace tx::gm {

namespace impl {
struct WindowContext;

// direct glfw call wrapper
struct InputInterface {
	static bool keyDown(impl::WindowContext*, InputKey key);
	static bool mouseDown(impl::WindowContext*, InputMouse mouse);

	static dvec2 mousePos(impl::WindowContext*);
	static void mouseLock(impl::WindowContext*);
	static void mouseHide(impl::WindowContext*);
	static void mouseNormal(impl::WindowContext*);
};
// input state manager
// a persistent member of Framework
struct InputContext {
	InputContext(WindowContext* window_) : window(window_) {}

	// input state
	bool first = true;
	dvec2 mouseLastPos;
	dvec2 mousePos;

	void update() {
		mouseLastPos = std::exchange(
		    mousePos, InputInterface::mousePos(window));
		if (first) {
			first = false;
			mouseLastPos = mousePos;
		}
	}
	void poll() const;

	WindowContext* window = nullptr;
};
} // namespace impl

class Input;
namespace impl {
Input framework_makeInput(impl::InputContext&);
}

// lightweight user handle interface
class Input {
	friend Input impl::framework_makeInput(impl::InputContext&);

public:
	bool keyDown(InputKey key) const { return impl::InputInterface::keyDown(m_context->window, key); }
	bool mouseDown(InputMouse mouse) const { return impl::InputInterface::mouseDown(m_context->window, mouse); }
	void mouseLock() { impl::InputInterface::mouseLock(m_context->window); }
	void mouseHide() { impl::InputInterface::mouseHide(m_context->window); }
	void mouseNormal() { impl::InputInterface::mouseNormal(m_context->window); }

	dvec2 mousePos() const { return m_context->mousePos; }
	dvec2 mouseDelta() const { return m_context->mousePos - m_context->mouseLastPos; }

	void onKey(std::function<void(InputKey, InputAction, InputMod)>);
	void onScroll(std::function<void(f64)>);

private:
	impl::InputContext* m_context = nullptr;
	Input(impl::InputContext& context) : m_context(&context) {}
};

namespace impl {
inline Input framework_makeInput(impl::InputContext& context) { return Input(context); }
} // namespace impl

} // namespace tx::gm