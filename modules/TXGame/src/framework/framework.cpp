// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGame

#include "tx/impl/framework/window.hpp"
#include "tx/impl/framework/framework.hpp"
#include "tx/graphics.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <chrono>
#include <functional>
#include <algorithm>

namespace tx::gm {
Framework::GLFW::GLFW() {
	if (count++ != 0) return;
	if (!glfwInit()) throw std::runtime_error(
		"tx::gm::Framework::GLFW: Failed to init GLFW.");
}
Framework::GLFW::~GLFW() {
	if (--count != 0) return;
	glfwTerminate();
}
Framework::GLAD::GLAD() {
	if (inited) return;
	if (!gl::init((void*)glfwGetProcAddress)) throw std::runtime_error(
		"tx::gm::Framework::GLAD: Failed to init GLAD.");
}

Framework::Framework(const FrameworkParameters& param)
    : m_window(std::make_unique<impl::Window>(param.Window)),
      m_param(param.MainLoop),
      m_inputContext(m_window.get()) { applyGLSettings_impl(param.Render); }
Framework::~Framework() = default;

uvec2 Framework::getWindowSize() const {
	int x, y;
	glfwGetWindowSize(m_window->handle, &x, &y);
	return uvec2{ static_cast<u32>(x),
	              static_cast<u32>(y) };
}

void Framework::run(std::function<void(Framework&)> update,
                    std::function<void(Framework&)> render) {
	m_state.last = std::chrono::steady_clock::now();

	while (!glfwWindowShouldClose(m_window->handle)) {
		m_inputContext.update();

		if (m_param.FixTickRate) {
			advanceTimeAcc_impl();
			m_state.accumulator = std::min(
			    m_state.accumulator, tickFindAccCeil_impl());
			while (m_state.accumulator >= tickFindInterval_impl()) {
				update(*this);
				m_state.accumulator -= tickFindInterval_impl();
			}
		} else {
			update(*this);
		}

		gl::clear(gl::enums::COLOR_BUFFER_BIT);

		render(*this);

		glfwSwapBuffers(m_window->handle);
	}
}
void Framework::run(std::function<void()> update,
                    std::function<void()> render) {
	run([update_ = std::move(update)](Framework&) { update_(); },
	    [render_ = std::move(render)](Framework&) { render_(); });
}

void Framework::applyGLSettings_impl(const RenderParameters& param) {
	if (param.EnableTransparent) {
		gl::enable(gl::enums::BLEND);
		gl::blendFunc(gl::enums::SRC_ALPHA,
		              gl::enums::ONE_MINUS_SRC_ALPHA);
	}
	if (!param.EnableDepthTest) {
		gl::disable(gl::enums::DEPTH_TEST);
	}
	glfwSwapInterval(param.EnableVSync); // vsync
}
} // namespace tx::gm