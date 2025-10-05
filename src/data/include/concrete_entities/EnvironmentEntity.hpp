//
// Created by neo on 1/23/25.
//

#pragma once

#include "core/ColorRGB.hpp"
#include "core/rect.hpp"
#include "data/Entity.hpp"

namespace data {
    class EnvironmentEntity final : public Entity {
       public:
        EnvironmentEntity(EntityCategory entityCategory, const core::Vector2f& position, const core::Vector2f& size,
                          const core::ColorRGB& color);

        [[nodiscard]] core::Vector2f& GetSize();

        [[nodiscard]] core::ColorRGB& GetColor();

        core::Rectf& GetDrawRect();

        void SetSize(const core::Vector2f& size);

        void SetColor(const core::ColorRGB& color);

        void SetDrawRect(const core::Rectf& drawRect);

       private:
        core::Vector2f size_;
        core::ColorRGB color_;
        core::Rectf drawRect_;
    };
}  // namespace data
