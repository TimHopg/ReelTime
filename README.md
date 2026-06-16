# ReelTime

[![CI](https://github.com/TimHopg/ReelTime/actions/workflows/ci.yml/badge.svg)](https://github.com/TimHopg/ReelTime/actions/workflows/ci.yml)
![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.24%2B-blue.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

> A modular, real-time **music event engine** in modern C++.

ReelTime models musical events as a type-safe sum type, schedules them in real
time, routes them across threads through a lock-free queue, and processes them
through a swappable plugin chain — with a live terminal visualization.

It is built **incrementally**: each phase is a working, tested milestone. See
[`docs/ROADMAP.md`](docs/ROADMAP.md) for the full plan.

## Why this project

It is a focused demonstration of modern C++ and systems engineering:

| Area | Techniques |
| ---- | ---------- |
| **Modern C++** | `std::variant`/`std::visit`, concepts, `std::jthread`, RAII, smart pointers, move semantics, templates, lambdas |
| **Architecture** | interfaces, message passing, queues, clear ownership semantics, decoupled modules |
| **Systems** | concurrency, lock-free data structures, scheduling, latency, synchronization, backpressure |
| **Tooling** | CMake (target-based), Catch2 tests, Google Benchmark, clang-format/clang-tidy, GitHub Actions CI |

## Architecture

```mermaid
flowchart LR
    TL[Timeline] --> SCH[Scheduler]
    SCH -->|enqueue| Q[(SPSC Queue)]
    Q -->|drain| CON[Consumer]
    CON --> REG[Plugin Registry]
    REG --> P1[EventLogger]
    REG --> P2[NoteCounter]
    REG --> P3[Arpeggiator]
    CON -.atomic stats.-> VIZ[Terminal UI]
```

## Build

Requires CMake ≥ 3.24, Ninja, and a C++20 compiler (GCC 12+, Clang 15+, MSVC 19.3+).

```bash
cmake --preset default        # configure (downloads Catch2)
cmake --build --preset default
ctest --preset default        # run tests
./build/default/src/app/reeltime
```

### Presets

| Preset | Build type | Notes |
| ------ | ---------- | ----- |
| `default` | Debug | tests on |
| `release` | Release | tests + benchmarks |
| `ci` | RelWithDebInfo | warnings-as-errors |
| `asan` | Debug | Address + UB sanitizer |
| `tsan` | Debug | Thread sanitizer |

### Options

| Option | Default | Description |
| ------ | ------- | ----------- |
| `REELTIME_BUILD_TESTS` | `ON` | Build unit tests |
| `REELTIME_BUILD_BENCHMARKS` | `OFF` | Build Google Benchmark suites |
| `REELTIME_BUILD_VIZ` | `OFF` | Build FTXUI terminal UI |
| `REELTIME_WARNINGS_AS_ERRORS` | `OFF` | Treat warnings as errors |

## Project layout

```plaintext
include/reeltime/   public headers (core, engine, plugins)
src/                library implementations + app
tests/              Catch2 unit tests
benchmarks/         Google Benchmark suites
docs/               roadmap and architecture
cmake/              warning flags, dependency management
```

## Status

Phase 0 complete — project skeleton, CMake, CI, and tests are in place.
Active development follows the [roadmap](docs/ROADMAP.md).

## License

MIT — see [`LICENSE`](LICENSE).
