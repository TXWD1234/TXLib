// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/basic_types.hpp"
#include "tx/type_traits.hpp"
#include <chrono>
#include <concepts>
#include <utility>
#include <print>

namespace tx::gm {

namespace impl {
using time_point_t = std::chrono::steady_clock::time_point;
inline time_point_t now() { return std::chrono::steady_clock::now(); }
} // namespace impl

// DevNote: move to lower level

using timer_duration_t = std::chrono::duration<double, std::milli>;

template <class Callback = tx::Nothing,
          tx::instantiation_of<std::chrono::duration> Duration =
              timer_duration_t>
    requires std::invocable<Callback, Duration>
class Timer {
public:
	template <std::invocable<Duration> Func = Callback>
	Timer(Func&& f = Func{}) : cb(std::forward<Func>(f)), start(impl::now()) {}
	~Timer() { cb(duration()); }

	Timer(const Timer& other) = delete;
	Timer& operator=(const Timer& other) = delete;
	Timer(Timer&& other) = delete;
	Timer& operator=(Timer&& other) = delete;

	Duration duration() const {
		return std::chrono::
		    duration_cast<Duration>(impl::now() - start);
	}

private:
	Callback cb;
	impl::time_point_t start;
};
template <class Func>
Timer(Func&&) -> Timer<std::decay_t<Func>, timer_duration_t>;

class StatManager {
public:
	// must be called at the start of an update
	[[nodiscard]] auto update() {
		m_state.record.ups++;
		return Timer([this](timer_duration_t duration) {
			m_state.record.updateTime += duration.count();
		});
	}
	// must be called at the start of a render
	[[nodiscard]] auto render() {
		m_state.record.fps++;
		return Timer([this](timer_duration_t duration) {
			m_state.record.frameTime += duration.count();
		});
	}

	struct Record {
		u32 ups = 0;
		u32 fps = 0;
		f64 updateTime = 0.0;
		f64 frameTime = 0.0;
	};

	// likely called at the end of render
	template <std::invocable<Record> Func>
	void poll(Func&& f) {
		impl::time_point_t now = impl::now();
		if (m_state.first) {
			m_state.first = false;
			m_state.prev = now;
			return;
		}

		if (now - m_state.prev > std::chrono::seconds(1)) {
			f(report_impl());
			m_state.prev = now;
		}
	}

	static constexpr auto ReportFunc = [](Record record) {
		std::println("fps: {} | ups: {} | frameTime: {:.4f}ms | updateTime: {:.4f}ms",
		             record.fps, record.ups, record.frameTime, record.updateTime);
	};

private:
	struct State_impl {
		// record

		Record record;

		// time

		bool first = true;
		impl::time_point_t prev;
	} m_state;

private:
	// clear state & generate record
	Record report_impl() {
		Record ret = std::exchange(m_state.record, {});
		if (ret.ups > 0) ret.updateTime /= ret.ups;
		if (ret.fps > 0) ret.frameTime /= ret.fps;
		return ret;
	}
};
} // namespace tx::gm