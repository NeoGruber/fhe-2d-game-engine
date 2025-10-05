//
// Created by neo on 1/24/25.
//

#include "concrete_graphics_facets/EnvironmentGraphicsFacet.hpp"

#include "core/core_log.h"
#include "graphics/WindowSystem.hpp"

namespace gfx {
    EnvironmentGraphicsFacet::EnvironmentGraphicsFacet(data::EnvironmentEntity& entity) :
        BaseGraphicsFacet(), entity_(entity) {}

    void EnvironmentGraphicsFacet::DrawInternal() {
        WindowSystem::Instance().DrawRectangle(entity_.GetDrawRect(), entity_.GetColor());
        WindowSystem::Instance().DrawAABBOutline(entity_.GetAABB(), core::ColorRGB(0, 255, 0));
    }
}  // namespace gfx
