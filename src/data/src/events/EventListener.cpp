//
// Created by neo on 1/23/25.
//

#include "events/EventListener.hpp"

namespace data {

    void EventListener::OnEventFired(BaseEventData* eventData) { OnEventFiredInternal(eventData); }
}  // namespace data
