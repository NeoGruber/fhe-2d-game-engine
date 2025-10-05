//
// Created by neo on 3/17/25.
//

#pragma once

#include <algorithm>
#include <list>

#include "core/core_log.h"
#include "data/Stack.hpp"
#include "input_events/InputEventData.hpp"
#include "input_events/InputEventListener.hpp"

namespace data {
    class InputEventSystem {
       public:
        InputEventSystem(const InputEventSystem&) = delete;
        InputEventSystem& operator=(const InputEventSystem&) = delete;

        static InputEventSystem& Instance();

        void AddEvent(InputEventData* eventData);
        void ProcessEvents();

        void RegisterListener(InputEventListener* listener);
        void UnregisterListener(const InputEventListener* listener);

       private:
        InputEventSystem() = default;
        ~InputEventSystem() = default;

        std::list<InputEventListener*> listeners_;
        Stack<InputEventData*, 2024> eventStack_;
    };
}  // namespace data
