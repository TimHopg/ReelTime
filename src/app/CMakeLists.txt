# reeltime_app — demo executable
add_executable(reeltime_app
    main.cpp
)

target_link_libraries(reeltime_app
    PRIVATE
        reeltime::core
        reeltime::engine
        reeltime::plugins
)

target_compile_features(reeltime_app PRIVATE cxx_std_20)
reeltime_set_warnings(reeltime_app)

set_target_properties(reeltime_app PROPERTIES OUTPUT_NAME reeltime)
