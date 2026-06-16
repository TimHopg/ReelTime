#include "reeltime/core/Event.hpp"

#include <catch2/catch_test_macros.hpp>

#include <variant>

using namespace reeltime;

TEST_CASE("a MusicEvent holds the alternative it was constructed from", "[event]") {
    MusicEvent event = NoteOn{.pitch = 60, .velocity = 100};

    REQUIRE(std::holds_alternative<NoteOn>(event));
    REQUIRE_FALSE(std::holds_alternative<NoteOff>(event));

    const auto& note = std::get<NoteOn>(event);
    REQUIRE(note.pitch == 60);
    REQUIRE(note.velocity == 100);
}

TEST_CASE("event types compare by value", "[event]") {
    REQUIRE(NoteOn{.pitch = 60, .velocity = 100} == NoteOn{.pitch = 60, .velocity = 100});
    REQUIRE_FALSE(NoteOn{.pitch = 60, .velocity = 100} == NoteOn{.pitch = 61, .velocity = 100});
    REQUIRE(Tempo{.bpm = 120.0F} == Tempo{.bpm = 120.0F});
}

TEST_CASE("the overload helper routes each alternative to its handler", "[event]") {
    const auto classify = [](const MusicEvent& event) -> int {
        return std::visit(overload{
                              [](const NoteOn&) { return 1; },
                              [](const NoteOff&) { return 2; },
                              [](const ControlChange&) { return 3; },
                              [](const Tempo&) { return 4; },
                          },
                          event);
    };

    REQUIRE(classify(NoteOn{}) == 1);
    REQUIRE(classify(NoteOff{}) == 2);
    REQUIRE(classify(ControlChange{}) == 3);
    REQUIRE(classify(Tempo{}) == 4);
}
