cmake_minimum_required(VERSION 3.28)

project(ctour
    VERSION 0.1.0
    DESCRIPTION "CTour - A C++23 Project"
    LANGUAGES CXX
)

# Set C++23 standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set default build type if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# Compiler-specific options for ctour targets
add_library(ctour_options INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(ctour_options INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Werror=return-type
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wimplicit-fallthrough
    )

    # Debug-specific options
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(ctour_options INTERFACE -g3 -O0 -fno-omit-frame-pointer)
        # Enable sanitizers in debug mode
        option(ENABLE_SANITIZERS "Enable Address and UB sanitizers" OFF)
        if(ENABLE_SANITIZERS)
            target_compile_options(ctour_options INTERFACE -fsanitize=address,undefined)
            target_link_options(ctour_options INTERFACE -fsanitize=address,undefined)
        endif()
    endif()

    # Release-specific options
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(ctour_options INTERFACE -O3 -DNDEBUG)
    endif()
endif()

# Named module library
add_library(ctour)
target_sources(ctour
    PUBLIC
        FILE_SET CXX_MODULES
        TYPE CXX_MODULES
        FILES ${PROJECT_SOURCE_DIR}/src/ctour.cppm
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/ctour.cpp
)
target_compile_features(ctour PUBLIC cxx_std_23)
target_link_libraries(ctour PRIVATE ctour_options)

# Main executable
add_executable(${PROJECT_NAME}_app ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_link_libraries(${PROJECT_NAME}_app PRIVATE ctour ctour_options)

# Set output directories
set_target_properties(${PROJECT_NAME}_app PROPERTIES
    OUTPUT_NAME ${PROJECT_NAME}
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin
    ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib
)

# Testing support
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Installation rules
install(TARGETS ${PROJECT_NAME}_app
    RUNTIME DESTINATION bin
)

# Print configuration summary
message(STATUS "")
message(STATUS "=== ${PROJECT_NAME} Configuration ===")
message(STATUS "Version:        ${PROJECT_VERSION}")
message(STATUS "Build type:     ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard:   ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler:       ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "Build tests:    ${BUILD_TESTS}")
message(STATUS "")

