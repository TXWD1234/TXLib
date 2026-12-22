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
	std::cout << "Initializing GLFW...\n";
	if (!glfwInit()) {
		std::cerr << "[FatalError]: Failed to init GLFW.\n";
		throw std::runtime_error(
		    "tx::gm::Framework::GLFW: Failed to init GLFW.");
	}
}
Framework::GLFW::~GLFW() { glfwTerminate(); }
Framework::GLAD::GLAD() {
	std::cout << "Initializing GLAD...\n";
	if (!gl::init((void*)glfwGetProcAddress)) {
		std::cerr << "[FatalError]: Failed to init GLAD.\n";
		throw std::runtime_error(
		    "tx::gm::Framework::GLAD: Failed to init GLAD.");
	}
}

Framework::Framework(const FrameworkParameters& param)
    : m_window(std::make_unique<impl::Window>(param.Window)),
      m_param(param.MainLoop) {}
Framework::~Framework() = default;

void Framework::run(std::function<void(Framework&)> update,
                    std::function<void(Framework&)> render) {
	m_state.last = std::chrono::steady_clock::now();

	while (!glfwWindowShouldClose(m_window->handle)) {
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
		glfwPollEvents();
	}
}
void Framework::run(std::function<void()> update,
                    std::function<void()> render) {
	run([update_ = std::move(update)](Framework&) { update_(); },
	    [render_ = std::move(render)](Framework&) { render_(); });
}
} // namespace tx::gm