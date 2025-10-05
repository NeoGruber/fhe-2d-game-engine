//
// Created by neo on 1/24/25.
//

#include "../../include/events/EntityCreatedEventData.hpp"

namespace data {
    EntityCreatedEventData::EntityCreatedEventData(Entity& entity) : entity_(entity) {}
    Entity& EntityCreatedEventData::GetEntity() const { return entity_; }
}  // namespace data
