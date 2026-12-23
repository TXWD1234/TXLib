// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/basic_types.hpp"
#include "tx/impl/framework/window_context.hpp"
#include <utility>

namespace tx::gm {
// ================ Enums ================
// clang-format off

// event
enum class InputAction : u32 {
	Release = 0,
	Press   = 1,
	Repeat  = 2  
};
// key
enum class InputKey : u32 {
	Invalid       = tx::InvalidU32,
	/* Printable keys */
	Space         = 32,
	Apostrophe    = 39,  /* ' */
	Comma         = 44,  /* , */
	Minus         = 45,  /* - */
	Period        = 46,  /* . */
	Slash         = 47,  /* / */
	Num_0         = 48,
	Num_1         = 49,
	Num_2         = 50,
	Num_3         = 51,
	Num_4         = 52,
	Num_5         = 53,
	Num_6         = 54,
	Num_7         = 55,
	Num_8         = 56,
	Num_9         = 57,
	SemiColon     = 59,  /* ; */
	Equal         = 61,  /* = */
	LeftBracket   = 91,  /* [ */
	BackSlash     = 92,  /* \ */
	RightBracket  = 93,  /* ] */
	GraveAccent   = 96,  /* ` */

	A             = 65,
	B             = 66,
	C             = 67,
	D             = 68,
	E             = 69,
	F             = 70,
	G             = 71,
	H             = 72,
	I             = 73,
	J             = 74,
	K             = 75,
	L             = 76,
	M             = 77,
	N             = 78,
	O             = 79,
	P             = 80,
	Q             = 81,
	R             = 82,
	S             = 83,
	T             = 84,
	U             = 85,
	V             = 86,
	W             = 87,
	X             = 88,
	Y             = 89,
	Z             = 90,

	/* Function keys */
	Escape        = 256,
	Enter         = 257,
	Tab           = 258,
	Backspace     = 259,
	Insert        = 260,
	Delete        = 261,
	Right         = 262,
	Left          = 263,
	Down          = 264,
	Up            = 265,
	PageUp        = 266,
	PageDown      = 267,
	Home          = 268,
	End           = 269,
	CapsLock      = 280,
	ScrollLock    = 281,
	NumLock       = 282,
	PrintScreen   = 283,
	Pause         = 284,
	F1            = 290,
	F2            = 291,
	F3            = 292,
	F4            = 293,
	F5            = 294,
	F6            = 295,
	F7            = 296,
	F8            = 297,
	F9            = 298,
	F10           = 299,
	F11           = 300,
	F12           = 301,
	F13           = 302,
	F14           = 303,
	F15           = 304,
	F16           = 305,
	F17           = 306,
	F18           = 307,
	F19           = 308,
	F20           = 309,
	F21           = 310,
	F22           = 311,
	F23           = 312,
	F24           = 313,
	F25           = 314,
	KP_Num_0      = 320, // KP stands for "Key Pad"
	KP_Num_1      = 321, // KP stands for "Key Pad"
	KP_Num_2      = 322, // KP stands for "Key Pad"
	KP_Num_3      = 323, // KP stands for "Key Pad"
	KP_Num_4      = 324, // KP stands for "Key Pad"
	KP_Num_5      = 325, // KP stands for "Key Pad"
	KP_Num_6      = 326, // KP stands for "Key Pad"
	KP_Num_7      = 327, // KP stands for "Key Pad"
	KP_Num_8      = 328, // KP stands for "Key Pad"
	KP_Num_9      = 329, // KP stands for "Key Pad"
	KP_Decimal    = 330, // KP stands for "Key Pad"
	KP_Divide     = 331, // KP stands for "Key Pad"
	KP_Multiply   = 332, // KP stands for "Key Pad"
	KP_Minus      = 333, // KP stands for "Key Pad"
	KP_Plus       = 334, // KP stands for "Key Pad"
	KP_Enter      = 335, // KP stands for "Key Pad"
	KP_Equal      = 336, // KP stands for "Key Pad"
	LeftShift     = 340,
	LeftControl   = 341,
	LeftAlt       = 342,
	LeftSuper     = 343,
	RightShift    = 344,
	RightControl  = 345,
	RightAlt      = 346,
	RightSuper    = 347,
	Menu          = 348,
};
// mouse
enum class InputMouse : u32 {
	Invalid = tx::InvalidU32,
	Left    = 0,
	Right   = 1,
	Middle  = 2
};
// modifiers
enum class InputMod : u32 {
	Shift         = 0x0001, // 0x22
	Control       = 0x0002, // 0x11
	Alt           = 0x0004, // 0x33
	Super         = 0x0008, // 0x44
	CapsLock      = 0x0010,
	NumLock       = 0x0020,
};
// clang-format on

namespace impl {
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
	void poll() {
		window->pollEvents();
	}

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

private:
	impl::InputContext* m_context = nullptr;
	Input(impl::InputContext& context) : m_context(&context) {}
};

namespace impl {
inline Input framework_makeInput(impl::InputContext& context) { return Input(context); }
} // namespace impl

} // namespace tx::gm