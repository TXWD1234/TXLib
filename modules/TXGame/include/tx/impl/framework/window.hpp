// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/impl/framework/window_context.hpp"
#include "tx/math.h"

namespace tx::gm {
namespace impl {
struct WindowContext;

struct WindowInterface {
	static uvec2 getDimension(WindowContext*);
};
} // namespace impl

class Window;
namespace impl {
Window framework_makeWindow(impl::WindowContext*);
}

// lightweight user handle interface
class Window {
	friend Window impl::framework_makeWindow(impl::WindowContext*);

public:
	uvec2 getDimension() { return impl::WindowInterface::getDimension(m_context); }

	void onResize(std::function<void(uvec2)>);

private:
	impl::WindowContext* m_context;
	Window(impl::WindowContext* context) : m_context(context) {}
};

namespace impl {
inline Window framework_makeWindow(impl::WindowContext* context) { return Window(context); }
} // namespace impl

} // namespace tx::gm