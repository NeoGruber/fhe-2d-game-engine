//
// Created by neo on 1/24/25.
//

#pragma once

#include "concrete_entities/EnvironmentEntity.hpp"
#include "graphics/BaseGraphicsFacet.hpp"

namespace gfx {
    class EnvironmentGraphicsFacet final : public BaseGraphicsFacet {
       public:
        explicit EnvironmentGraphicsFacet(data::EnvironmentEntity& entity);

       protected:
        void DrawInternal() override;

       private:
        data::EnvironmentEntity& entity_;
    };
}  // namespace gfx
