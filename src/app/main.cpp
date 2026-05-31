#include "reeltime/core/version.hpp"

#include <iostream>

int main() {
    std::cout << "ReelTime " << reeltime::versionString()
              << " — modular real-time music event engine\n";
    return 0;
}
