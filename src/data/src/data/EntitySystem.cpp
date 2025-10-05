#include "data/EntitySystem.hpp"

#include <iostream>
#include <memory>

#include "concrete_entities/EnvironmentEntity.hpp"
#include "concrete_entities/PlayerEntity.hpp"
#include "core/core_log.h"
#include "data/Map.hpp"
#include "data/MetaEntitySystem.hpp"
#include "events/EntityCreatedEventData.hpp"
#include "events/EventSystem.hpp"

namespace data {

    EntitySystem::EntitySystem() = default;
    EntitySystem::~EntitySystem() = default;

    void EntitySystem::SpawnEntity(const std::string& type, const core::Vector2f& position) {
        const Entity* prototype = MetaEntitySystem::Instance().Get(type);
        if (!prototype) {
            std::cerr << "Entity type '" << type << "' not found in MetaEntitySystem.\n";
            return;
        }

        auto entity = CloneEntity(*prototype, position);
        if (!entity) {
            std::cerr << "Failed to clone entity of type '" << type << "'\n";
            return;
        }

        Map::Instance().Add(entity.get());
        auto createdEvent = std::make_unique<EntityCreatedEventData>(*entity);
        EventSystem::Instance().FireEvent(createdEvent.get());
        entities_.push_back(std::move(entity));
    }

    std::unique_ptr<Entity> EntitySystem::CloneEntity(const Entity& prototype, const core::Vector2f& position) {
        EntityCategory category = prototype.GetCategory();

        if (category == EntityCategory::kPlayer) {
            auto& player = const_cast<PlayerEntity&>(dynamic_cast<const PlayerEntity&>(prototype));
            auto clone = std::make_unique<PlayerEntity>(category, position, player.GetSize(), player.GetColor());
            core::AABB2Float aabb(position, position + player.GetSize());
            clone->SetAABB(aabb);
            return clone;
        }

        if (category == EntityCategory::kEnvironment) {
            auto& env = const_cast<EnvironmentEntity&>(dynamic_cast<const EnvironmentEntity&>(prototype));
            auto clone = std::make_unique<EnvironmentEntity>(category, position, env.GetSize(), env.GetColor());
            core::AABB2Float aabb(position, position + env.GetSize());
            clone->SetAABB(aabb);
            return clone;
        }

        return nullptr;
    }

    void EntitySystem::DestroyEntity(Entity* entity) {
        Map::Instance().Remove(entity);
        const auto it = std::ranges::find_if(entities_,
                                             [entity](const std::unique_ptr<Entity>& e) { return e.get() == entity; });

        if (it != entities_.end()) {
            entities_.erase(it);
        }
    }

    void EntitySystem::ClearAllEntities() {
        for (const auto& entity: entities_) {
            Map::Instance().Remove(entity.get());
        }
        entities_.clear();
    }

    EntitySystem& EntitySystem::Instance() {
        static EntitySystem instance;
        return instance;
    }

}  // namespace data
