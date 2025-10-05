//
// Created by neo on 3/17/25.
//

#pragma once

#include "input_events/InputEventData.hpp"

namespace data {
    class InputEventListener {
       public:
        virtual ~InputEventListener() = default;

        void OnInputEvent(InputEventData* eventData) { OnInputEventInternal(eventData); }

       protected:
        virtual void OnInputEventInternal(InputEventData* eventData) = 0;
    };
}  // namespace data
