//
// Created by neo on 3/22/25.
//

#include "concrete_graphics_facets/PlayerGraphicsFacet.hpp"

#include "graphics/WindowSystem.hpp"

namespace gfx {
    PlayerGraphicsFacet::PlayerGraphicsFacet(data::PlayerEntity& entity) : entity_(entity) {}

    void PlayerGraphicsFacet::DrawInternal() {
        WindowSystem::Instance().DrawRectangle(entity_.GetDrawRect(), entity_.GetColor());
        WindowSystem::Instance().DrawAABBOutline(entity_.GetAABB(), core::ColorRGB(255, 0, 0));
    }
}  // namespace gfx
