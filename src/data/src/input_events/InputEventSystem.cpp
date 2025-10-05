//
// Created by neo on 3/23/25.
//

#include "input_events/InputEventSystem.hpp"

#include <vector>

namespace data {

    InputEventSystem& InputEventSystem::Instance() {
        static InputEventSystem instance;
        return instance;
    }

    void InputEventSystem::AddEvent(InputEventData* eventData) {
        if (eventData == nullptr) {
            return;
        }
        eventStack_.push(eventData);
    }

    void InputEventSystem::ProcessEvents() {
        std::vector<InputEventListener*> validListeners(listeners_.begin(), listeners_.end());

        while (!eventStack_.IsEmpty()) {
            InputEventData* eventData = eventStack_.pop();
            for (InputEventListener* listener: validListeners) {
                if (std::find(listeners_.begin(), listeners_.end(), listener) != listeners_.end()) {
                    listener->OnInputEvent(eventData);
                }
            }
        }
    }

    void InputEventSystem::RegisterListener(InputEventListener* listener) {
        if (!listener) return;

        const auto it = std::ranges::find(listeners_, listener);
        if (it == listeners_.end()) {
            listeners_.push_back(listener);
        } else {
            CORE_LOGM("Listener already registered.");
        }
    }

    void InputEventSystem::UnregisterListener(const InputEventListener* listener) {
        if (!listener) return;

        const auto it = std::ranges::find(listeners_, listener);
        if (it != listeners_.end()) {
            listeners_.erase(it);
            CORE_LOGM("Listener unregistered.");
        } else {
            CORE_LOGM("Listener not found.");
        }
    }

}  // namespace data
