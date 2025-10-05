// Created by neo on 1/23/25

#pragma once

#include <list>
#include <map>

#include "data/Stack.hpp"

namespace data {
    enum class EventType;
    class BaseEventData;
    class EventListener;

    class EventSystem {
       public:
        EventSystem(const EventSystem&) = delete;
        EventSystem& operator=(const EventSystem&) = delete;

        static EventSystem& Instance() {
            static EventSystem instance;
            return instance;
        }

        void RegisterEvent(EventType eventType, EventListener* listener);
        void UnregisterEvent(EventType eventType, EventListener* listener);
        void FireEvent(BaseEventData* eventData);
        void AddEvent(BaseEventData* eventData);
        void ProcessEvents();

       private:
        EventSystem() = default;
        ~EventSystem() = default;

        std::map<EventType, std::list<EventListener*>> eventListeners_ =
                std::map<EventType, std::list<EventListener*>>();
        Stack<BaseEventData*, 512> eventDataStack_ = Stack<BaseEventData*, 512>();
    };

}  // namespace data
