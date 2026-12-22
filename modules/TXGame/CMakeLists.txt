# Copyright (c) 2025 TXLib. Licensed under the MIT License.
# Module: TXGame

tx_txlib_module(
	LIB_TYPE STATIC
	PUBLIC_HEADERS
		"game.h"
	IMPL_HEADERS
		"framework/framework.hpp"
		"framework/parameters.hpp"
		"framework/accessor.hpp"
		"framework/window.hpp"

		"input/input_context.hpp"
	SOURCES
		"framework/framework.cpp"

		"input/input_context.cpp"
)