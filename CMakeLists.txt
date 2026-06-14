cmake_minimum_required(VERSION 3.16.3)

set(GMP_ROOT ${CMAKE_SOURCE_DIR}/third_party/gmp/install)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated-declarations")
#set(CMAKE_CXX_COMPILER "ccache g++")

## Debug
#set(CMAKE_BUILD_TYPE Debug)
#set(CMAKE_C_FLAGS "${CMAKE_CXX_FLAGS} -O2 -g")
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -g")

## Release
set(CMAKE_C_FLAGS "${CMAKE_CXX_FLAGS} -s -O2")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -s -O2")

## Cicada project
project(GCDCompression VERSION 1.0.0)

add_library(gmp SHARED IMPORTED)
set_target_properties(gmp PROPERTIES
	IMPORTED_LOCATION ${GMP_ROOT}/lib/libgmp.so
	INTERFACE_INCLUDE_DIRECTORIES ${GMP_ROOT}/include
)

add_library(gmpxx SHARED IMPORTED)
set_target_properties(gmpxx PROPERTIES
	IMPORTED_LOCATION ${GMP_ROOT}/lib/libgmpxx.so
	INTERFACE_INCLUDE_DIRECTORIES ${GMP_ROOT}/include
)

## Executable
add_executable(GCDCompression
	src/util/gmp.cpp    
	src/main.cpp
)

include_directories(GCDCompression src)

target_link_options(GCDCompression PRIVATE -static-libgcc -static-libstdc++)
target_compile_options(GCDCompression PRIVATE -fno-rtti -flto -finline-functions -Wl,--gc-sections)

target_link_libraries(GCDCompression PRIVATE gmp gmpxx)

## Version
execute_process(
	COMMAND git rev-parse --show-toplevel
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	OUTPUT_VARIABLE PROJECT_GIT_TOPLEVEL
	OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
	COMMAND basename "${PROJECT_GIT_TOPLEVEL}"
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	OUTPUT_VARIABLE PROJECT_GIT_NAME
	OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
	COMMAND git rev-parse --abbrev-ref HEAD
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	OUTPUT_VARIABLE PROJECT_GIT_BRANCH_NAME
	OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
	COMMAND git rev-parse HEAD
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	OUTPUT_VARIABLE PROJECT_GIT_BRANCH_HASH
	OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
	COMMAND date
	OUTPUT_VARIABLE PROJECT_COMPILE_DATE
	OUTPUT_STRIP_TRAILING_WHITESPACE)

configure_file(src/version.h.in ${CMAKE_SOURCE_DIR}/src/version.h @ONLY)

## Installation
install(TARGETS GCDCompression DESTINATION bin)
install(
	DIRECTORY ${CMAKE_SOURCE_DIR}/data/
	DESTINATION data
	FILES_MATCHING PATTERN "*.*")
