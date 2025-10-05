//
// Created by neo on 1/29/25.
//

#include "concrete_gui_phases/InitializePhase.hpp"

#include "../../../graphics/include/graphics/FontManager.hpp"

namespace gui {
    InitializePhase::InitializePhase() = default;

    void InitializePhase::InitializeFonts() {
        gfx::FontManager::GetInstance().LoadFont("main", "assets/fonts/Roboto-VariableFont_wdth,wght.ttf");
        gfx::FontManager::GetInstance().SetDefaultFont("main");
    }
}  // namespace gui
