//
// Created by neo on 1/23/25.
//

#pragma once

#include "EventType.hpp"

namespace data {
    class BaseEventData {
       public:
        virtual ~BaseEventData() = default;

       public:
        EventType GetEventType();

       private:
        virtual EventType GetEventTypeInternal() = 0;
    };
}  // namespace data
