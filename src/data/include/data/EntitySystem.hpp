#pragma once

#include <memory>
#include <string>
#include <vector>

#include "core/core_vector.h"

namespace data {
    class Entity;

    class EntitySystem {
       public:
        EntitySystem(const EntitySystem&) = delete;
        EntitySystem& operator=(const EntitySystem&) = delete;

        static EntitySystem& Instance();

        void SpawnEntity(const std::string& type, const core::Vector2f& position);
        void DestroyEntity(Entity* entity);
        void ClearAllEntities();

       private:
        EntitySystem();
        ~EntitySystem();

        std::unique_ptr<Entity> CloneEntity(const Entity& prototype, const core::Vector2f& position);

        std::vector<std::unique_ptr<Entity>> entities_;
    };
}  // namespace data
