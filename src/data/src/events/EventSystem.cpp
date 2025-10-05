//
// Created by neo on 1/23/25.
//

#include "events/EventSystem.hpp"

#include "events/BaseEventData.hpp"
#include "events/EventListener.hpp"

namespace data {
    void EventSystem::RegisterEvent(const EventType eventType, EventListener* listener) {
        eventListeners_[eventType].push_back(listener);
    }

    void EventSystem::UnregisterEvent(const EventType eventType, EventListener* listener) {
        eventListeners_[eventType].remove(listener);
    }

    void EventSystem::FireEvent(BaseEventData* eventData) {
        for (EventListener* listener: eventListeners_[eventData->GetEventType()]) {
            listener->OnEventFired(eventData);
        }
    }

    void EventSystem::AddEvent(BaseEventData* eventData) { eventDataStack_.push(eventData); }

    void EventSystem::ProcessEvents() {
        while (!eventDataStack_.IsEmpty()) {
            BaseEventData* baseEventData = eventDataStack_.pop();
            for (EventListener* listener: eventListeners_[baseEventData->GetEventType()]) {
                listener->OnEventFired(baseEventData);
            }
        }
    }
}  // namespace data
