#pragma once

#include "reeltime/core/Event.hpp"

#include <functional>
#include <vector>

namespace reeltime {

/// Routes `MusicEvent`s to registered handlers.
///
/// Handlers may be registered for a specific event type (invoked only for that
/// alternative) or for every event. Dispatch uses `std::visit`, so each event
/// is delivered to the handlers that asked for its concrete type.
class EventDispatcher {
public:
    template<class E>
    using Handler = std::function<void(const E&)>;

    /// Registers a handler invoked only for events of type @p E.
    template<class E>
    void on(Handler<E> handler) {
        handlersFor<E>().push_back(std::move(handler));
    }

    /// Registers a handler invoked for every event, regardless of type.
    void onAny(std::function<void(const MusicEvent&)> handler) {
        anyHandlers_.push_back(std::move(handler));
    }

    /// Delivers a single event to all matching handlers.
    void dispatch(const MusicEvent& event) const {
        for (const auto& handler : anyHandlers_) {
            handler(event);
        }
        std::visit(
            [this](const auto& concrete) {
                using E = std::decay_t<decltype(concrete)>;
                for (const auto& handler : handlersFor<E>()) {
                    handler(concrete);
                }
            },
            event);
    }

    /// Removes every registered handler.
    void clear() noexcept {
        anyHandlers_.clear();
        noteOnHandlers_.clear();
        noteOffHandlers_.clear();
        controlChangeHandlers_.clear();
        tempoHandlers_.clear();
    }

private:
    template<class E>
    std::vector<Handler<E>>& handlersFor() {
        if constexpr (std::is_same_v<E, NoteOn>) {
            return noteOnHandlers_;
        } else if constexpr (std::is_same_v<E, NoteOff>) {
            return noteOffHandlers_;
        } else if constexpr (std::is_same_v<E, ControlChange>) {
            return controlChangeHandlers_;
        } else {
            static_assert(std::is_same_v<E, Tempo>, "unhandled event type");
            return tempoHandlers_;
        }
    }

    template<class E>
    const std::vector<Handler<E>>& handlersFor() const {
        return const_cast<EventDispatcher*>(this)->handlersFor<E>();
    }

    std::vector<std::function<void(const MusicEvent&)>> anyHandlers_;
    std::vector<Handler<NoteOn>> noteOnHandlers_;
    std::vector<Handler<NoteOff>> noteOffHandlers_;
    std::vector<Handler<ControlChange>> controlChangeHandlers_;
    std::vector<Handler<Tempo>> tempoHandlers_;
};

} // namespace reeltime
