// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

// Internal Header: This file must only be included by .cpp files or other
// internal headers.

#pragma once
#include "tx/impl/framework/parameters.hpp"
#include "tx/impl/framework/input_enums.hpp"
#include "tx/type_traits.hpp"
#include "tx/gl.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

namespace tx::gm::impl {
struct WindowContext {
public:
	GLFWwindow* handle = nullptr;

public:
	// ================ Lifetime ================

	explicit WindowContext(const WindowParameters& param) { init_impl(param); }
	~WindowContext() {
		if (handle) glfwDestroyWindow(handle);
	}

	WindowContext(const WindowContext& other) = delete;
	WindowContext& operator=(const WindowContext& other) = delete;
	WindowContext(WindowContext&& other) = delete;
	WindowContext& operator=(WindowContext&& other) = delete;

private:
	// ================ Init ================

	void init_impl(const WindowParameters& param) {
		using enum WindowParameters::FullscreenConfig;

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
		if (param.Fullscreen != None) {
			monitor = glfwGetPrimaryMonitor();
			const GLFWvidmode* mode =
			    monitor ? glfwGetVideoMode(monitor) : nullptr;
			if (!mode) throw std::runtime_error(
				"tx::gm::impl::Window: Failed to fetch monitor.");

			dimension.x = mode->width;
			dimension.y = mode->height;

			if (param.Fullscreen == Windowed) {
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

		if (param.Fullscreen == None &&
		    glfwGetPlatform() != GLFW_PLATFORM_WAYLAND)
			glfwSetWindowPos(handle, param.Position.x, param.Position.y);

		// ================ Callbacks & User Pointer ================

		glfwSetWindowUserPointer(handle, &this->WindowState);
		initResizeCallback_impl();
		initKeyCallback_impl();
		initScrollCallback_impl();
	}

	void initResizeCallback_impl() {
		glfwSetFramebufferSizeCallback(
		    handle, [](GLFWwindow* window, int width, int height) {
			    gl::viewPort(0, 0, width, height);
			    static_cast<WindowState_t*>(
			        glfwGetWindowUserPointer(window))
			        ->resize(uvec2(width, height));
		    });
	}
	void initKeyCallback_impl() {
		glfwSetKeyCallback(
		    handle, [](GLFWwindow* window, i32 key, i32, i32 action, i32 mod) {
			    static_cast<WindowState_t*>(
			        glfwGetWindowUserPointer(window))
			        ->key(static_cast<InputKey>(key),
					      static_cast<InputAction>(action),
					      static_cast<InputMod>(mod));
		    });
	}
	void initScrollCallback_impl() {
		glfwSetScrollCallback(
		    handle, [](GLFWwindow* window, f64, f64 yoffset) {
			    static_cast<WindowState_t*>(
			        glfwGetWindowUserPointer(window))
			        ->scroll(yoffset);
		    });
	}

public:
	// ================ Public Interface ================

	void makeContextCurrent() { glfwMakeContextCurrent(handle); }
	void swapBuffers() { glfwSwapBuffers(handle); }
	void pollEvents() { glfwPollEvents(); }

public:
	// ================ State ================

	struct InputState_t {
		bool first = true;
		dvec2 mouseLastPos;
	} InputState;

	// glfw user pointer
	struct WindowState_t {
		// callbacks
		/**
		 * The context of the callbacks are intentionally not provided for
		 * implementation simplicity and specialization.
		 * Any context required by the callback function are intended for the
		 * user to capture by themselves.
		 */

		std::function<void(uvec2)> resize = tx::Nothing{};

		std::function<void(InputKey, InputAction, InputMod)> key = tx::Nothing{};
		std::function<void(f64)> scroll = tx::Nothing{};
	} WindowState;
};
} // namespace tx::gm::impl