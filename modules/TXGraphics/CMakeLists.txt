# Copyright (c) 2025 TXLib. Licensed under the MIT License.
# Module: TXGraphics

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/dependency/glad")
find_package(OpenGL REQUIRED)

tx_txlib_module(
	LIB_TYPE STATIC
	PUBLIC_HEADERS
		graphics.h
	IMPL_HEADERS
		"gl_core/gl_core.hpp"
		"gl_core/basic_gl_utils.hpp"
		"gl_core/buffer.hpp"
		"gl_core/draw_call_manager.hpp"
		"gl_core/fence_manager.hpp"
		"gl_core/fence.hpp"
		"gl_core/shader.hpp"
		"gl_core/shader_utils.hpp"
		"gl_core/texture.hpp"
		"gl_core/vertex_attribute_manager.hpp"
		"gl_core/uniform.hpp"
		"gl_core/buffer_utils.hpp"

		"utility/rgb.hpp"
	SOURCES
		"gl_core/shader.cpp"
		"gl_core/texture.cpp"
)

target_link_libraries(${TXLib_INSTALLATION_MODULE_NAME} PUBLIC 
	glad
	OpenGL::GL
)