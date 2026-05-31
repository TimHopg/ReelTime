#include "reeltime/core/version.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("library version is reported", "[sanity]") {
    const auto v = reeltime::version();
    REQUIRE(v.major == 0);
    REQUIRE(v.minor == 1);
    REQUIRE(v.patch == 0);
}

TEST_CASE("version string matches numeric version", "[sanity]") {
    REQUIRE(reeltime::versionString() == "0.1.0");
}
