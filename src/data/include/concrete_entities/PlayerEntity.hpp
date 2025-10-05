//
// Created by neo on 3/22/25.
//

#pragma once

#include "core/ColorRGB.hpp"
#include "core/rect.hpp"
#include "data/Entity.hpp"

namespace data {
    class PlayerEntity final : public Entity {
       public:
        const float Speed = 0.2f;
        const float JumpStrength = 0.8f;
        const float Gravity = -9.81f;
        const float FastFallMultiplier = 1.5f;
        const float MaxFallSpeed = -30.0f;

       public:
        PlayerEntity(EntityCategory entityCategory, const core::Vector2f& position, const core::Vector2f& size,
                     const core::ColorRGB& color);

        [[nodiscard]] core::Vector2f& GetSize();

        [[nodiscard]] core::ColorRGB& GetColor();

        [[nodiscard]] core::Vector2f& GetVelocity();

        [[nodiscard]] bool IsOnGround() const;

        [[nodiscard]] bool IsJumping() const;

        core::Rectf GetDrawRect();

        void SetSize(const core::Vector2f& size);

        void SetColor(const core::ColorRGB& color);

        void SetVelocity(const core::Vector2f& velocity);

        void SetIsOnGround(bool isOnGround);

        void SetIsJumping(bool isJumping);

        core::AABB2Float& GetAABB() override;

       private:
        core::Vector2f size_;
        core::ColorRGB color_;
        core::AABB2Float playerAABB_;

       private:
        core::Vector2f velocity_;
        bool isOnGround_;
        bool isJumping_;
    };
}  // namespace data
