//
// Created by neo on 1/23/25.
//

#pragma once

namespace data {
    class BaseEventData;

    class EventListener {
       public:
        virtual ~EventListener() = default;

       public:
        void OnEventFired(BaseEventData* eventData);

       private:
        virtual void OnEventFiredInternal(BaseEventData* eventData) = 0;
    };
}  // namespace data

#pragma once
