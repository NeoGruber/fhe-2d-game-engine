//
// Created by neo on 1/29/25.
//

#include "../../../gui/include/concrete_gui_phases/PlayPhase.hpp"

#include "concrete_graphics_phases/PlayPhase.hpp"
#include "core/core_log.h"
#include "graphics/RenderingSystem.hpp"
#include "graphics/WindowSystem.hpp"

namespace gfx {
    void PlayPhase::RenderScreen() {
        WindowSystem::Instance().ClearScreen();
        RenderingSystem::Instance().RenderVisibleEntities();
        WindowSystem::Instance().Display();
    }
}  // namespace gfx
