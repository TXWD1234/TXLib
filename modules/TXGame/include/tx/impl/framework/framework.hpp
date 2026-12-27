// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/impl/framework/parameters.hpp"
#include "tx/impl/framework/input.hpp"
#include "tx/impl/framework/window.hpp"
#include "tx/impl/framework/stat_manager.hpp"
#include <memory>
#include <chrono>
#include <functional>

namespace tx::gm {

// glEnable(GL_MULTISAMPLE);

class Framework;

namespace impl {
struct WindowContext;
struct FrameworkAccessor;
} // namespace impl

class Framework {
	friend impl::FrameworkAccessor;

public:
	Framework(const FrameworkParameters& param =
	              FrameworkParameters{});
	~Framework();

public:
	// ================ Main Loop ================

	void run(std::function<void()> update,
	         std::function<void()> render,
	         std::function<void(StatManager::Record)> stat = tx::Nothing{});
	void run(std::function<void(Framework&)> update,
	         std::function<void(Framework&)> render,
	         std::function<void(StatManager::Record)> stat = tx::Nothing{});

public:
	// ================ Public Interface ================

	// ---------------- Main Loop ----------------

	// time since last update
	f64 getDeltaTime() const noexcept { return m_state.accumulator; }
	f64 getAlphaTime() const noexcept {
		return m_state.accumulator / tickFindInterval_impl();
	}

	f32 getTickRate() const { return m_param.Tickrate; }
	void setTickRate(f32 tickRate) { m_param.Tickrate = tickRate; }

	// ---------------- Input ----------------

	Input input() { return impl::framework_makeInput(m_inputContext); }

	// ---------------- Window ----------------

	Window window() { return impl::framework_makeWindow(m_window.get()); }

private:
	// ================ Members ================

	// context

	struct GLFW {
		inline static u32 count = 0;
		GLFW();
		~GLFW();
	} glfw;
	std::unique_ptr<impl::WindowContext> m_window;
	struct GLAD {
		inline static bool inited = false;
		GLAD();
	} glad;
	MainLoopParameters m_param;

	// state

	struct State_impl {
		std::chrono::steady_clock::time_point last;
		f64 accumulator = 0.0;
	} m_state;

	impl::InputContext m_inputContext;

	StatManager m_stat;

private:
	// ================ Main Loop Helpers ================

	f64 tickFindInterval_impl() const {
		return 1.0 / m_param.Tickrate;
	}
	f64 tickFindAccCeil_impl() const {
		return tickFindInterval_impl() *
		       m_param.TickAccumulatorCeiling;
	}

	void advanceTimeAcc_impl() {
		std::chrono::steady_clock::time_point now =
		    std::chrono::steady_clock::now();
		m_state.accumulator +=
		    std::chrono::duration<f64>(now - m_state.last).count();
		m_state.last = now;
	}

private:
	// ================ GL Context Settings ================

	void applyGLSettings_impl(const RenderParameters& param);
};
} // namespace tx::gm