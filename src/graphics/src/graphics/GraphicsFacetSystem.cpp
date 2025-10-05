//
// Created by neo on 1/23/25.
//

#include "graphics/GraphicsFacetSystem.hpp"

#include "concrete_graphics_facets/EnvironmentGraphicsFacet.hpp"
#include "concrete_graphics_facets/PlayerGraphicsFacet.hpp"
#include "events/EntityCreatedEventData.hpp"
#include "events/EventSystem.hpp"

namespace gfx {
    GraphicsFacetSystem::GraphicsFacetSystem() {
        data::EventSystem::Instance().RegisterEvent(data::EventType::EntityCreated, this);
    }

    void GraphicsFacetSystem::OnEventFiredInternal(data::BaseEventData* eventData) {
        const auto* entityData = dynamic_cast<data::EntityCreatedEventData*>(eventData);
        if (entityData == nullptr) {
            return;
        }

        switch (entityData->GetEntity().GetCategory()) {
            case data::EntityCategory::kEnvironment: {
                const auto facet =
                        new EnvironmentGraphicsFacet(*dynamic_cast<data::EnvironmentEntity*>(&entityData->GetEntity()));
                entityData->GetEntity().SetFacet(data::Entity::kGraphicsFacet, facet);
                break;
            }

            case data::EntityCategory::kPlayer: {
                const auto facet =
                        new PlayerGraphicsFacet(*dynamic_cast<data::PlayerEntity*>(&entityData->GetEntity()));
                entityData->GetEntity().SetFacet(data::Entity::kGraphicsFacet, facet);
                break;
            }

            default:;
        }
    }
}  // namespace gfx
