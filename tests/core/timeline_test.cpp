#include "reeltime/core/Timeline.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>

using namespace reeltime;
using namespace std::chrono_literals;

TEST_CASE("a new timeline is empty", "[timeline]") {
    Timeline timeline;
    REQUIRE(timeline.empty());
    REQUIRE(timeline.size() == 0);
    REQUIRE(timeline.duration() == 0ns);
}

TEST_CASE("events are kept sorted by timestamp regardless of insertion order",
          "[timeline]") {
    Timeline timeline;
    timeline.add(300ns, NoteOff{.pitch = 60});
    timeline.add(100ns, NoteOn{.pitch = 60, .velocity = 100});
    timeline.add(200ns, ControlChange{.controller = 7, .value = 90});

    const auto events = timeline.events();
    REQUIRE(events.size() == 3);
    REQUIRE(events[0].timestamp == 100ns);
    REQUIRE(events[1].timestamp == 200ns);
    REQUIRE(events[2].timestamp == 300ns);
    REQUIRE(timeline.duration() == 300ns);
}

TEST_CASE("events at the same timestamp keep insertion order", "[timeline]") {
    Timeline timeline;
    timeline.add(100ns, NoteOn{.pitch = 1, .velocity = 1});
    timeline.add(100ns, NoteOn{.pitch = 2, .velocity = 1});
    timeline.add(100ns, NoteOn{.pitch = 3, .velocity = 1});

    const auto events = timeline.events();
    REQUIRE(std::get<NoteOn>(events[0].event).pitch == 1);
    REQUIRE(std::get<NoteOn>(events[1].event).pitch == 2);
    REQUIRE(std::get<NoteOn>(events[2].event).pitch == 3);
}

TEST_CASE("eventsUntil returns the inclusive prefix up to a time", "[timeline]") {
    Timeline timeline;
    timeline.add(100ns, NoteOn{.pitch = 60, .velocity = 100});
    timeline.add(200ns, NoteOff{.pitch = 60});
    timeline.add(300ns, Tempo{.bpm = 140.0F});

    REQUIRE(timeline.eventsUntil(50ns).empty());
    REQUIRE(timeline.eventsUntil(100ns).size() == 1);
    REQUIRE(timeline.eventsUntil(250ns).size() == 2);
    REQUIRE(timeline.eventsUntil(300ns).size() == 3);
    REQUIRE(timeline.eventsUntil(999ns).size() == 3);
}

TEST_CASE("clear removes all events", "[timeline]") {
    Timeline timeline;
    timeline.add(100ns, NoteOn{.pitch = 60, .velocity = 100});
    timeline.clear();
    REQUIRE(timeline.empty());
    REQUIRE(timeline.duration() == 0ns);
}
