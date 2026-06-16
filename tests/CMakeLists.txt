# reeltime tests
include(Catch)

add_executable(reeltime_tests
    sanity_test.cpp
    core/event_test.cpp
    core/timeline_test.cpp
    core/dispatcher_test.cpp
)

target_link_libraries(reeltime_tests
    PRIVATE
        reeltime::core
        reeltime::engine
        reeltime::plugins
        Catch2::Catch2WithMain
)

target_compile_features(reeltime_tests PRIVATE cxx_std_20)
reeltime_set_warnings(reeltime_tests)

catch_discover_tests(reeltime_tests)
