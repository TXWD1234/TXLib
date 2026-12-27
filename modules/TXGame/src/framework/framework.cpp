// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGame

#include "tx/impl/framework/window_context.hpp"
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
    : m_window(std::make_unique<impl::WindowContext>(param.Window)),
      m_param(param.MainLoop),
      m_inputContext(m_window.get()) { applyGLSettings_impl(param.Render); }
Framework::~Framework() = default;

void Framework::run(std::function<void(Framework&)> update,
                    std::function<void(Framework&)> render,
                    std::function<void(StatManager::Record)> stat) {
	m_state.last = std::chrono::steady_clock::now();

	while (!glfwWindowShouldClose(m_window->handle)) {
		m_inputContext.poll();

		if (m_param.FixTickRate) {
			advanceTimeAcc_impl();
			m_state.accumulator = std::min(
			    m_state.accumulator, tickFindAccCeil_impl());
			while (m_state.accumulator >= tickFindInterval_impl()) {
				m_inputContext.update();
				{
					auto _ = m_stat.update();
					update(*this);
				}
				m_state.accumulator -= tickFindInterval_impl();
			}
		} else {
			update(*this);
		}

		gl::clear(gl::enums::COLOR_BUFFER_BIT | gl::enums::DEPTH_BUFFER_BIT);

		{
			auto _ = m_stat.render();
			render(*this);
		}
		m_stat.poll(stat);

		glfwSwapBuffers(m_window->handle);
	}
}
void Framework::run(std::function<void()> update,
                    std::function<void()> render,
                    std::function<void(StatManager::Record)> stat) {
	run([update_ = std::move(update)](Framework&) { update_(); },
	    [render_ = std::move(render)](Framework&) { render_(); },
	    stat);
}

void Framework::applyGLSettings_impl(const RenderParameters& param) {
	if (param.EnableTransparent) {
		gl::enable(gl::enums::BLEND);
		gl::blendFunc(gl::enums::SRC_ALPHA,
		              gl::enums::ONE_MINUS_SRC_ALPHA);
	}
	if (param.EnableDepthTest)
		gl::enable(gl::enums::DEPTH_TEST);
	else
		gl::disable(gl::enums::DEPTH_TEST);

	glfwSwapInterval(param.EnableVSync); // vsync
}
} // namespace tx::gm