#include "reeltime/core/Timeline.hpp"

#include <algorithm>

namespace reeltime {

void Timeline::add(TimedEvent event) {
    // Insert just past any existing events with an equal timestamp so that
    // events at the same instant keep their insertion order (stable ordering).
    const auto pos = std::upper_bound(
        events_.begin(), events_.end(), event,
        [](const TimedEvent& lhs, const TimedEvent& rhs) {
            return lhs.timestamp < rhs.timestamp;
        });
    events_.insert(pos, std::move(event));
}

void Timeline::add(std::chrono::nanoseconds timestamp, MusicEvent event) {
    add(TimedEvent{timestamp, std::move(event)});
}

void Timeline::clear() noexcept {
    events_.clear();
}

std::size_t Timeline::size() const noexcept {
    return events_.size();
}

bool Timeline::empty() const noexcept {
    return events_.empty();
}

std::chrono::nanoseconds Timeline::duration() const noexcept {
    if (events_.empty()) {
        return std::chrono::nanoseconds::zero();
    }
    return events_.back().timestamp;
}

std::span<const TimedEvent> Timeline::events() const noexcept {
    return events_;
}

std::span<const TimedEvent>
Timeline::eventsUntil(std::chrono::nanoseconds until) const noexcept {
    const auto pos = std::upper_bound(
        events_.begin(), events_.end(), until,
        [](std::chrono::nanoseconds limit, const TimedEvent& ev) {
            return limit < ev.timestamp;
        });
    const auto count = static_cast<std::size_t>(pos - events_.begin());
    return std::span<const TimedEvent>(events_.data(), count);
}

} // namespace reeltime
