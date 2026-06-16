# reeltime::core — event types, timeline, transport
add_library(reeltime_core
    version.cpp
    Timeline.cpp
)
add_library(reeltime::core ALIAS reeltime_core)

target_include_directories(reeltime_core
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(reeltime_core PUBLIC cxx_std_20)
reeltime_set_warnings(reeltime_core)
