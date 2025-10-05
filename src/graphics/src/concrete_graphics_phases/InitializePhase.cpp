//
// Created by neo on 1/29/25.
//

#include "concrete_graphics_phases/InitializePhase.hpp"

#include "data/Map.hpp"
#include "graphics/WindowSystem.hpp"

namespace gfx {
    InitializePhase::InitializePhase() : graphicsFacetSystem_(GraphicsFacetSystem()) {}

    void InitializePhase::InitializeWindowSystem() {
        const WindowData windowData(core::Vector2u(1920, 1080), "Block War", 144, core::ColorRGB(34, 133, 93));
        constexpr DrawingContext drawingContext(32, 1, -1);

        WindowSystem::Instance().Initialize(windowData, drawingContext);

        WindowSystem::Instance().SetCameraPosition(core::Vector2f(1920.f / 2 / 32, 1080.f / 2 / 32));

        data::Map::Instance();
    }
}  // namespace gfx
