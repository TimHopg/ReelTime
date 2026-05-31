#pragma once

#include <string_view>

namespace reeltime {

/// Library version, kept in sync with the project() version in CMake.
struct Version {
    int major = 0;
    int minor = 1;
    int patch = 0;
};

/// Returns the compile-time version of the ReelTime library.
[[nodiscard]] constexpr Version version() noexcept {
    return Version{0, 1, 0};
}

/// Returns the version as a "MAJOR.MINOR.PATCH" string.
[[nodiscard]] std::string_view versionString() noexcept;

} // namespace reeltime
