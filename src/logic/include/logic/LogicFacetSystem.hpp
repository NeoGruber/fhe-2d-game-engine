//
// Created by neo on 1/28/25.
//

#pragma once
#include "events/BaseEventData.hpp"
#include "events/EventListener.hpp"

namespace logic {
    class LogicFacetSystem final : public data::EventListener {
       public:
        LogicFacetSystem();

       private:
        void OnEventFiredInternal(data::BaseEventData* eventData) override;
    };
}  // namespace logic
