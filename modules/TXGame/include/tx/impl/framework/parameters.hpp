// Copyright (c) 2025 TXGame. Licensed under the MIT License.
// Module: TXGame

#pragma once
#include "tx/basic_types.hpp"
#include "tx/math.h"

namespace tx::gm {
struct WindowParameters {
	enum class FullscreenConfig {
		Exclusive, // Exclusive Fullscreen. Fastest but have problem with switching screens
		Windowed, // Windowed/Borderless Fullscreen. Slightly slower but behave like normal window
		None // no fullscreen
	};
	uvec2 Dimension = uvec2{ 960u, 960u };
	ivec2 Position = ivec2{ 0, 0 };
	std::string Title = "TXProject";
	std::string ApplicationIdentifier = "TXProject"; // AppId
	FullscreenConfig Fullscreen = FullscreenConfig::None;

	// gl context
	u32 SampleCount = 4u; // MSAA Sample Count
	// Default to OpenGL 4.6
	u32 GLVersionMajor = 4u;
	u32 GLVersionMinor = 6u;
};
struct MainLoopParameters {
	f64 Tickrate = 60.0;
	f64 AccumulatorCeiling = 5.0;

	bool FixTickRate = true;
};
struct FrameworkParameters {
	// window
	WindowParameters Window;

	// main loop
	MainLoopParameters MainLoop;
};
} // namespace tx::gm