//
// Created by neo on 3/22/25.
//

#pragma once

#include "concrete_entities/PlayerEntity.hpp"
#include "graphics/BaseGraphicsFacet.hpp"

namespace gfx {
    class PlayerGraphicsFacet final : public BaseGraphicsFacet {
       public:
        explicit PlayerGraphicsFacet(data::PlayerEntity& entity);

       protected:
        void DrawInternal() override;

       private:
        data::PlayerEntity& entity_;
    };
}  // namespace gfx
