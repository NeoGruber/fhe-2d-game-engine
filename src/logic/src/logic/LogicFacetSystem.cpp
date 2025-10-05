//
// Created by neo on 1/28/25.
//

#include "logic/LogicFacetSystem.hpp"

#include "concrete_entities/EnvironmentEntity.hpp"
#include "concrete_logic_facets/EnvironmentLogicFacet.hpp"
#include "concrete_logic_facets/PlayerLogicFacet.hpp"
#include "data/Map.hpp"
#include "events/EntityCreatedEventData.hpp"
#include "events/EventSystem.hpp"
#include "input_events/InputEventSystem.hpp"

namespace logic {

    LogicFacetSystem::LogicFacetSystem() {
        data::EventSystem::Instance().RegisterEvent(data::EventType::EntityCreated, this);
    }

    void LogicFacetSystem::OnEventFiredInternal(data::BaseEventData* eventData) {
        const auto* entityData = dynamic_cast<data::EntityCreatedEventData*>(eventData);
        if (entityData == nullptr) {
            return;
        }

        switch (entityData->GetEntity().GetCategory()) {
            case data::EntityCategory::kEnvironment: {
                const auto facet =
                        new EnvironmentLogicFacet(*dynamic_cast<data::EnvironmentEntity*>(&entityData->GetEntity()));
                entityData->GetEntity().SetFacet(data::Entity::kLogicFacet, facet);
                break;
            }

            case data::EntityCategory::kPlayer: {
                const auto facet = new PlayerLogicFacet(*dynamic_cast<data::PlayerEntity*>(&entityData->GetEntity()));
                entityData->GetEntity().SetFacet(data::Entity::kLogicFacet, facet);
                break;
            }
            default:;
        }
    }
}  // namespace logic
