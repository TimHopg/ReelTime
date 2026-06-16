#pragma once

#include <cstdint>
#include <variant>

namespace reeltime {

/// A note-on event: a key/pad was pressed.
struct NoteOn {
    std::uint8_t pitch{};    ///< MIDI note number, 0–127.
    std::uint8_t velocity{}; ///< Strike velocity, 0–127.

    friend bool operator==(const NoteOn&, const NoteOn&) = default;
};

/// A note-off event: a key/pad was released.
struct NoteOff {
    std::uint8_t pitch{}; ///< MIDI note number, 0–127.

    friend bool operator==(const NoteOff&, const NoteOff&) = default;
};

/// A control-change event: a continuous controller (knob, pedal) moved.
struct ControlChange {
    std::uint8_t controller{}; ///< Controller number, 0–127.
    std::uint8_t value{};      ///< Controller value, 0–127.

    friend bool operator==(const ControlChange&, const ControlChange&) = default;
};

/// A tempo change, expressed in beats per minute.
struct Tempo {
    float bpm{}; ///< Beats per minute.

    friend bool operator==(const Tempo&, const Tempo&) = default;
};

/// A type-safe sum type over every kind of musical event.
///
/// Modelling events as a `std::variant` gives compile-time exhaustiveness:
/// a `std::visit` over a `MusicEvent` must handle every alternative, so adding
/// a new event type surfaces every place that needs updating.
using MusicEvent = std::variant<NoteOn, NoteOff, ControlChange, Tempo>;

/// Overload-set helper for visiting a `std::variant` with a set of lambdas.
///
/// Usage:
/// @code
/// std::visit(overload{
///     [](NoteOn n)        { /* ... */ },
///     [](NoteOff n)       { /* ... */ },
///     [](ControlChange c) { /* ... */ },
///     [](Tempo t)         { /* ... */ },
/// }, event);
/// @endcode
template<class... Ts>
struct overload : Ts... {
    using Ts::operator()...;
};

/// Deduction guide so `overload{a, b, ...}` deduces its lambda types.
template<class... Ts>
overload(Ts...) -> overload<Ts...>;

} // namespace reeltime
