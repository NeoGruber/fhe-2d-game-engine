//
// Created by neo on 1/5/25.
//

#include "data/Entity.hpp"

#include <iostream>

namespace data {
    Entity::Entity(const EntityCategory category, const core::Vector2f& position, const core::AABB2Float& aabb) :
        facets_(), category_(category), position_(position), aabb_(aabb) {}

    Entity::~Entity() = default;

    EntityCategory Entity::GetCategory() const { return category_; }

    void Entity::SetFacet(const Facet type, void* facet) { facets_[type] = facet; }
    void* Entity::GetFacet(const Facet type) const { return facets_[type]; }

    void Entity::SetPosition(const core::Vector2f& position) { position_ = position; }
    core::Vector2f& Entity::GetPosition() { return position_; }

    void Entity::SetAABB(const core::AABB2Float& aabb) { aabb_ = aabb; }
    core::AABB2Float& Entity::GetAABB() { return aabb_; }
}  // namespace data
