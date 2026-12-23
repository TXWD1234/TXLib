# Copyright (c) 2025 TXLib. Licensed under the MIT License.
# Module: TXGame

include("${TXLib_SOURCE_DIR}/cmake/add_lib.cmake")
tx_add_lib(
	NAME glfw
	VERSION master
	REPOSITORY https://github.com/glfw/glfw
	PACKAGE glfw3
)

tx_txlib_module(
	LIB_TYPE STATIC
	PUBLIC_HEADERS
		"game.h"
	IMPL_HEADERS
		"framework/framework.hpp"
		"framework/parameters.hpp"
		"framework/accessor.hpp"
		"framework/window_context.hpp"
		"framework/input_enums.hpp"
		"framework/input.hpp"
		"framework/window.hpp"
		"framework/stat_manager.hpp"
	SOURCES
		"framework/framework.cpp"
		"framework/input.cpp"
		"framework/window.cpp"
)

target_link_libraries(${TXLib_INSTALLATION_MODULE_NAME} PUBLIC
	glfw
)