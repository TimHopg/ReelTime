# reeltime::engine — scheduler, lock-free queue
# Phase 0: header-only placeholder. Compiled sources arrive in later phases.
add_library(reeltime_engine INTERFACE)
add_library(reeltime::engine ALIAS reeltime_engine)

target_include_directories(reeltime_engine
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(reeltime_engine INTERFACE cxx_std_20)
target_link_libraries(reeltime_engine INTERFACE reeltime::core)
