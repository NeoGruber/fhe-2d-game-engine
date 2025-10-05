//
// Created by neo on 1/24/25.
//

#include "graphics/RenderingSystem.hpp"

#include "data/Entity.hpp"
#include "data/Map.hpp"
#include "graphics/BaseGraphicsFacet.hpp"
#include "graphics/WindowSystem.hpp"

namespace gfx {
    void RenderingSystem::RenderVisibleEntities() {
        const auto task = data::Map::Instance().CreateTask(WindowSystem::Instance().GetCameraBoundingBox());

        for (data::EntityIterator& iterator = data::Map::Instance().BeginEntity(task);
             iterator != data::Map::Instance().EndEntity();
             iterator = data::Map::Instance().NextEntity(iterator, task)) {
            data::Entity& entity = *iterator;
            auto* base = static_cast<BaseGraphicsFacet*>(entity.GetFacet(data::Entity::kGraphicsFacet));
            base->Draw();
        }

        data::Map::Instance().FreeTask(task);
    }

}  // namespace gfx
