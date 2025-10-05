//
// Created by neo on 1/29/25.
//

#include "concrete_logic_phases/PlayPhase.hpp"

#include "data/Entity.hpp"
#include "data/Map.hpp"
#include "logic/BaseLogicFacet.hpp"
#include "logic/CommandSystem.hpp"

namespace logic {
    class BaseLogicFacet;
    void PlayPhase::OnTurnInternal() {
        CommandSystem::Instance().ProcessCommands();

        const auto task = data::Map::Instance().CreateTask();

        for (data::EntityIterator& iterator = data::Map::Instance().BeginEntity(task);
             iterator != data::Map::Instance().EndEntity();
             iterator = data::Map::Instance().NextEntity(iterator, task)) {
            data::Entity& entity = *iterator;

            if (entity.GetCategory() != data::EntityCategory::kEnvironment &&
                entity.GetCategory() != data::EntityCategory::kPlayer) {
                continue;
            }

            if (entity.GetFacet(data::Entity::kLogicFacet)) {
                auto* base = static_cast<BaseLogicFacet*>(entity.GetFacet(data::Entity::kLogicFacet));
                base->ProcessTurn();
            }
        }

        data::Map::Instance().FreeTask(task);
    }
}  // namespace logic
