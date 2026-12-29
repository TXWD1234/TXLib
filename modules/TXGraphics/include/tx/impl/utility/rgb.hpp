// Copyright (c) 2025 TXLib. Licensed under the MIT License.
// Module: TXGraphics

#pragma once
#include "tx/impl/numeric_utils.hpp"
#include "tx/basic_types.hpp"
#include "tx/math.h"
#include <algorithm>

namespace tx {
struct RGB8;
struct RGBA8;
struct RGB;
struct RGBA;

// 0 - 255
struct RGB8 {
	[[nodiscard]] static constexpr RGB8 from(RGBA8) noexcept;
	[[nodiscard]] static constexpr RGB8 from(RGB) noexcept;
	[[nodiscard]] static constexpr RGB8 from(RGBA) noexcept;

	u8 r{}, g{}, b{};
	u32 compress() const {
		// clang-format off
		return ((u32)r << (sizeof(u8) * 0)) |
			   ((u32)g << (sizeof(u8) * 1)) |
			   ((u32)b << (sizeof(u8) * 2)) |
			   (0xFFu  << (sizeof(u8) * 3));
		// clang-format on
	}
};
// 0 - 255
struct RGBA8 {
	[[nodiscard]] static constexpr RGBA8 from(RGB8) noexcept;
	[[nodiscard]] static constexpr RGBA8 from(RGB) noexcept;
	[[nodiscard]] static constexpr RGBA8 from(RGBA) noexcept;

	u8 r{}, g{}, b{}, a{ 255 };
	u32 compress() const {
		return ((u32)r << (sizeof(u8) * 0)) |
		       ((u32)g << (sizeof(u8) * 1)) |
		       ((u32)b << (sizeof(u8) * 2)) |
		       ((u32)a << (sizeof(u8) * 3));
	}
};
// 0.0 - 1.0
struct RGB {
	[[nodiscard]] static constexpr RGB from(RGB8) noexcept;
	[[nodiscard]] static constexpr RGB from(RGBA8) noexcept;
	[[nodiscard]] static constexpr RGB from(RGBA) noexcept;

	f32 r{}, g{}, b{};
};
// 0.0 - 1.0
struct RGBA {
	[[nodiscard]] static constexpr RGBA from(RGB8) noexcept;
	[[nodiscard]] static constexpr RGBA from(RGBA8) noexcept;
	[[nodiscard]] static constexpr RGBA from(RGB) noexcept;
	f32 r{}, g{}, b{}, a{ 1.0f };
};

namespace impl {
constexpr f32 convertRGB(u8 v) noexcept { return static_cast<f32>(v) / 255.0f; }
constexpr u8 convertRGB(f32 v) noexcept { return static_cast<u8>(
	std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); }
} // namespace impl
// o.r
// o.g
// o.b
[[nodiscard]] constexpr RGB8 RGB8::from(RGBA8 o) noexcept { return RGB8{ o.r, o.g, o.b }; }
[[nodiscard]] constexpr RGB8 RGB8::from(RGB o) noexcept { return RGB8{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b) }; }
[[nodiscard]] constexpr RGB8 RGB8::from(RGBA o) noexcept { return RGB8{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b) }; }
[[nodiscard]] constexpr RGBA8 RGBA8::from(RGB8 o) noexcept { return RGBA8{ o.r, o.g, o.b, u8{ 255 } }; }
[[nodiscard]] constexpr RGBA8 RGBA8::from(RGB o) noexcept { return RGBA8{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b), u8{ 255 } }; }
[[nodiscard]] constexpr RGBA8 RGBA8::from(RGBA o) noexcept { return RGBA8{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b), impl::convertRGB(o.a) }; }
[[nodiscard]] constexpr RGB RGB::from(RGB8 o) noexcept { return RGB{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b) }; }
[[nodiscard]] constexpr RGB RGB::from(RGBA8 o) noexcept { return RGB{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b) }; }
[[nodiscard]] constexpr RGB RGB::from(RGBA o) noexcept { return RGB{ o.r, o.g, o.b }; }
[[nodiscard]] constexpr RGBA RGBA::from(RGB8 o) noexcept { return RGBA{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b), 1.0f }; }
[[nodiscard]] constexpr RGBA RGBA::from(RGBA8 o) noexcept { return RGBA{ impl::convertRGB(o.r), impl::convertRGB(o.g), impl::convertRGB(o.b), impl::convertRGB(o.a) }; }
[[nodiscard]] constexpr RGBA RGBA::from(RGB o) noexcept { return RGBA{ o.r, o.g, o.b, 1.0f }; }

// clang-format off
constexpr RGB Black          = RGB::from(RGB8{ 0  , 0  , 0   });
constexpr RGB White          = RGB::from(RGB8{ 255, 255, 255 });
constexpr RGB Red            = RGB::from(RGB8{ 255, 0  , 0   });
constexpr RGB Green          = RGB::from(RGB8{ 0  , 255, 0   });
constexpr RGB Blue           = RGB::from(RGB8{ 0  , 0  , 255 });
constexpr RGB Yellow         = RGB::from(RGB8{ 255, 255, 0   });
constexpr RGB Cyan           = RGB::from(RGB8{ 0  , 255, 255 });
constexpr RGB Magenta        = RGB::from(RGB8{ 255, 0  , 255 });
constexpr RGB Gray           = RGB::from(RGB8{ 128, 128, 128 });
constexpr RGB DarkGray       = RGB::from(RGB8{ 64 , 64 , 64  });
constexpr RGB LightGray      = RGB::from(RGB8{ 192, 192, 192 });
constexpr RGB Orange         = RGB::from(RGB8{ 255, 165, 0   });
constexpr RGB Purple         = RGB::from(RGB8{ 128, 0  , 128 });
constexpr RGB Brown          = RGB::from(RGB8{ 139, 69 , 19  });
constexpr RGB Pink           = RGB::from(RGB8{ 255, 192, 203 });
constexpr RGB DarkRed        = RGB::from(RGB8{ 139, 0  , 0   });
constexpr RGB LightRed       = RGB::from(RGB8{ 255, 102, 102 });
constexpr RGB DarkGreen      = RGB::from(RGB8{ 0  , 100, 0   });
constexpr RGB LightGreen     = RGB::from(RGB8{ 144, 238, 144 });
constexpr RGB DarkBlue       = RGB::from(RGB8{ 0  , 0  , 139 });
constexpr RGB LightBlue      = RGB::from(RGB8{ 173, 216, 230 });
constexpr RGB SkyBlue        = RGB::from(RGB8{ 135, 206, 235 });
constexpr RGB SteelBlue      = RGB::from(RGB8{ 70 , 130, 180 });
constexpr RGB Navy           = RGB::from(RGB8{ 0  , 0  , 128 });
constexpr RGB Gold           = RGB::from(RGB8{ 255, 215, 0   });
constexpr RGB Khaki          = RGB::from(RGB8{ 240, 230, 140 });
constexpr RGB Olive          = RGB::from(RGB8{ 128, 128, 0   });
constexpr RGB Coral          = RGB::from(RGB8{ 255, 127, 80  });
constexpr RGB Salmon         = RGB::from(RGB8{ 250, 128, 114 });
constexpr RGB Tomato         = RGB::from(RGB8{ 255, 99 , 71  });
constexpr RGB MikuColor      = RGB::from(RGB8{ 0  , 210, 255 });
constexpr RGB MikuColorBegin = RGB::from(RGB8{ 0  , 230, 255 });
constexpr RGB MikuColorEnd   = RGB::from(RGB8{ 0  , 255, 200 });
// clang-format on


class Rainbow {
public:
	Rainbow(u32 range) { // maybe more rainbow generating algorithms?
		f32 increment = PI / range,
		    third = PI / 3;
		for (u32 i = 0; i < range; i++) {
			m_rainbow.push_back(RGB(
			    std::abs(std::sinf(increment * i)),
			    std::abs(std::sinf(increment * i + third)),
			    std::abs(std::sinf(increment * i + third * 2))));
		}
	}

	inline const RGB& operator[](u32 index) const {
		return m_rainbow[index];
	}
	inline const RGB& getNextColor() {
		index++;
		if (index == this->m_rainbow.size()) {
			index = 0;
		}
		return m_rainbow[index];
	}

private:
	std::vector<RGB> m_rainbow;
	u32 index = -1;
};


template <std::invocable<RGB> Func>
inline void generateRainbow(u32 range, Func&& f = Func{}) {
	f32 increment = PI / range,
	    third = PI / 3;
	for (u32 i = 0; i < range; i++) {
		f(RGB(std::abs(std::sinf(increment * i)),
		      std::abs(std::sinf(increment * i + third)),
		      std::abs(std::sinf(increment * i + third * 2))));
	}
}
} // namespace tx