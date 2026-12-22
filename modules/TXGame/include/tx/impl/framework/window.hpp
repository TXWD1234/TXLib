// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

// Internal Header: This file must only be included by .cpp files or other
// internal headers.

#pragma once
#include "tx/impl/framework/parameters.hpp"
#include <GLFW/glfw3.h>
#include <stdexcept>

namespace tx::gm::impl {
struct Window {
public:
	GLFWwindow* handle = nullptr;

public:
	// ================ Lifetime ================

	explicit Window(const WindowParameters& param) {
		using fscfg_t = WindowParameters::FullscreenConfig;

		// ================ Window Hint ================

		glfwDefaultWindowHints();

		glfwWindowHint(GLFW_SAMPLES, param.SampleCount);

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, param.GLVersionMajor);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, param.GLVersionMinor);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		glfwWindowHintString(GLFW_WAYLAND_APP_ID, param.ApplicationIdentifier.c_str());
		glfwWindowHintString(GLFW_X11_CLASS_NAME, param.ApplicationIdentifier.c_str());
		glfwWindowHintString(GLFW_X11_INSTANCE_NAME, param.ApplicationIdentifier.c_str());

		// ================ Full Screen ================

		GLFWmonitor* monitor = nullptr;
		uvec2 dimension = param.Dimension;
		if (param.Fullscreen !=
		    fscfg_t::None) {
			monitor = glfwGetPrimaryMonitor();
			const GLFWvidmode* mode =
			    monitor ? glfwGetVideoMode(monitor) : nullptr;
			if (!mode) throw std::runtime_error(
				"tx::gm::impl::Window: Failed to fetch monitor.");

			dimension.x = mode->width;
			dimension.y = mode->height;

			if (param.Fullscreen ==
			    fscfg_t::Windowed) {
				glfwWindowHint(GLFW_RED_BITS, mode->redBits);
				glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
				glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
				glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
			}
		}

		// ================ Creation ================

		handle = glfwCreateWindow(
		    dimension.x, dimension.y,
		    param.Title.c_str(),
		    monitor, nullptr);
		if (!handle) throw std::runtime_error(
			"tx::gm::impl::Window: Failed to create window.");

		// ================ Post Creation ================

		makeContextCurrent();

		if (param.Fullscreen == fscfg_t::None &&
		    glfwGetPlatform() != GLFW_PLATFORM_WAYLAND)
			glfwSetWindowPos(handle, param.Position.x, param.Position.y);
	}
	~Window() {
		if (handle) glfwDestroyWindow(handle);
	}

	Window(const Window& other) = delete;
	Window& operator=(const Window& other) = delete;
	Window(Window&& other) = delete;
	Window& operator=(Window&& other) = delete;

public:
	// ================ Public Interface ================

	void makeContextCurrent() { glfwMakeContextCurrent(handle); }
	void swapBuffers() { glfwSwapBuffers(handle); }
	void pollEvents() { glfwPollEvents(); }

public:
	// window state

	struct InputState {
		bool first = true;
		dvec2 mouseLastPos;
	} InputState;
};
} // namespace tx::gm::impl