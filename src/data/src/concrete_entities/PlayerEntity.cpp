//
// Created by neo on 3/22/25.
//

#include "concrete_entities/PlayerEntity.hpp"

#include "core/core_log.h"

namespace data {
    PlayerEntity::PlayerEntity(EntityCategory entityCategory, const core::Vector2f& position,
                               const core::Vector2f& size, const core::ColorRGB& color) :
        Entity(entityCategory, position, core::AABB2Float(0, 0, 1, 1)), size_(size), color_(color),
        velocity_(core::Vector2f(0, 0)), isOnGround_(false), isJumping_(false) {}

    core::Vector2f& PlayerEntity::GetSize() { return size_; }

    core::ColorRGB& PlayerEntity::GetColor() { return color_; }

    core::Vector2f& PlayerEntity::GetVelocity() { return velocity_; }

    bool PlayerEntity::IsOnGround() const { return isOnGround_; }

    bool PlayerEntity::IsJumping() const { return isJumping_; }

    core::Rectf PlayerEntity::GetDrawRect() {
        const auto& pos = GetPosition();
        const float x = pos[0] - size_[0] / 2.0f;
        const float y = pos[1] - size_[1] / 2.0f;
        return {x, y, size_[0], size_[1]};
    }

    void PlayerEntity::SetSize(const core::Vector2f& size) { size_ = size; }

    void PlayerEntity::SetColor(const core::ColorRGB& color) { color_ = color; }

    void PlayerEntity::SetVelocity(const core::Vector2f& velocity) { velocity_ = velocity; }

    void PlayerEntity::SetIsOnGround(const bool isOnGround) { isOnGround_ = isOnGround; }

    void PlayerEntity::SetIsJumping(const bool isJumping) { isJumping_ = isJumping; }

    core::AABB2Float& PlayerEntity::GetAABB() {
        const auto& pos = GetPosition();
        const float halfWidth = size_[0] * 0.5f;
        const float halfHeight = size_[1] * 0.5f;

        const core::CVector2<float> min(pos[0] - halfWidth, pos[1] - halfHeight);
        const core::CVector2<float> max(pos[0] + halfWidth, pos[1] + halfHeight);

        playerAABB_.SetMin(min);
        playerAABB_.SetMax(max);

        return playerAABB_;
    }
}  // namespace data
