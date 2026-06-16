#pragma once

#include "reeltime/core/Event.hpp"

#include <chrono>
#include <cstddef>
#include <span>
#include <vector>

namespace reeltime {

/// A musical event paired with the time at which it should fire.
///
/// Timestamps are measured from the start of the timeline (t = 0).
struct TimedEvent {
    std::chrono::nanoseconds timestamp{}; ///< Offset from timeline start.
    MusicEvent event{};                   ///< The event payload.

    friend bool operator==(const TimedEvent&, const TimedEvent&) = default;
};

/// An ordered collection of timed events.
///
/// Events are kept sorted by timestamp (stable with respect to insertion order
/// for equal timestamps), so playback can walk them front-to-back.
class Timeline {
public:
    /// Adds an event, preserving the sorted-by-timestamp invariant.
    void add(TimedEvent event);

    /// Convenience overload: add an event at a given timestamp.
    void add(std::chrono::nanoseconds timestamp, MusicEvent event);

    /// Removes all events.
    void clear() noexcept;

    /// Number of events currently held.
    [[nodiscard]] std::size_t size() const noexcept;

    /// Whether the timeline holds no events.
    [[nodiscard]] bool empty() const noexcept;

    /// Total duration: the timestamp of the last event, or zero if empty.
    [[nodiscard]] std::chrono::nanoseconds duration() const noexcept;

    /// A read-only view of every event, in timestamp order.
    [[nodiscard]] std::span<const TimedEvent> events() const noexcept;

    /// A read-only view of all events with `timestamp <= until`.
    [[nodiscard]] std::span<const TimedEvent>
    eventsUntil(std::chrono::nanoseconds until) const noexcept;

private:
    std::vector<TimedEvent> events_;
};

} // namespace reeltime
