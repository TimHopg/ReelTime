#include "reeltime/core/EventDispatcher.hpp"
#include "reeltime/core/Event.hpp"
#include "reeltime/core/Timeline.hpp"
#include "reeltime/core/version.hpp"

#include <chrono>
#include <iostream>

namespace {

using namespace reeltime;
using namespace std::chrono_literals;

// Builds a short two-note pattern with a tempo change, to exercise the
// Phase 1 core: typed events on a sorted timeline, routed by the dispatcher.
Timeline buildDemoTimeline() {
    Timeline timeline;
    timeline.add(0ns, Tempo{.bpm = 120.0F});
    timeline.add(0ns, NoteOn{.pitch = 60, .velocity = 100});
    timeline.add(500ms, NoteOff{.pitch = 60});
    timeline.add(500ms, NoteOn{.pitch = 64, .velocity = 90});
    timeline.add(1s, NoteOff{.pitch = 64});
    return timeline;
}

// Prints a single event in a human-readable form using the overload helper.
void printEvent(std::chrono::nanoseconds at, const MusicEvent& event) {
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(at);
    std::cout << "  [" << ms.count() << " ms] ";
    std::visit(overload{
                  [](const NoteOn& n) {
                      std::cout << "NoteOn  pitch=" << int{n.pitch}
                                << " vel=" << int{n.velocity};
                  },
                  [](const NoteOff& n) {
                      std::cout << "NoteOff pitch=" << int{n.pitch};
                  },
                  [](const ControlChange& c) {
                      std::cout << "CC      cc=" << int{c.controller}
                                << " val=" << int{c.value};
                  },
                  [](const Tempo& t) { std::cout << "Tempo   " << t.bpm << " bpm"; },
              },
              event);
    std::cout << '\n';
}

} // namespace

int main() {
    std::cout << "ReelTime " << reeltime::versionString()
              << " — core event demo\n\n";

    const Timeline timeline = buildDemoTimeline();

    EventDispatcher dispatcher;
    int note_on_count = 0;
    dispatcher.on<NoteOn>([&](const NoteOn&) { ++note_on_count; });
    dispatcher.onAny([](const MusicEvent&) { /* hook for future plugins */ });

    std::cout << "Timeline (" << timeline.size() << " events, "
              << std::chrono::duration_cast<std::chrono::milliseconds>(
                     timeline.duration())
                     .count()
              << " ms):\n";

    for (const auto& timed : timeline.events()) {
        printEvent(timed.timestamp, timed.event);
        dispatcher.dispatch(timed.event);
    }

    std::cout << "\nDispatched " << note_on_count << " NoteOn events.\n";
    return 0;
}
