include_guard(GLOBAL)
#[[
if using LOCAL_DIR, the parameter REPOSITORY and VERSION will be ignored
if not using LOCAL_DIR, the parameter BIN_DIR will be ignored

if using PACKAGE, and package is found on the target machine, the package will
be used with more priority then remote download.

Priority:
- Local dir (if provided)
- Package (if provided)
- fetch content

Warning: The target name(s) are completely implementation dependent.

When a library does not have a CMakeLists.txt, an wrapper interface library
target will be created with the name ${NAME}.
]]
function(tx_add_lib)

	set(options "")
	set(oneValueArgs NAME LOCAL_DIR BIN_DIR VERSION REPOSITORY PACKAGE)
	set(multiValueArgs "")
	cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

	set(NAME "${ARG_NAME}")
	message(STATUS "add_lib.cmake: Adding ${NAME}")

	set(${NAME}_SOURCE_DIR "")
	set(${NAME}_BINARY_DIR "")

	# resolve BIN_DIR
	if(ARG_BIN_DIR)
		message(VERBOSE "add_lib.cmake [${NAME}]: Using specialized bin dir: ${ARG_BIN_DIR}")
		set(${NAME}_BINARY_DIR "${ARG_BIN_DIR}/${NAME}")
	else()
		message(VERBOSE "add_lib.cmake [${NAME}]: Using default bin dir: \${CMAKE_BINARY_DIR}: ${CMAKE_BINARY_DIR}")
		set(${NAME}_BINARY_DIR "${CMAKE_BINARY_DIR}/${NAME}")
	endif()

	# local dir
	if(ARG_LOCAL_DIR)
		message(VERBOSE "add_lib.cmake [${NAME}]: Using local repository: ${ARG_LOCAL_DIR}")
		
		set(LOCAL_DIR_FAILED FALSE)
		if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${ARG_LOCAL_DIR}") # look for in project dir first (relative path)
			set(${NAME}_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${ARG_LOCAL_DIR}")
		elseif(EXISTS "${ARG_LOCAL_DIR}")
			set(${NAME}_SOURCE_DIR "${ARG_LOCAL_DIR}")
		else()
			# intented fallback to other methods
			message(VERBOSE "add_lib.cmake [${NAME}]: LOCAL_DIR path not found! Attempting alternative methods.")
			set(LOCAL_DIR_FAILED TRUE)
		endif()

		if(NOT LOCAL_DIR_FAILED)
			get_property(ADDED GLOBAL PROPERTY TX_ADD_LIB_${NAME}_ADDED)
			if(NOT ADDED)
				set_property(GLOBAL PROPERTY TX_ADD_LIB_${NAME}_ADDED TRUE)

				if(EXISTS "${${NAME}_SOURCE_DIR}/CMakeLists.txt")
    			    add_subdirectory("${${NAME}_SOURCE_DIR}" "${${NAME}_BINARY_DIR}" SYSTEM)
    			else()
					message(VERBOSE "add_lib.cmake [${NAME}]: Missing CMakeLists.txt. Creating wrapper interface library target.")
    			    add_library(${NAME} INTERFACE)
    			    target_include_directories(${NAME} SYSTEM INTERFACE "${${NAME}_SOURCE_DIR}")
    			endif()
			endif()
			message(STATUS "add_lib.cmake [${NAME}]: Sources are ready.")
			return()
		endif()
	endif()

	# package
	if(ARG_PACKAGE)
		message(VERBOSE "add_lib.cmake [${NAME}]: Using package: ${ARG_PACKAGE}")

		find_package("${ARG_PACKAGE}" QUIET)

		if(${ARG_PACKAGE}_FOUND)
			message(STATUS "add_lib.cmake [${NAME}]: Sources are ready.")
			return()
		endif()
		# intented fallback to other methods
		message(VERBOSE "add_lib.cmake [${NAME}]: Package not found! Attempting alternative methods.")
	endif()

	# remote fetch
	if(ARG_REPOSITORY AND ARG_VERSION)
		message(VERBOSE "add_lib.cmake [${NAME}]: Fetching ${NAME} from GitHub")

		# fetch content
		include(FetchContent)
		
		FetchContent_Declare(
			${NAME}
			GIT_REPOSITORY "${ARG_REPOSITORY}"
			GIT_TAG "${ARG_VERSION}"
			GIT_SHALLOW TRUE
			SYSTEM
		)

		FetchContent_MakeAvailable(${NAME})

		FetchContent_GetProperties(${NAME} SOURCE_DIR SRC_DIR)
		if(NOT EXISTS "${SRC_DIR}/CMakeLists.txt" AND NOT TARGET ${NAME})
			message(VERBOSE "add_lib.cmake [${NAME}]: Missing CMakeLists.txt. Creating wrapper interface library target.")
		    add_library(${NAME} INTERFACE)
		    target_include_directories(${NAME} SYSTEM INTERFACE "${SRC_DIR}")

			message("${SRC_DIR}")
		endif()

		message(STATUS "add_lib.cmake [${NAME}]: Sources are ready.")
		return()
	endif()

	message(FATAL_ERROR "add_lib.cmake [${NAME}]: No viable method.")
endfunction()