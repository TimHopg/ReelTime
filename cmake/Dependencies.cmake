# cmake/Dependencies.cmake
# Centralized third-party dependency management via FetchContent.
# Dependencies are only fetched when the feature that needs them is enabled.

include(FetchContent)

# Prefer system-installed packages when available; fall back to download.
set(FETCHCONTENT_QUIET OFF)

# Share downloaded dependencies across all build presets so they are fetched
# only once. Keeps per-preset build directories clean and reusable.
if(NOT DEFINED FETCHCONTENT_BASE_DIR)
    set(FETCHCONTENT_BASE_DIR "${PROJECT_SOURCE_DIR}/build/_deps"
        CACHE PATH "Shared FetchContent download directory")
endif()

# --- Catch2 (unit testing) -------------------------------------------------
if(REELTIME_BUILD_TESTS)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.4
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
    # Treat Catch2 headers as system headers so our strict warnings
    # (e.g. -Wnon-virtual-dtor) do not fire inside third-party code.
    foreach(catch2_target Catch2 Catch2WithMain)
        if(TARGET ${catch2_target})
            get_target_property(catch2_includes ${catch2_target}
                INTERFACE_INCLUDE_DIRECTORIES)
            if(catch2_includes)
                set_target_properties(${catch2_target} PROPERTIES
                    INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${catch2_includes}")
            endif()
        endif()
    endforeach()
endif()

# --- Google Benchmark ------------------------------------------------------
if(REELTIME_BUILD_BENCHMARKS)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.8.4
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(benchmark)
    if(TARGET benchmark::benchmark)
        get_target_property(bench_includes benchmark::benchmark
            INTERFACE_INCLUDE_DIRECTORIES)
        if(bench_includes)
            set_target_properties(benchmark::benchmark PROPERTIES
                INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${bench_includes}")
        endif()
    endif()
endif()

# --- FTXUI (terminal UI) ---------------------------------------------------
if(REELTIME_BUILD_VIZ)
    FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
        GIT_TAG v5.0.0
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(ftxui)
endif()
