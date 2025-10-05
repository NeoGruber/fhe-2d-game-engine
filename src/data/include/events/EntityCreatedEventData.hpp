//
// Created by neo on 1/23/25.
//

#pragma once

#include "BaseEventData.hpp"
#include "data/Entity.hpp"

namespace data {
    class EntityCreatedEventData final : public BaseEventData {
       public:
        explicit EntityCreatedEventData(Entity& entity);
        ~EntityCreatedEventData() override = default;

        [[nodiscard]] Entity& GetEntity() const;

       private:
        Entity& entity_;
        EventType GetEventTypeInternal() override { return EventType::EntityCreated; };
    };
}  // namespace data
