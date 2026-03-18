# "Just4Fun" Vice City: Multiplayer (VC:MP) 0.4 server
#
# File: CMakeLists.txt | Created: 2024-02-04
# Author: sfwidde (Kelvin)

cmake_minimum_required(VERSION 3.13)

project(vcmp-just4fun-04)

# Set and enforce C++20 as the standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_SHARED_LIBS ON) # Build as DLL/SO by default
set(CMAKE_SHARED_LIBRARY_PREFIX "")
math(EXPR CPU_BITS "${CMAKE_SIZEOF_VOID_P} * 8")

# Specify where binaries will be built
set(BINARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/svr/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${BINARY_OUTPUT_DIRECTORY})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${BINARY_OUTPUT_DIRECTORY})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BINARY_OUTPUT_DIRECTORY})

# Windows
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
	add_compile_definitions(OS_WINDOWS)
	add_compile_definitions(WIN32_LEAN_AND_MEAN) # For files that include <windows.h>
# Linux
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
	set(CMAKE_INSTALL_RPATH "$ORIGIN")
	set(CMAKE_BUILD_RPATH "$ORIGIN")

	add_compile_definitions(OS_LINUX)
	add_compile_definitions(_GNU_SOURCE)
else()
	message(FATAL_ERROR "${CMAKE_SYSTEM_NAME} is an unsupported operating system. Use Windows or Linux instead")
endif()

# Microsoft Visual C++
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
	add_compile_options(/Zc:__cplusplus /wd26495)
	add_compile_definitions(COMP_MSVC)
	# Suppress some C4996 warnings
	# https://learn.microsoft.com/en-us/cpp/error-messages/compiler-warnings/compiler-warning-level-3-c4996?view=msvc-170#disable-the-warning-using-preprocessor-macros
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
# GNU Compiler Collection
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	add_compile_definitions(COMP_GCC)
else()
	message(WARNING "MSVC and GCC are tested compilers whereas ${CMAKE_CXX_COMPILER_ID} is not. "
		"Code might function in unexpected ways or it may not even compile at all")
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	add_compile_definitions(DEBUG_BUILD)
endif()

add_compile_definitions(_USE_MATH_DEFINES)
add_compile_definitions(CPU_${CPU_BITS})

include_directories(src/include/)

add_subdirectory(src/j4f/)
add_subdirectory(src/util/)

# Symbols: Only 'j4f' imports, anything else exports
target_compile_definitions(j4f PRIVATE LIBRARY_IMPORTS)
target_link_libraries(j4f PRIVATE util)
