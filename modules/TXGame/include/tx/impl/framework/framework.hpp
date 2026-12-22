// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/impl/framework/parameters.hpp"
#include <memory>
#include <chrono>
#include <functional>

namespace tx::gm {

// glEnable(GL_MULTISAMPLE);

class Framework;

namespace impl {
struct Window;
struct FrameworkAccessor;
} // namespace impl

class Framework {
	friend impl::FrameworkAccessor;

public:
	Framework(const FrameworkParameters& param);
	~Framework();

public:
	// ================ Main Loop ================

	void run(std::function<void()> update,
	         std::function<void()> render);
	void run(std::function<void(Framework&)> update,
	         std::function<void(Framework&)> render);

public:
	// ================ Public Interface ================

	// time since last update
	f64 getDeltaTime() const noexcept { return m_state.accumulator; }
	f64 getAlphaTime() const noexcept { return m_state.accumulator / tickFindInterval_impl(); }

private:
	// ================ Members ================

	// context

	struct GLFW {
		GLFW();
		~GLFW();
	} glfw;
	std::unique_ptr<impl::Window> m_window;
	struct GLAD {
		GLAD();
	} glad;
	MainLoopParameters m_param;

	// state

	struct State_impl {
		std::chrono::steady_clock::time_point last;
		f64 accumulator = 0.0;
	} m_state;

private:
	// ================ Helpers ================

	f64 tickFindInterval_impl() const { return 1.0 / m_param.Tickrate; }
	f64 tickFindAccCeil_impl() const { return tickFindInterval_impl() *
	                                          m_param.AccumulatorCeiling; }

	void advanceTimeAcc_impl() {
		std::chrono::steady_clock::time_point now =
		    std::chrono::steady_clock::now();
		m_state.accumulator +=
		    std::chrono::duration<f64>(now - m_state.last).count();
		m_state.last = now;
	}
};
} // namespace tx::gm