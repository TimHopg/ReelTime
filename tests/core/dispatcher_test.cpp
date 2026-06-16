#include "reeltime/core/EventDispatcher.hpp"

#include <catch2/catch_test_macros.hpp>

#include <vector>

using namespace reeltime;

TEST_CASE("a typed handler fires only for its event type", "[dispatcher]") {
    EventDispatcher dispatcher;

    int note_on_count = 0;
    int note_off_count = 0;
    dispatcher.on<NoteOn>([&](const NoteOn&) { ++note_on_count; });
    dispatcher.on<NoteOff>([&](const NoteOff&) { ++note_off_count; });

    dispatcher.dispatch(NoteOn{.pitch = 60, .velocity = 100});
    dispatcher.dispatch(NoteOn{.pitch = 62, .velocity = 100});
    dispatcher.dispatch(NoteOff{.pitch = 60});

    REQUIRE(note_on_count == 2);
    REQUIRE(note_off_count == 1);
}

TEST_CASE("a typed handler receives the concrete event payload", "[dispatcher]") {
    EventDispatcher dispatcher;

    std::uint8_t seen_pitch = 0;
    dispatcher.on<NoteOn>([&](const NoteOn& note) { seen_pitch = note.pitch; });

    dispatcher.dispatch(NoteOn{.pitch = 64, .velocity = 80});
    REQUIRE(seen_pitch == 64);
}

TEST_CASE("an onAny handler fires for every event", "[dispatcher]") {
    EventDispatcher dispatcher;

    int any_count = 0;
    dispatcher.onAny([&](const MusicEvent&) { ++any_count; });

    dispatcher.dispatch(NoteOn{});
    dispatcher.dispatch(NoteOff{});
    dispatcher.dispatch(Tempo{.bpm = 120.0F});

    REQUIRE(any_count == 3);
}

TEST_CASE("multiple handlers for the same type all fire", "[dispatcher]") {
    EventDispatcher dispatcher;

    int first = 0;
    int second = 0;
    dispatcher.on<Tempo>([&](const Tempo&) { ++first; });
    dispatcher.on<Tempo>([&](const Tempo&) { ++second; });

    dispatcher.dispatch(Tempo{.bpm = 100.0F});
    REQUIRE(first == 1);
    REQUIRE(second == 1);
}

TEST_CASE("clear removes all handlers", "[dispatcher]") {
    EventDispatcher dispatcher;

    int count = 0;
    dispatcher.on<NoteOn>([&](const NoteOn&) { ++count; });
    dispatcher.clear();

    dispatcher.dispatch(NoteOn{});
    REQUIRE(count == 0);
}
