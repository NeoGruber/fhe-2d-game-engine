//
// Created by neo on 1/23/25.
//

#include "events/BaseEventData.hpp"

namespace data {
    EventType BaseEventData::GetEventType() { return GetEventTypeInternal(); }
}  // namespace data
