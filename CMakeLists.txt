cmake_minimum_required(VERSION 3.24)

project(ReelTime
    VERSION 0.1.0
    DESCRIPTION "Modular real-time music event engine"
    LANGUAGES CXX)

# --- Guard against in-source builds ----------------------------------------
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR
        "In-source builds are not allowed. Use a separate build directory, "
        "e.g. cmake --preset default")
endif()

# --- Standard --------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for clangd / clang-tidy.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Options ---------------------------------------------------------------
option(REELTIME_BUILD_TESTS "Build unit tests" ON)
option(REELTIME_BUILD_BENCHMARKS "Build benchmarks" OFF)
option(REELTIME_BUILD_VIZ "Build the ftxui terminal visualization" OFF)
option(REELTIME_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# --- Module path -----------------------------------------------------------
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Dependencies)

# --- Library modules -------------------------------------------------------
add_subdirectory(src/core)
add_subdirectory(src/engine)
add_subdirectory(src/plugins)
add_subdirectory(src/app)

# --- Tests -----------------------------------------------------------------
if(REELTIME_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# --- Benchmarks ------------------------------------------------------------
if(REELTIME_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
