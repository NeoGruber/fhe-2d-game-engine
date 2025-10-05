//
// Created by neo on 1/23/25.
//

#include "concrete_entities/EnvironmentEntity.hpp"

#include "core/ColorRGB.hpp"
#include "core/core_aabb.h"
#include "core/core_vector.h"
#include "core/rect.hpp"
#include "data/Entity.hpp"
#include "data/EntityCategory.hpp"

namespace data {
    EnvironmentEntity::EnvironmentEntity(const EntityCategory entityCategory, const core::Vector2f& position,
                                         const core::Vector2f& size, const core::ColorRGB& color) :
        Entity(entityCategory, position,
               core::AABB2Float(position[0] - size[0] / 2, position[1] - size[0] / 2, size[0], size[1])),
        size_(size), color_(color), drawRect_(core::Rectf(position[0], position[1], size[0], size[1])) {}

    core::Vector2f& EnvironmentEntity::GetSize() { return size_; }

    core::ColorRGB& EnvironmentEntity::GetColor() { return color_; }

    core::Rectf& EnvironmentEntity::GetDrawRect() { return drawRect_; }

    void EnvironmentEntity::SetSize(const core::Vector2f& size) { size_ = size; }

    void EnvironmentEntity::SetColor(const core::ColorRGB& color) { color_ = color; }

    void EnvironmentEntity::SetDrawRect(const core::Rectf& drawRect) { drawRect_ = drawRect; }
}  // namespace data
