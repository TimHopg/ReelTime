# ReelTime — Roadmap

ReelTime is a modular, real-time **music event engine** written in modern C++.
It is built **incrementally**: every phase produces a working, tested, committable
milestone. The repository should always build and pass CI.

> This document is committed to the repository so the plan is available from any
> machine and serves as a living record of design decisions.

## Concept

Music events (`NoteOn`, `NoteOff`, `ControlChange`, `Tempo`) are modelled as a
type-safe sum type. A scheduler fires them on time, a lock-free queue moves them
between threads, and a plugin chain processes them. A terminal UI visualizes the
live state.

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

## Phases

| Phase | Theme | Key deliverables | Status |
|-------|-------|------------------|--------|
| 0 | Project skeleton | CMake, presets, CI, Catch2, sanity test | ✅ Done |
| 1 | Core event system | `std::variant` events, `Timeline`, `EventDispatcher` | ⬜ Planned |
| 2 | Scheduling & transport | `Transport` state machine, `Scheduler`, `Clock` | ⬜ Planned |
| 3 | Concurrency | lock-free `SPSCQueue`, `std::jthread`, atomics | ⬜ Planned |
| 4 | Plugin architecture | `IProcessor`, `PluginRegistry`, built-in plugins | ⬜ Planned |
| 5 | Terminal visualization | FTXUI dashboard (`REELTIME_BUILD_VIZ=ON`) | ⬜ Planned |
| 6 | Benchmarks & polish | Google Benchmark, architecture docs, demo GIF | ⬜ Planned |

### Phase 0 — Project skeleton ✅
- Git, `.gitignore`, `.clang-format`, `.clang-tidy`
- Target-based CMake with `reeltime::{core,engine,plugins}` modules
- `CMakePresets.json` (`default`, `release`, `ci`, `asan`, `tsan`)
- Catch2 v3 via `FetchContent`, sanity test
- GitHub Actions CI: GCC + Clang (Linux) and MSVC (Windows)

### Phase 1 — Core event system
- `MusicEvent = std::variant<NoteOn, NoteOff, ControlChange, Tempo>`
- `overload{}` helper for `std::visit`
- `Timeline` (sorted `TimedEvent`s), `EventDispatcher`
- **Shows**: discriminated unions, `std::visit`, `std::span`, designated initializers

### Phase 2 — Scheduling & transport
- `Transport` RAII state machine, mockable `Clock`, single-threaded `Scheduler`
- `examples/basic_playback.cpp`
- **Shows**: RAII, `std::chrono`, dependency injection

### Phase 3 — Concurrency
- Hand-rolled lock-free `SPSCQueue<T, N>` (cache-line padded, acquire/release)
- Producer/consumer `std::jthread`s, `stop_token` shutdown, atomic stats
- ThreadSanitizer stress test
- **Shows**: lock-free programming, memory ordering, `std::jthread`

### Phase 4 — Plugin architecture
- `IProcessor` interface + `Processor` concept, `PluginRegistry`
- Built-in plugins: `EventLogger`, `NoteCounter`, `Arpeggiator`
- **Shows**: interfaces, `unique_ptr` ownership, concepts, move semantics

### Phase 5 — Terminal visualization
- FTXUI dashboard behind `REELTIME_BUILD_VIZ` option (OFF by default)
- Render thread reads atomic stats only — never on the audio path
- Pre-FTXUI: ANSI-coloured `EventLogger` output doubles as headless mode

### Phase 6 — Benchmarks & polish
- Google Benchmark: queue throughput, scheduler latency, dispatch overhead
- Architecture diagram, demo GIF, polished README, `CHANGELOG.md`

## Design decisions
- **Virtual dispatch** for plugins — predictable real-time behaviour, easy to explain.
- **Hand-rolled SPSC queue** — demonstrates understanding vs. a black-box library.
- **No audio driver** (JACK/PortAudio) — engine is event-only, fully portable.
- **C++20 baseline**, C++23 opt-in via feature guards.
