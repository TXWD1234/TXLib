# Copyright (c) 2025 TXLib. Licensed under the MIT License.
# Module: TXResource

include("${TXLib_SOURCE_DIR}/cmake/add_lib.cmake")
tx_add_lib(
	LIB_NAME stb_image
	LOCAL_DIR /home/TX_Jerry/Programming/dev/libs/stb_image
	VERSION master
	REPOSITORY https://github.com/nothings/stb
)

tx_txlib_module(
	LIB_TYPE STATIC
	PUBLIC_HEADERS
		resource.h
	IMPL_HEADERS
		image.hpp
		io_file.hpp
	SOURCES
		io_file.cpp
)

target_link_libraries(${TXLib_INSTALLATION_MODULE_NAME} PUBLIC
	stb_image
)