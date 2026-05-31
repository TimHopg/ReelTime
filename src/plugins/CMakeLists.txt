# reeltime::plugins — processor interface, registry, built-in plugins
# Phase 0: header-only placeholder. Compiled sources arrive in later phases.
add_library(reeltime_plugins INTERFACE)
add_library(reeltime::plugins ALIAS reeltime_plugins)

target_include_directories(reeltime_plugins
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(reeltime_plugins INTERFACE cxx_std_20)
target_link_libraries(reeltime_plugins INTERFACE reeltime::core reeltime::engine)
